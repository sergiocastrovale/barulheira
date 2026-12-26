#include "Pelo.h"
#include "PeloAssets.h"
#include "PeloLayout.h"

namespace barulheira
{
Pelo::Pelo (ParameterState& state) : Pedal (state, "pelo")
{
}

PedalType Pelo::type()
{
    return { "pelo", "Pelo", juce::Colour (0xffddd5c0), false,
             [] (ParameterList& p)
             {
                 p.onOff    ("on",      "On",          false);
                 p.percent  ("volume",  "Volume",      25.0f);
                 p.percent  ("blend",   "Blend",       100.0f);
                 p.percent  ("tone",    "Tone",        50.0f);
                 p.percent  ("sustain", "Sustain",     60.0f);
                 p.percent  ("gate",    "Gate",        0.0f);
                 p.decibels ("mids",    "Mids",        -MidsEq::maxBoostDb, MidsEq::maxBoostDb, 0.0f);
                 p.hertz    ("freq",    "Mids Freq",   MidsEq::lowestHz, MidsEq::highestHz, 1000.0f);
                 p.onOff    ("wicker",  "Wicker",      false);
                 p.onOff    ("high_q",  "Mids High Q", false);
                 p.onOff    ("mids_on", "Mids On",     false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Pelo> (state); },
             "RUSSIAN-STYLE FUZZ" };
}

void Pelo::prepareEffect()
{
    // Around 700 kHz, whatever the project runs at. See FuzzCore::prepare().
    const size_t doublings = sampleRate < 60000.0 ? 4 : sampleRate < 120000.0 ? 3 : 2;

    oversampling = std::make_unique<juce::dsp::Oversampling<float>> ((size_t) channels, doublings,
                                                                     juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampling->initProcessing ((size_t) maximumBlock);
    circuitRate = sampleRate * (double) oversampling->getOversamplingFactor();

    const auto delay = juce::roundToInt (oversampling->getLatencyInSamples());
    setEffectLatency (delay);
    cleanDelay.setMaximumDelayInSamples (juce::jmax (1, delay));
    cleanDelay.prepare ({ sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels });
    cleanDelay.setDelay ((float) delay);
    clean.setSize (channels, maximumBlock);

    sustainKnob.reset (circuitRate, 0.030);
    toneKnob.reset (circuitRate, 0.030);
    trebleCut.reset (circuitRate, 0.010);
    volumeKnob.reset (sampleRate, 0.030);
    blendKnob.reset (sampleRate, 0.030);
    midsEq.prepare (sampleRate);
    noiseGate.prepare (sampleRate);
}

void Pelo::resetEffect()
{
    sustainKnob.setCurrentAndTargetValue (sustain * 0.01f);
    toneKnob.setCurrentAndTargetValue (tone * 0.01f);
    trebleCut.setCurrentAndTargetValue (wicker > 0.5f ? 0.0f : 1.0f);
    volumeKnob.setCurrentAndTargetValue (volume * 0.01f);
    blendKnob.setCurrentAndTargetValue (blend * 0.01f);
    updateCircuit();

    for (auto& circuit : circuits)
        circuit.prepare (circuitRate);

    oversampling->reset();
    cleanDelay.reset();
    midsSwitch.prepare (sampleRate, midsOn > 0.5f);
    midsEq.reset (mids, freq, highQ > 0.5f);
    noiseGate.reset();
    untilControl = identicalSamples = 0;
    channelsIdentical = true;
}

void Pelo::updateCircuit()
{
    for (auto& circuit : circuits)
        circuit.setControls (sustainKnob.getCurrentValue(), toneKnob.getCurrentValue(), trebleCut.getCurrentValue());
}

void Pelo::runCircuit (juce::dsp::AudioBlock<float> block)
{
    const auto wanted = block.getNumChannels();
    const auto used = channelsIdentical ? size_t { 1 } : wanted;

    constexpr auto group = (size_t) FuzzCore::groupSize;
    jassert (block.getNumSamples() % group == 0);

    for (size_t i = 0; i < block.getNumSamples(); i += group)
    {
        if (untilControl == 0)
        {
            untilControl = controlInterval;

            if (sustainKnob.isSmoothing() || toneKnob.isSmoothing() || trebleCut.isSmoothing())
            {
                sustainKnob.skip (controlInterval);
                toneKnob.skip (controlInterval);
                trebleCut.skip (controlInterval);
                updateCircuit();
            }
        }

        untilControl -= (int) group;

        for (size_t ch = 0; ch < used; ++ch)
        {
            auto* samples = block.getChannelPointer (ch) + i;
            std::array<double, group> volts;

            for (size_t k = 0; k < group; ++k)
                volts[k] = samples[k] * fullScaleVolts;

            circuits[ch].process (volts.data());

            for (size_t k = 0; k < group; ++k)
                samples[k] = (float) (volts[k] / fullScaleVolts);
        }
    }

    if (used < wanted)
        juce::FloatVectorOperations::copy (block.getChannelPointer (1), block.getChannelPointer (0), (int) block.getNumSamples());
}

void Pelo::processEffect (juce::AudioBuffer<float>& buffer)
{
    sustainKnob.setTargetValue (sustain * 0.01f);
    toneKnob.setTargetValue (tone * 0.01f);
    trebleCut.setTargetValue (wicker > 0.5f ? 0.0f : 1.0f);
    volumeKnob.setTargetValue (volume * 0.01f);
    blendKnob.setTargetValue (blend * 0.01f);
    midsSwitch.set (midsOn > 0.5f);
    midsEq.set (mids, freq, highQ > 0.5f);
    noiseGate.set (gate > 0.1f, juce::jmap (gate * 0.01f, gateLowestDb, gateHighestDb));

    const auto used = buffer.getNumChannels(), samples = buffer.getNumSamples();

    for (int ch = 0; ch < used; ++ch)
        clean.copyFrom (ch, 0, buffer, ch, 0, samples);

    // Most guitar tracks carry the same signal left and right. Then the circuit is solved only once.
    if (used > 1)
    {
        if (std::equal (buffer.getReadPointer (0), buffer.getReadPointer (0) + samples, buffer.getReadPointer (1)))
        {
            // After a second of equal input both circuits have reached the same state.
            identicalSamples = juce::jmin (identicalSamples + samples, 1 << 24);

            if (identicalSamples > sampleRate)
                channelsIdentical = true;
        }
        else
        {
            identicalSamples = 0;

            if (std::exchange (channelsIdentical, false))
                circuits[1].copyStateFrom (circuits[0]);
        }
    }

    juce::dsp::AudioBlock<float> block (buffer);
    runCircuit (oversampling->processSamplesUp (block));
    oversampling->processSamplesDown (block);

    for (int i = 0; i < samples; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < used; ++ch)
            peak = juce::jmax (peak, std::abs (clean.getSample (ch, i)));

        const auto wet = blendKnob.getNextValue(), withMids = midsSwitch.next();
        const auto level = volumeKnob.getNextValue() * noiseGate.next (peak);
        midsEq.nextFrame();

        for (int ch = 0; ch < used; ++ch)
        {
            cleanDelay.pushSample (ch, clean.getSample (ch, i));
            const auto fuzz = buffer.getSample (ch, i);
            const auto shaped = fuzz + withMids * (midsEq.process (ch, fuzz) - fuzz);
            const auto direct = cleanDelay.popSample (ch) * cleanGain;
            buffer.setSample (ch, i, level * (direct + wet * (shaped - direct)));
        }
    }
}

PedalLayout Pelo::createLayout()
{
    namespace at = pelo_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (PeloAssets::enclosure_png, PeloAssets::enclosure_pngSize),
             .knobs = { { "volume", at::volume }, { "blend", at::blend }, { "tone", at::tone }, { "sustain", at::sustain },
                        { "gate", at::gate }, { "mids", at::mids }, { "freq", at::freq } },
             .knobStyle = PedalLayout::KnobStyle::smooth,
             .pictures = juce::ImageCache::getFromMemory (PeloAssets::switches_png, PeloAssets::switches_pngSize),
             .painted = { { "wicker",  at::wickerArea,  at::wickerPicture },
                          { "high_q",  at::high_qArea,  at::high_qPicture },
                          { "mids_on", at::mids_onArea, at::mids_onPicture, Kind::foot },
                          { "on",      at::onArea,      at::onPicture,      Kind::foot },
                          { "mids_on", at::midsLightArea, at::midsLightPicture, Kind::light },
                          { "on",      at::lightArea,     at::lightPicture,     Kind::light } } };
}
}
