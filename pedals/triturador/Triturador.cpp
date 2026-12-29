#include "Triturador.h"
#include "TrituradorAssets.h"
#include "TrituradorLayout.h"

namespace barulheira
{
Triturador::Triturador (ParameterState& state) : CircuitStage (state, "triturador", { "gain", "bass", "contour", "treble", "volume" })
{
}

PedalType Triturador::type()
{
    return { "triturador", "Triturador", juce::Colour (0xffb8a03c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("gain",    "Gain",    50.0f);
                 p.percent ("bass",    "Bass",    50.0f);
                 p.percent ("contour", "Contour", 40.0f);
                 p.percent ("treble",  "Treble",  60.0f);
                 p.percent ("volume",  "Volume",  62.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Triturador> (state); },
             "HIGH GAIN DISTORTION" };
}

PedalLayout Triturador::createLayout()
{
    namespace at = triturador_layout;

    return { .enclosure = Artwork (TrituradorAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "gain", at::gain },
                        { "bass", at::bass },
                        { "contour", at::contour },
                        { "treble", at::treble },
                        { "volume", at::volume } },
             .knobStyle = PedalLayout::KnobStyle::pewter,
             .pictures = Artwork (TrituradorAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize };
}
}
