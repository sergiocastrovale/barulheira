#include "Couteiro.h"
#include "CouteiroAssets.h"
#include "CouteiroLayout.h"

namespace barulheira
{
Couteiro::Couteiro (ParameterState& state) : CircuitStage (state, "couteiro", { "boost" })
{
}

PedalType Couteiro::type()
{
    return { "couteiro", "Couteiro", juce::Colour (0xff8aa0ad), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",    false);
                 p.percent ("boost",  "Boost", 60.0f);
                 p.choice  ("source", "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Couteiro> (state); },
             "TREBLE BOOSTER" };
}

PedalLayout Couteiro::createLayout()
{
    namespace at = couteiro_layout;

    return { .enclosure = Artwork (CouteiroAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "boost", at::boost } },
             .knobStyle = PedalLayout::KnobStyle::notched,
             .pictures = Artwork (CouteiroAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture } },
             .choices = { { "source", "Plugged into it" } } };
}
}
