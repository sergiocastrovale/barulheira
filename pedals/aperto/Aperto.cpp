#include "Aperto.h"
#include "ApertoAssets.h"
#include "ApertoLayout.h"

namespace barulheira
{
Aperto::Aperto (ParameterState& state) : Pedal (state, "aperto")
{
}

PedalType Aperto::type()
{
    return { "aperto", "Aperto", juce::Colour (0xffc2beb6), true,
             [] (ParameterList& p)
             {
                 p.onOff    ("on",       "On",               true);
                 p.onOff    ("comp_on",  "Comp On",          true);
                 p.onOff    ("boost_on", "Boost On",         false);
                 p.percent  ("in",       "In",               40.0f);
                 p.percent  ("attrel1",  "Attack/Release 1", 50.0f);
                 p.percent  ("thru",     "Thru",             45.0f);
                 p.percent  ("attrel2",  "Attack/Release 2", 30.0f);
                 p.percent  ("dry",      "Dry",              0.0f);
                 p.percent  ("out",      "Out",              44.0f);
                 p.decibels ("boost",    "Boost",            0.0f,   24.0f, 6.0f);
                 p.decibels ("bass",     "Bass",             -12.0f, 12.0f, 0.0f);
                 p.decibels ("mid",      "Mid",              -12.0f, 12.0f, 0.0f);
                 p.decibels ("treble",   "Treble",           -12.0f, 12.0f, 0.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Aperto> (state); },
             "STACKED COMPRESSOR + CLEAN BOOST" };
}

std::array<float, dsp::ToneStack::numBands> Aperto::toneSettings() const
{
    return { bass.load(), mid.load(), treble.load() };
}

std::array<double, 4> Aperto::levelSettings() const
{
    return { StackedCompressor::inGain (in * 0.01), StackedCompressor::thruGain (thru * 0.01), dry * 0.01, StackedCompressor::outGain (out * 0.01) };
}

void Aperto::prepareEffect()
{
    const size_t doublings = sampleRate < 60000.0 ? 2 : sampleRate < 120000.0 ? 1 : 0;
    oversampling = std::make_unique<juce::dsp::Oversampling<float>> ((size_t) channels, doublings,
                                                                     juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampling->initProcessing ((size_t) maximumBlock);

    const auto delay = juce::roundToInt (oversampling->getLatencyInSamples());
    setEffectLatency (delay);
    cleanDelay.setMaximumDelayInSamples (juce::jmax (1, delay));
    cleanDelay.prepare ({ sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels });
    cleanDelay.setDelay ((float) delay);
    compressed.setSize (channels, maximumBlock);

    const auto fastRate = sampleRate * (double) oversampling->getOversamplingFactor();
    compressor.prepare (fastRate);
    for (auto& level : levels)
        level.reset (fastRate, 0.030);

    tone.prepare (sampleRate, toneSettings());
    boostGain.reset (sampleRate, 0.030);
}

void Aperto::resetEffect()
{
    oversampling->reset();
    cleanDelay.reset();
    compressor.reset();
    tone.reset (toneSettings());
    compSwitch.prepare (sampleRate, compOn > 0.5f);
    boostSwitch.prepare (sampleRate, boostOn > 0.5f);
    boostGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (boost.load()));

    const auto wanted = levelSettings();
    for (size_t i = 0; i < levels.size(); ++i)
        levels[i].setCurrentAndTargetValue (wanted[i]);
}

void Aperto::compress (juce::AudioBuffer<float>& buffer)
{
    const auto wanted = levelSettings();
    for (size_t i = 0; i < levels.size(); ++i)
        levels[i].setTargetValue (wanted[i]);

    compressor.setTimes (times1 * 0.01, times2 * 0.01);

    juce::dsp::AudioBlock<float> block (buffer);
    auto fast = oversampling->processSamplesUp (block);
    auto* left = fast.getChannelPointer (0);
    auto* right = fast.getChannelPointer (fast.getNumChannels() - 1);       // the same one in mono

    for (size_t i = 0; i < fast.getNumSamples(); ++i)
    {
        double l = left[i], r = right[i];
        compressor.process (l, r, { levels[0].getNextValue(), levels[1].getNextValue(), levels[2].getNextValue(), levels[3].getNextValue() });
        left[i] = (float) l;
        right[i] = (float) r;
    }

    oversampling->processSamplesDown (block);

    for (size_t stage = 0; stage < reductionDb.size(); ++stage)
        reductionDb[stage] = (float) compressor.reductionDb (stage);
}

void Aperto::processEffect (juce::AudioBuffer<float>& buffer)
{
    const auto used = buffer.getNumChannels(), samples = buffer.getNumSamples();
    compSwitch.set (compOn > 0.5f);
    boostSwitch.set (boostOn > 0.5f);
    boostGain.setTargetValue (juce::Decibels::decibelsToGain (boost.load()));
    tone.setGains (toneSettings());

    // The compressors keep running while Comp is off, so switching on starts from the right gain.
    juce::AudioBuffer<float> wet (compressed.getArrayOfWritePointers(), used, samples);
    for (int ch = 0; ch < used; ++ch)
        wet.copyFrom (ch, 0, buffer, ch, 0, samples);
    compress (wet);

    auto* const* data = buffer.getArrayOfWritePointers();

    for (int i = 0; i < samples; ++i)
    {
        const auto mix  = compSwitch.next();
        const auto lift = 1.0f + boostSwitch.next() * (boostGain.getNextValue() - 1.0f);

        for (int ch = 0; ch < used; ++ch)
        {
            cleanDelay.pushSample (ch, data[ch][i]);
            const auto clean = cleanDelay.popSample (ch);
            data[ch][i] = (clean + mix * (wet.getSample (ch, i) - clean)) * lift;
        }
    }

    tone.process (data, used, samples);
}

PedalLayout Aperto::createLayout()
{
    namespace at = aperto_layout;
    using Style = PedalLayout::KnobStyle;
    using Kind = PedalLayout::Painted::Kind;
    const auto meter = [this] (size_t stage) { return [this, stage] { return compOn > 0.5f ? juce::jlimit (0.0f, 1.0f, reductionDb[stage] / 15.0f) : 0.0f; }; };

    return { .enclosure = juce::ImageCache::getFromMemory (ApertoAssets::enclosure_png, ApertoAssets::enclosure_pngSize),
             .knobs = { { "in",    at::in },    { "attrel1", at::attrel1 }, { "thru", at::thru, Style::gilded }, { "attrel2", at::attrel2 }, { "dry", at::dry }, { "out", at::out },
                        { "boost", at::boost }, { "bass",    at::bass },    { "mid",  at::mid },  { "treble",  at::treble } },
             .knobStyle = Style::machined,
             .pictures = juce::ImageCache::getFromMemory (ApertoAssets::switches_png, ApertoAssets::switches_pngSize),
             .painted = { { "comp_on",  at::compArea,  at::compPicture,  Kind::foot },
                          { "boost_on", at::boostArea, at::boostPicture, Kind::foot },
                          { "comp_on",  at::jewelArea, at::jewelPicture, Kind::light },
                          { "boost_on", at::boostLightArea, at::boostLightPicture, Kind::light },
                          { .control = "comp_on", .area = at::stage1Area, .picture = at::stage1Picture, .kind = Kind::light, .brightness = meter (0) },
                          { .control = "comp_on", .area = at::stage2Area, .picture = at::stage2Picture, .kind = Kind::light, .brightness = meter (1) } } };
}
}
