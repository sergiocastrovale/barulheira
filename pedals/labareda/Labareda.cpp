#include "Labareda.h"
#include "LabaredaAssets.h"
#include "LabaredaLayout.h"

namespace barulheira
{
Labareda::Labareda (ParameterState& state) : CircuitStage (state, "labareda", { "level", "tone", "dist" })
{
}

PedalType Labareda::type()
{
    return { "labareda", "Labareda", juce::Colour (0xffee7a12), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",         false);
                 p.percent ("level", "Level",      50.0f);
                 p.percent ("tone",  "Tone",       50.0f);
                 p.percent ("dist",  "Distortion", 50.0f);
                 p.choice  ("turbo", "Turbo",      { "I", "II" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Labareda> (state); },
             "DISTORTION WITH TWO MODES" };
}

PedalLayout Labareda::createLayout()
{
    namespace at = labareda_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (LabaredaAssets::enclosure_png, LabaredaAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "tone", at::tone }, { "dist", at::dist }, { .control = "turbo", .centre = at::turbo, .turn = at::turboTurn } },
             .knobStyle = PedalLayout::KnobStyle::peg,
             .pictures = juce::ImageCache::getFromMemory (LabaredaAssets::switches_png, LabaredaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } },
             .knobSize = at::knobSize };
}
}
