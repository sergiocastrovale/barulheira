#include "Chefia.h"
#include "ChefiaAssets.h"
#include "ChefiaLayout.h"

namespace barulheira
{
Chefia::Chefia (ParameterState& state) : CircuitStage (state, "chefia", { "gain", "bass", "middle", "treble", "level" })
{
}

PedalType Chefia::type()
{
    return { "chefia", "Chefia", juce::Colour (0xffc23a34), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",     false);
                 p.percent ("gain",   "Gain",   50.0f);
                 p.percent ("bass",   "Bass",   50.0f);
                 p.percent ("middle", "Middle", 50.0f);
                 p.percent ("treble", "Treble", 50.0f);
                 p.percent ("level",  "Level",  55.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Chefia> (state); },
             "BRITISH DISTORTION" };
}

PedalLayout Chefia::createLayout()
{
    namespace at = chefia_layout;

    return { .enclosure = Artwork (ChefiaAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "gain", at::gain, PedalLayout::KnobStyle::scarlet },
                        { "bass", at::bass },
                        { "middle", at::middle },
                        { "treble", at::treble },
                        { "level", at::level, PedalLayout::KnobStyle::amber } },
             .knobStyle = PedalLayout::KnobStyle::azure,
             .pictures = Artwork (ChefiaAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize };
}
}
