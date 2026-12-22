#include "Aperto.h"
#include "ApertoAssets.h"
#include "ApertoLayout.h"

namespace barulheira
{
Aperto::Aperto()
    : BaseProcessor ("Aperto", { makeSwitch   ("comp_on",  "Comp On",  true),
                                 makeSwitch   ("boost_on", "Boost On", false),
                                 makePercent  ("comp",   "Comp",   40.0f),
                                 makePercent  ("blend",  "Blend",  100.0f),
                                 makeDecibels ("boost",  "Boost",  0.0f,   24.0f, 6.0f),
                                 makeDecibels ("bass",   "Bass",   -12.0f, 12.0f, 0.0f),
                                 makeDecibels ("mid",    "Mid",    -12.0f, 12.0f, 0.0f),
                                 makeDecibels ("treble", "Treble", -12.0f, 12.0f, 0.0f) })
{
}

std::array<float, dsp::ToneStack::numBands> Aperto::toneSettings() const
{
    return { bass.load(), mid.load(), treble.load() };
}

void Aperto::prepareEffect (double sampleRate)
{
    constexpr auto knobSeconds = 0.030;

    compressor.prepare (sampleRate);
    tone.prepare (sampleRate, toneSettings());
    compSwitch.prepare (sampleRate, compOn > 0.5f);
    boostSwitch.prepare (sampleRate, boostOn > 0.5f);

    for (auto* smoother : { &amount, &mix, &boostGain })
        smoother->reset (sampleRate, knobSeconds);

    amount.setCurrentAndTargetValue (comp * 0.01f);
    mix.setCurrentAndTargetValue (blend * 0.01f);
    boostGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (boost.load()));
}

void Aperto::resetEffect()
{
    compressor.reset();
    tone.reset();
}

void Aperto::processEffect (juce::AudioBuffer<float>& buffer)
{
    compSwitch.set (compOn > 0.5f);
    boostSwitch.set (boostOn > 0.5f);
    amount.setTargetValue (comp * 0.01f);
    mix.setTargetValue (blend * 0.01f);
    boostGain.setTargetValue (juce::Decibels::decibelsToGain (boost.load()));
    tone.setGains (toneSettings());

    const auto channels = buffer.getNumChannels();
    auto* const* data = buffer.getArrayOfWritePointers();

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        // The detector keeps running while Comp is off, so switching on starts from the right gain.
        const auto compGain = compressor.nextGain (data, channels, i, amount.getNextValue());
        const auto wet      = compSwitch.next() * mix.getNextValue();
        const auto lift     = boostSwitch.next() * (boostGain.getNextValue() - 1.0f);
        const auto gain     = (1.0f + wet * (compGain - 1.0f)) * (1.0f + lift);

        for (int ch = 0; ch < channels; ++ch)
            data[ch][i] *= gain;
    }

    tone.process (data, channels, buffer.getNumSamples());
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

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new barulheira::Aperto();
}
