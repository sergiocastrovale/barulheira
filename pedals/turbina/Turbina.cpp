#include "Turbina.h"
#include "TurbinaAssets.h"
#include "TurbinaLayout.h"

namespace barulheira
{
Turbina::Turbina (ParameterState& state) : CircuitStage (state, "turbina", { "rate", "regen" })
{
}

PedalType Turbina::type()
{
    return { "turbina", "Turbina", juce::Colour (0xff2a2a2e), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",           false);
                 p.percent ("rate",  "Rate",         35.0f);
                 p.percent ("regen", "Regeneration", 50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Turbina> (state); },
             "MICRO FLANGER" };
}

PedalLayout Turbina::createLayout()
{
    namespace at = turbina_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (TurbinaAssets::enclosure_png, TurbinaAssets::enclosure_pngSize),
             .knobs = { { "rate", at::rate }, { "regen", at::regen } },
             .knobStyle = PedalLayout::KnobStyle::lobed,
             .pictures = juce::ImageCache::getFromMemory (TurbinaAssets::switches_png, TurbinaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot }, { "on", at::lightArea, at::lightPicture, Kind::light } } };
}
}
