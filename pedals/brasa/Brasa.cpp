#include "Brasa.h"
#include "BrasaAssets.h"
#include "BrasaLayout.h"

namespace barulheira
{
Brasa::Brasa (ParameterState& state) : CircuitStage (state, "brasa", { "tone", "level", "dist" })
{
}

PedalType Brasa::type()
{
    return { "brasa", "Brasa", juce::Colour (0xffe37122), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",         false);
                 p.percent ("tone",  "Tone",       50.0f);
                 p.percent ("level", "Level",      75.0f);
                 p.percent ("dist",  "Distortion", 50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Brasa> (state); },
             "BRIGHT DISTORTION" };
}

PedalLayout Brasa::createLayout()
{
    namespace at = brasa_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (BrasaAssets::enclosure_png, BrasaAssets::enclosure_pngSize),
             .knobs = { { "tone", at::tone }, { "level", at::level, PedalLayout::KnobStyle::ribbed }, { "dist", at::dist } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = juce::ImageCache::getFromMemory (BrasaAssets::switches_png, BrasaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } } };
}
}
