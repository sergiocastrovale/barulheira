#include "Crista.h"
#include "CristaAssets.h"
#include "CristaLayout.h"

namespace barulheira
{
Crista::Crista (ParameterState& state) : CircuitStage (state, "crista", { "level", "tone", "gain" })
{
}

PedalType Crista::type()
{
    return { "crista", "Crista", juce::Colour (0xff1f8a7c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("level",    "Level",    12.0f);     // as loud as the clean signal, like the other pedals
                 p.percent ("tone",     "Tone",     50.0f);
                 p.percent ("gain",     "Gain",     45.0f);
                 p.choice  ("clipping", "Clipping", { "LED", "Open", "Silicon" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Crista> (state); } };
}

CristaCircuit::Controls Crista::getControls() const
{
    return { knob (2), knob (1), knob (0), (CristaCircuit::Clipping) getSwitches() };
}

PedalLayout Crista::createLayout()
{
    namespace at = crista_layout;

    return { juce::ImageCache::getFromMemory (CristaAssets::enclosure_png, CristaAssets::enclosure_pngSize),
             { { "level", at::level }, { "tone", at::tone }, { "gain", at::gain } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } },
             { { "clipping", at::clippingToggle } } };
}
}
