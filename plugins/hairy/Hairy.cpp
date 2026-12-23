#include "Hairy.h"
#include "HairyAssets.h"
#include "HairyLayout.h"

namespace barulheira
{
Hairy::Hairy()
    : BaseProcessor ("Hairy", { makePercent  ("volume",  "Volume",    25.0f),
                                makePercent  ("blend",   "Blend",     100.0f),
                                makePercent  ("tone",    "Tone",      50.0f),
                                makePercent  ("sustain", "Sustain",   60.0f),
                                makePercent  ("gate",    "Gate",      0.0f),
                                makeDecibels ("mids",    "Mids",      -MidsEq::maxBoostDb, MidsEq::maxBoostDb, 0.0f),
                                makeHertz    ("freq",    "Mids Freq", MidsEq::lowestHz, MidsEq::highestHz, 1000.0f),
                                makeSwitch   ("wicker",  "Wicker",    false),
                                makeSwitch   ("high_q",  "Mids High Q", false),
                                makeSwitch   ("mids_on", "Mids On",   false) })
{
}

void Hairy::prepareEffect (double sampleRate)
{
    // Around 700 kHz, whatever the project runs at. See FuzzCore::prepare().
    const size_t doublings = sampleRate < 60000.0 ? 4 : sampleRate < 120000.0 ? 3 : 2;
    const auto channels = (size_t) juce::jmax (1, getTotalNumOutputChannels());
    const auto block = juce::jmax (1, getBlockSize());

    oversampling = std::make_unique<juce::dsp::Oversampling<float>> (channels, doublings,
                                                                     juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampling->initProcessing ((size_t) block);
    circuitRate = sampleRate * (double) oversampling->getOversamplingFactor();

    const auto delay = juce::roundToInt (oversampling->getLatencyInSamples());
    setEffectLatency (delay);
    cleanDelay.setMaximumDelayInSamples (juce::jmax (1, delay));
    cleanDelay.prepare ({ sampleRate, (juce::uint32) block, (juce::uint32) channels });
    cleanDelay.setDelay ((float) delay);
    clean.setSize ((int) channels, block);

    const auto start = [] (Smoothed& s, double rate, double seconds, float value)
    {
        s.reset (rate, seconds);
        s.setCurrentAndTargetValue (value);
    };

    start (sustainKnob, circuitRate, 0.030, sustain * 0.01f);
    start (toneKnob,    circuitRate, 0.030, tone * 0.01f);
    start (trebleCut,   circuitRate, 0.010, wicker > 0.5f ? 0.0f : 1.0f);
    start (volumeKnob,  sampleRate,  0.030, volume * 0.01f);
    start (blendKnob,   sampleRate,  0.030, blend * 0.01f);

    midsSwitch.prepare (sampleRate, midsOn > 0.5f);
    midsEq.prepare (sampleRate, mids, freq, highQ > 0.5f);
    noiseGate.prepare (sampleRate);
    resetEffect();
}

void Hairy::resetEffect()
{
    updateCircuit();

    for (auto& circuit : circuits)
        circuit.prepare (circuitRate);

    oversampling->reset();
    cleanDelay.reset();
    midsEq.reset();
    noiseGate.reset();
    untilControl = 0;
    channelsIdentical = true;
}

void Hairy::updateCircuit()
{
    for (auto& circuit : circuits)
        circuit.setControls (sustainKnob.getCurrentValue(), toneKnob.getCurrentValue(), trebleCut.getCurrentValue());
}

void Hairy::runCircuit (juce::dsp::AudioBlock<float> block)
{
    const auto channels = block.getNumChannels();
    const auto used = channelsIdentical ? size_t { 1 } : channels;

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

    if (used < channels)
        juce::FloatVectorOperations::copy (block.getChannelPointer (1), block.getChannelPointer (0), (int) block.getNumSamples());
}

void Hairy::processEffect (juce::AudioBuffer<float>& buffer)
{
    sustainKnob.setTargetValue (sustain * 0.01f);
    toneKnob.setTargetValue (tone * 0.01f);
    trebleCut.setTargetValue (wicker > 0.5f ? 0.0f : 1.0f);
    volumeKnob.setTargetValue (volume * 0.01f);
    blendKnob.setTargetValue (blend * 0.01f);
    midsSwitch.set (midsOn > 0.5f);
    midsEq.set (mids, freq, highQ > 0.5f);
    noiseGate.set (gate * 0.01f);

    const auto channels = buffer.getNumChannels(), samples = buffer.getNumSamples();

    for (int ch = 0; ch < channels; ++ch)
        clean.copyFrom (ch, 0, buffer, ch, 0, samples);

    // Most guitar tracks carry the same signal left and right. Solve the circuit once until they differ.
    if (channelsIdentical && channels > 1 && ! std::equal (buffer.getReadPointer (0), buffer.getReadPointer (0) + samples, buffer.getReadPointer (1)))
    {
        channelsIdentical = false;
        circuits[1].copyStateFrom (circuits[0]);
    }

    juce::dsp::AudioBlock<float> block (buffer);
    runCircuit (oversampling->processSamplesUp (block));
    oversampling->processSamplesDown (block);

    for (int i = 0; i < samples; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            peak = juce::jmax (peak, std::abs (clean.getSample (ch, i)));

        const auto wet = blendKnob.getNextValue(), withMids = midsSwitch.next();
        const auto level = volumeKnob.getNextValue() * noiseGate.next (peak);
        midsEq.nextFrame();

        for (int ch = 0; ch < channels; ++ch)
        {
            cleanDelay.pushSample (ch, clean.getSample (ch, i));
            const auto fuzz = buffer.getSample (ch, i);
            const auto shaped = fuzz + withMids * (midsEq.process (ch, fuzz) - fuzz);
            const auto direct = cleanDelay.popSample (ch) * cleanGain;
            buffer.setSample (ch, i, level * (direct + wet * (shaped - direct)));
        }
    }
}

PedalLayout Hairy::createLayout()
{
    namespace at = hairy_layout;
    const auto& bypass = raw ("bypass");

    return { juce::ImageCache::getFromMemory (HairyAssets::enclosure_png, HairyAssets::enclosure_pngSize),
             { { "volume", at::volume }, { "blend", at::blend }, { "tone", at::tone }, { "sustain", at::sustain },
               { "gate", at::gate }, { "mids", at::mids }, { "freq", at::freq } },
             { { "mids_on", at::midsSwitch,   at::midsLed,   [this] { return midsOn > 0.5f ? 1.0f : 0.0f; } },
               { "bypass",  at::bypassSwitch, at::bypassLed, [&bypass] { return bypass > 0.5f ? 0.0f : 1.0f; } } },
             { { "wicker", at::wickerToggle }, { "high_q", at::highQToggle } } };
}
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new barulheira::Hairy();
}
