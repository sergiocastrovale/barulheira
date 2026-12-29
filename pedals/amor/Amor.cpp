#include "Amor.h"
#include "AmorAssets.h"
#include "AmorLayout.h"

namespace barulheira
{
Amor::Amor (ParameterState& state) : CircuitStage (state, "amor", { "rate", "range", "color" }), matrix (raw ("matrix"))
{
}

PedalType Amor::type()
{
    return { "amor", "Amor", juce::Colour (0xff2fa58c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",            false);
                 p.percent ("rate",   "Rate",          30.0f);
                 p.percent ("range",  "Range",         70.0f);
                 p.percent ("color",  "Color",         60.0f);
                 p.onOff   ("matrix", "Filter Matrix", false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Amor> (state); },
             "FLANGER / FILTER MATRIX" };
}

PedalLayout Amor::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = amor_layout;

    return { .enclosure = Artwork (AmorAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "rate", at::rate }, { "range", at::range }, { "color", at::color } },
             .knobStyle = PedalLayout::KnobStyle::nib,
             .pictures = Artwork (AmorAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "matrix", at::matrixArea, at::matrixPicture } } };
}
}
