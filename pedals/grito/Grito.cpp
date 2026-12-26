#include "Grito.h"
#include "GritoAssets.h"
#include "GritoLayout.h"

namespace barulheira
{
Grito::Grito (ParameterState& state) : CircuitStage (state, "grito", { "drive", "tone", "level" })
{
}

PedalType Grito::type()
{
    return { "grito", "Grito", juce::Colour (0xff00935f), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",        false);
                 p.percent ("drive", "Overdrive", 45.0f);
                 p.percent ("tone",  "Tone",      50.0f);
                 p.percent ("level", "Level",     47.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Grito> (state); },
             "MID-HUMP OVERDRIVE" };
}

PedalLayout Grito::createLayout()
{
    namespace at = grito_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (GritoAssets::enclosure_png, GritoAssets::enclosure_pngSize),
             .knobs = { { "drive", at::drive }, { "tone", at::tone }, { "level", at::level } },
             .knobStyle = PedalLayout::KnobStyle::grip,
             .pictures = juce::ImageCache::getFromMemory (GritoAssets::switches_png, GritoAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } } };
}
}
