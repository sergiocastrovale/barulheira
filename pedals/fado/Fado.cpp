#include "Fado.h"
#include "FadoAssets.h"
#include "FadoLayout.h"

namespace barulheira
{
Fado::Fado (ParameterState& state) : CircuitStage (state, "fado", { "level", "tone", "gain" })
{
}

PedalType Fado::type()
{
    return { "fado", "Fado", juce::Colour (0xff6b3fa0), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("level", "Level", 32.0f);
                 p.percent ("tone",  "Tone",  50.0f);
                 p.percent ("gain",  "Gain",  45.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Fado> (state); } };
}

FadoCircuit::Controls Fado::getControls() const
{
    return { knob (2), knob (1), knob (0) };
}

PedalLayout Fado::createLayout()
{
    namespace at = fado_layout;

    return { juce::ImageCache::getFromMemory (FadoAssets::enclosure_png, FadoAssets::enclosure_pngSize),
             { { "level", at::level }, { "tone", at::tone }, { "gain", at::gain } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } } };
}
}
