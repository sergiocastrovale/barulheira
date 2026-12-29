#include "Amante.h"
#include "AmanteAssets.h"
#include "AmanteLayout.h"

namespace barulheira
{
Amante::Amante (ParameterState& state) : CircuitStage (state, "amante", { "rate", "range", "color" }), matrix (raw ("matrix"))
{
}

PedalType Amante::type()
{
    return { "amante", "Amante", juce::Colour (0xff2fa58c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",            false);
                 p.percent ("rate",   "Rate",          30.0f);
                 p.percent ("range",  "Range",         70.0f);
                 p.percent ("color",  "Color",         60.0f);
                 p.onOff   ("matrix", "Filter Matrix", false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Amante> (state); },
             "FLANGER / FILTER MATRIX" };
}

PedalLayout Amante::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = amante_layout;

    return { .enclosure = Artwork (AmanteAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "rate", at::rate }, { "range", at::range }, { "color", at::color } },
             .knobStyle = PedalLayout::KnobStyle::nib,
             .pictures = Artwork (AmanteAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "matrix", at::matrixArea, at::matrixPicture } } };
}
}
