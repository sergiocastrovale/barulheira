#include "Abismo.h"
#include "AbismoAssets.h"
#include "AbismoLayout.h"

namespace barulheira
{
Abismo::Abismo (ParameterState& state) : CircuitStage (state, "abismo", { "oct2", "direct", "oct1" })
{
}

PedalType Abismo::type()
{
    return { "abismo", "Abismo", juce::Colour (0xff5c3b2c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",       false);
                 p.percent ("oct2",   "Octave 2", 0.0f);
                 p.percent ("direct", "Direct",   65.0f);
                 p.percent ("oct1",   "Octave 1", 75.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Abismo> (state); },
             "ONE + TWO OCTAVES DOWN" };
}

PedalLayout Abismo::createLayout()
{
    namespace at = abismo_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = Artwork (AbismoAssets::getNamedResource, "enclosure.png"),
             .knobs = { { .control = "oct2", .centre = at::oct2, .size = at::knobSize }, { "direct", at::direct, PedalLayout::KnobStyle::ribbed }, { .control = "oct1", .centre = at::oct1, .size = at::knobSize } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = Artwork (AbismoAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot }, { "on", at::lightArea, at::lightPicture, Kind::light } } };
}
}
