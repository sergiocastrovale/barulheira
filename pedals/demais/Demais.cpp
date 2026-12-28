#include "Demais.h"
#include "DemaisAssets.h"
#include "DemaisLayout.h"

namespace barulheira
{
Demais::Demais (ParameterState& state) : CircuitStage (state, "demais", { "output", "distortion" })
{
}

PedalType Demais::type()
{
    return { "demais", "Demais", juce::Colour (0xffe0ae46), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",         "On",         false);
                 p.percent ("output",     "Output",     72.0f);
                 p.percent ("distortion", "Distortion", 50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Demais> (state); },
             "GERMANIUM DISTORTION" };
}

PedalLayout Demais::createLayout()
{
    namespace at = demais_layout;

    return { .enclosure = Artwork (DemaisAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "output", at::output }, { "distortion", at::distortion } },
             .knobStyle = PedalLayout::KnobStyle::lobed,
             .pictures = Artwork (DemaisAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } } };
}
}
