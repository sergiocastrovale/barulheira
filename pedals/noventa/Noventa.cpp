#include "Noventa.h"
#include "NoventaAssets.h"
#include "NoventaLayout.h"

namespace barulheira
{
Noventa::Noventa (ParameterState& state) : CircuitStage (state, "noventa", { "speed" })
{
}

PedalType Noventa::type()
{
    return { "noventa", "Noventa", juce::Colour (0xffe2661e), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("speed",   "Speed",   40.0f);
                 p.choice  ("version", "Circuit", { "Script Logo, 1974", "Block Logo, With Feedback" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Noventa> (state); },
             "ONE-KNOB PHASER" };
}

PedalLayout Noventa::createLayout()
{
    namespace at = noventa_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (NoventaAssets::enclosure_png, NoventaAssets::enclosure_pngSize),
             .knobs = { { "speed", at::speed } },
             .knobStyle = PedalLayout::KnobStyle::tyre,
             .pictures = juce::ImageCache::getFromMemory (NoventaAssets::switches_png, NoventaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } },
             .choices = { { "version", "Circuit" } } };
}
}
