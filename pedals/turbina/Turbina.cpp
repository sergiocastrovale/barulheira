#include "Turbina.h"
#include "TurbinaAssets.h"
#include "TurbinaLayout.h"

namespace barulheira
{
Turbina::Turbina (ParameterState& state) : CircuitPedal (state, "turbina", { "rate", "regen" })
{
}

PedalType Turbina::type()
{
    return { "turbina", "Turbina", juce::Colour (0xffc8641e), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",           false);
                 p.percent ("rate",  "Rate",         35.0f);
                 p.percent ("regen", "Regeneration", 50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Turbina> (state); } };
}

PedalLayout Turbina::createLayout()
{
    namespace at = turbina_layout;

    return { juce::ImageCache::getFromMemory (TurbinaAssets::enclosure_png, TurbinaAssets::enclosure_pngSize),
             { { "rate", at::rate }, { "regen", at::regen } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } } };
}
}
