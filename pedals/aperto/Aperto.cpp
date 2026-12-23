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
    return { "aperto", "Aperto", juce::Colour (0xff1d3f9c), true,
             [] (ParameterList& p)
             {
                 p.onOff    ("on",       "On",       true);
                 p.onOff    ("comp_on",  "Comp On",  true);
                 p.onOff    ("boost_on", "Boost On", false);
                 p.percent  ("comp",     "Comp",     40.0f);
                 p.percent  ("blend",    "Blend",    100.0f);
                 p.decibels ("boost",    "Boost",    0.0f,   24.0f, 6.0f);
                 p.decibels ("bass",     "Bass",     -12.0f, 12.0f, 0.0f);
                 p.decibels ("mid",      "Mid",      -12.0f, 12.0f, 0.0f);
                 p.decibels ("treble",   "Treble",   -12.0f, 12.0f, 0.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Aperto> (state); } };
}

std::array<float, dsp::ToneStack::numBands> Aperto::toneSettings() const
{
    return { bass.load(), mid.load(), treble.load() };
}

void Aperto::prepareEffect()
{
    compressor.prepare (sampleRate);
    tone.prepare (sampleRate, toneSettings());

    for (auto* smoother : { &amount, &mix, &boostGain })
        smoother->reset (sampleRate, 0.030);
}

void Aperto::resetEffect()
{
    compressor.reset();
    tone.reset (toneSettings());
    compSwitch.prepare (sampleRate, compOn > 0.5f);
    boostSwitch.prepare (sampleRate, boostOn > 0.5f);
    amount.setCurrentAndTargetValue (comp * 0.01f);
    mix.setCurrentAndTargetValue (blend * 0.01f);
    boostGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (boost.load()));
}

void Aperto::processEffect (juce::AudioBuffer<float>& buffer)
{
    compSwitch.set (compOn > 0.5f);
    boostSwitch.set (boostOn > 0.5f);
    amount.setTargetValue (comp * 0.01f);
    mix.setTargetValue (blend * 0.01f);
    boostGain.setTargetValue (juce::Decibels::decibelsToGain (boost.load()));
    tone.setGains (toneSettings());

    const auto used = buffer.getNumChannels();
    auto* const* data = buffer.getArrayOfWritePointers();

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        // The detector keeps running while Comp is off, so switching on starts from the right gain.
        const auto compGain = compressor.nextGain (data, used, i, amount.getNextValue());
        const auto wet      = compSwitch.next() * mix.getNextValue();
        const auto lift     = boostSwitch.next() * (boostGain.getNextValue() - 1.0f);
        const auto gain     = (1.0f + wet * (compGain - 1.0f)) * (1.0f + lift);

        for (int ch = 0; ch < used; ++ch)
            data[ch][i] *= gain;
    }

    tone.process (data, used, buffer.getNumSamples());
    reductionDb = compressor.currentReductionDb();
}

PedalLayout Aperto::createLayout()
{
    namespace at = aperto_layout;

    return { juce::ImageCache::getFromMemory (ApertoAssets::enclosure_png, ApertoAssets::enclosure_pngSize),
             { { "comp",  at::comp },  { "blend", at::blend }, { "boost",  at::boost },
               { "bass",  at::bass },  { "mid",   at::mid },   { "treble", at::treble } },
             { { "comp_on",  at::compSwitch,  at::compLed,
                 [this] { return compOn > 0.5f ? 1.0f - 0.7f * juce::jlimit (0.0f, 1.0f, reductionDb / 16.0f) : 0.0f; } },
               { "boost_on", at::boostSwitch, at::boostLed,
                 [this] { return boostOn > 0.5f ? 1.0f : 0.0f; } } } };
}
}
