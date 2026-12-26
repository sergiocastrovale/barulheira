#include "Mare.h"
#include "MareAssets.h"
#include "MareLayout.h"

namespace barulheira
{
Mare::Mare (ParameterState& state) : CircuitStage (state, "mare", { "level", "eq", "rate", "depth" }), stereo (raw ("stereo"))
{
}

PedalType Mare::type()
{
    return { "mare", juce::String::fromUTF8 ("Maré"), juce::Colour (0xff6fb4e4), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",           false);
                 p.percent ("level",  "Effect Level", 70.0f);
                 p.percent ("eq",     "EQ",           50.0f);
                 p.percent ("rate",   "Rate",         35.0f);
                 p.percent ("depth",  "Depth",        50.0f);
                 p.onOff   ("stereo", "Stereo",       false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Mare> (state); },
             "STEREO CHORUS" };
}

PedalLayout Mare::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = mare_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (MareAssets::enclosure_png, MareAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "eq", at::eq }, { "rate", at::rate }, { "depth", at::depth } },
             .knobStyle = PedalLayout::KnobStyle::pebble,
             .pictures = juce::ImageCache::getFromMemory (MareAssets::switches_png, MareAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { "stereo", at::stereoArea, at::stereoPicture, Kind::button } } };
}
}
