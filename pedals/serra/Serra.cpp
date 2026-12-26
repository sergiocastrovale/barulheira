#include "Serra.h"
#include "SerraAssets.h"
#include "SerraLayout.h"

namespace barulheira
{
Serra::Serra (ParameterState& state) : CircuitStage (state, "serra", { "low", "high", "level", "dist" })
{
}

PedalType Serra::type()
{
    return { "serra", "Serra", juce::Colour (0xff4a3a2c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",             false);
                 p.percent ("level", "Level",          75.0f);
                 p.percent ("low",   "Color Mix Low",  50.0f);
                 p.percent ("high",  "Color Mix High", 50.0f);
                 p.percent ("dist",  "Distortion",     50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Serra> (state); },
             "CHAINSAW DISTORTION" };
}

PedalLayout Serra::createLayout()
{
    namespace at = serra_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (SerraAssets::enclosure_png, SerraAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "low", at::low }, { "high", at::high }, { "dist", at::dist } },
             .knobStyle = PedalLayout::KnobStyle::peg,
             .pictures = juce::ImageCache::getFromMemory (SerraAssets::switches_png, SerraAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } } };
}
}
