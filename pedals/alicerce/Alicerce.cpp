#include "Alicerce.h"
#include "AlicerceAssets.h"
#include "AlicerceLayout.h"

namespace barulheira
{
Alicerce::Alicerce (ParameterState& state) : CircuitStage (state, "alicerce", { "presence", "drive", "blend", "bass", "treble", "level" })
{
}

PedalType Alicerce::type()
{
    return { "alicerce", "Alicerce", juce::Colour (0xffd8d23a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("presence", "Presence", 40.0f);
                 p.percent ("drive",    "Drive",    40.0f);
                 p.percent ("blend",    "Blend",    100.0f);
                 p.percent ("bass",     "Bass",     50.0f);
                 p.percent ("treble",   "Treble",   50.0f);
                 p.percent ("level",    "Level",    50.0f);
                 p.choice  ("phantom",  "Power",    { "9 V", "Phantom" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Alicerce> (state); },
             "BASS PREAMP + CABINET" };
}

AlicerceCircuit::Controls Alicerce::getControls() const
{
    return { knob (0), knob (1), knob (3), knob (4), knob (2), knob (5), getSwitches() > 0 };
}

PedalLayout Alicerce::createLayout()
{
    namespace at = alicerce_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (AlicerceAssets::enclosure_png, AlicerceAssets::enclosure_pngSize),
             .knobs = { { "presence", at::presence }, { "drive", at::drive }, { "blend", at::blend }, { "bass", at::bass }, { "treble", at::treble }, { "level", at::level } },
             .knobStyle = PedalLayout::KnobStyle::fluted,
             .pictures = juce::ImageCache::getFromMemory (AlicerceAssets::switches_png, AlicerceAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light },
                          { "phantom", at::phantomArea, at::phantomPicture } } };
}
}
