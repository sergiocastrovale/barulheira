#include "Saudade.h"
#include "SaudadeAssets.h"
#include "SaudadeLayout.h"
#include "NoteLength.h"

namespace barulheira
{
Saudade::Saudade (ParameterState& state) : CircuitStage (state, "saudade", { "delay", "blend", "feedback" })
{
}

PedalType Saudade::type()
{
    return { "saudade", "Saudade", juce::Colour (0xffd6a13a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",         false);
                 p.percentAs ("delay",  "Delay",      60.0f, "ms", [] (float knob) { return 1000.0 * SaudadeCircuit::seconds (knob); });
                 p.percent ("blend",    "Blend",      35.0f);
                 p.percent ("feedback", "Feedback",   55.0f);
                 p.onOff   ("mod",      "Modulation", false);
                 p.onOff   ("sync",     "Sync",       false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Saudade> (state); } };
}

double Saudade::delayInTime() const
{
    if (! follows())
        return knob (0);

    const auto beat = 60.0 / transport.beatsPerMinute, shortest = SaudadeCircuit::seconds (0.0), longest = SaudadeCircuit::seconds (1.0);
    const auto note = beat * nearestNote (SaudadeCircuit::seconds (knob (0)) / beat, shortest / beat, longest / beat);
    return (note - shortest) / (longest - shortest);
}

PedalLayout Saudade::createLayout()
{
    namespace at = saudade_layout;

    return { juce::ImageCache::getFromMemory (SaudadeAssets::enclosure_png, SaudadeAssets::enclosure_pngSize),
             { { "delay", at::delay }, { "blend", at::blend }, { "feedback", at::feedback } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } },
             { { "mod", at::modToggle }, { "sync", at::syncToggle } } };
}
}
