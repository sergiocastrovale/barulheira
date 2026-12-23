#include "Saudade.h"
#include "SaudadeAssets.h"
#include "SaudadeLayout.h"

namespace barulheira
{
Saudade::Saudade (ParameterState& state) : CircuitPedal (state, "saudade", { "delay", "blend", "feedback" })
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
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Saudade> (state); } };
}

PedalLayout Saudade::createLayout()
{
    namespace at = saudade_layout;

    return { juce::ImageCache::getFromMemory (SaudadeAssets::enclosure_png, SaudadeAssets::enclosure_pngSize),
             { { "delay", at::delay }, { "blend", at::blend }, { "feedback", at::feedback } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } },
             { { "mod", at::modToggle } } };
}
}
