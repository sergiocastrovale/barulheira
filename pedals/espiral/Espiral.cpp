#include "Espiral.h"
#include "EspiralAssets.h"
#include "EspiralLayout.h"

namespace barulheira
{
Espiral::Espiral (ParameterState& state) : Pedal (state, "espiral")
{
}

PedalType Espiral::type()
{
    return { "espiral", "Espiral", juce::Colour (0xffb9d13a), false,
             [] (ParameterList& p)
             {
                 p.onOff     ("on",    "On",    false);
                 // At its start the sweep stands still.
                 p.percentAs ("rate",  "Rate",  38.0f, "s", [] (float knob) { return knob > 0.0f ? Phaser::cycleSeconds (knob) : std::numeric_limits<double>::infinity(); });
                 p.percent   ("depth", "Depth", 80.0f);
                 p.percent   ("res",   "Res",   30.0f);
                 p.choice    ("stage", "Stage", { "4 Stages", "8 Stages", "10 Stages", "12 Stages", "Fall", "Rise", "Step" }, 0);
                 p.onOff     ("sync",  "Sync",  false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Espiral> (state); } };
}

double Espiral::nearestNote (double beats)
{
    auto best = 1.0;

    for (auto note = 1.0 / 32.0; note < 100.0; note *= 2.0)
        for (const auto length : { note, 1.5 * note })
            if (std::abs (std::log (length / beats)) < std::abs (std::log (best / beats)))
                best = length;

    return best;
}

Phaser::Settings Espiral::settings() const
{
    Phaser::Settings s { depth * 0.01f, res * 0.01f, juce::roundToInt (stage.load()), rate > 0.0f ? Phaser::cycleSeconds (rate * 0.01f) : 0.0, {} };

    if (sync > 0.5f && transport.beatsPerMinute > 0.0 && s.seconds > 0.0)
    {
        const auto secondsPerBeat = 60.0 / transport.beatsPerMinute, beats = nearestNote (s.seconds / secondsPerBeat);
        s.seconds = beats * secondsPerBeat;

        if (transport.playing)
            s.songCycles = transport.beat / beats;
    }

    return s;
}

void Espiral::processEffect (juce::AudioBuffer<float>& buffer)
{
    phaser.process (buffer.getArrayOfWritePointers(), buffer.getNumChannels(), buffer.getNumSamples(), settings());
}

PedalLayout Espiral::createLayout()
{
    namespace at = espiral_layout;

    return { juce::ImageCache::getFromMemory (EspiralAssets::enclosure_png, EspiralAssets::enclosure_pngSize),
             { { "rate", at::rate }, { "depth", at::depth }, { "res", at::res }, { "stage", at::stage } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } },
             { { "sync", at::syncToggle } } };
}
}
