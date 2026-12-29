#include "Pedrinha.h"
#include "PedrinhaAssets.h"
#include "PedrinhaLayout.h"

namespace barulheira
{
Pedrinha::Pedrinha (ParameterState& state) : CircuitStage (state, "pedrinha", { "rate" })
{
}

PedalType Pedrinha::type()
{
    return { "pedrinha", "Pedrinha", juce::Colour (0xffd2622a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("rate",  "Rate",  45.0f);
                 p.onOff   ("color", "Color", false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Pedrinha> (state); },
             "SMOOTH PHASER" };
}

PedalLayout Pedrinha::createLayout()
{
    namespace at = pedrinha_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = Artwork (PedrinhaAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "rate", at::rate } },
             .knobStyle = PedalLayout::KnobStyle::drum,
             .pictures = Artwork (PedrinhaAssets::getNamedResource, "switches.png"),
             .painted = { { "color", at::colorArea, at::colorPicture },
                          { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } },
             .knobSize = at::knobSize };
}
}
