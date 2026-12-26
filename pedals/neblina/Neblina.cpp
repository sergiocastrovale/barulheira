#include "Neblina.h"
#include "NeblinaAssets.h"
#include "NeblinaLayout.h"

namespace barulheira
{
Neblina::Neblina (ParameterState& state) : Pedal (state, "neblina")
{
}

PedalType Neblina::type()
{
    return { "neblina", "Neblina", juce::Colour (0xff0b93c4), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",        false);
                 p.percent ("decay",    "Decay",     45.0f);
                 p.percentAs ("predelay", "Pre-Delay", 20.0f, "ms", [] (float knob) { return 1000.0 * (double) Reverb::preDelaySeconds (knob); });
                 p.percent ("mix",      "Mix",       50.0f);
                 p.percent ("low",      "Low",       70.0f);
                 p.percent ("high",     "High",      60.0f);
                 p.percent ("shimmer",  "Shimmer",   0.0f);
                 p.choice  ("verb",     "Verb",      { "Plate", "Room", "Spring" }, 0);
                 p.choice  ("mod",      "Mod",       { "Off", "Light", "Deep" }, 1);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Neblina> (state); },
             "PLATE + ROOM + SPRING REVERB" };
}

Reverb::Settings Neblina::settings() const
{
    return { decay * 0.01f, preDelay * 0.01f, low * 0.01f, high * 0.01f, shimmer * 0.01f, juce::roundToInt (verb.load()), juce::roundToInt (mod.load()) };
}

/** The manual puts the 50/50 mix at about three o'clock, a quarter turn from the end. */
void Neblina::setMix (bool atOnce)
{
    const auto turn = std::pow (mix * 0.01f, 2.41f) * juce::MathConstants<float>::halfPi;

    for (auto [gain, wanted] : { std::pair (&dryGain, std::cos (turn)), std::pair (&wetGain, std::sin (turn)) })
        if (atOnce)
            gain->setCurrentAndTargetValue (wanted);
        else
            gain->setTargetValue (wanted);
}

void Neblina::prepareEffect()
{
    reverb.prepare (sampleRate);
    wet.setSize (2, maximumBlock);
    dryGain.reset (sampleRate, 0.030);
    wetGain.reset (sampleRate, 0.030);
}

void Neblina::resetEffect()
{
    reverb.reset (settings());
    setMix (true);
}

void Neblina::processEffect (juce::AudioBuffer<float>& buffer)
{
    const auto used = buffer.getNumChannels();
    const auto samples = buffer.getNumSamples();
    setMix (false);

    for (int side = 0; side < 2; ++side)
        wet.copyFrom (side, 0, buffer, juce::jmin (side, used - 1), 0, samples);

    reverb.process (wet.getWritePointer (0), wet.getWritePointer (1), samples, settings());

    for (int i = 0; i < samples; ++i)
    {
        const auto clean = dryGain.getNextValue(), reverberated = wetGain.getNextValue();

        for (int ch = 0; ch < used; ++ch)
            buffer.setSample (ch, i, clean * buffer.getSample (ch, i) + reverberated * wet.getSample (ch, i));
    }
}

PedalLayout Neblina::createLayout()
{
    namespace at = neblina_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (NeblinaAssets::enclosure_png, NeblinaAssets::enclosure_pngSize),
             .knobs = { { "decay", at::decay }, { "predelay", at::predelay }, { "mix",     at::mix },
                        { "low",   at::low },   { "high",     at::high },     { "shimmer", at::shimmer } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = juce::ImageCache::getFromMemory (NeblinaAssets::switches_png, NeblinaAssets::switches_pngSize),
             .painted = { { "verb", at::verbArea, at::verbPicture },
                          { "mod",  at::modArea,  at::modPicture },
                          { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } },
             .knobSize = at::knobSize };
}
}
