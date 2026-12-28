#include "Fabrica.h"
#include "FabricaAssets.h"
#include "FabricaLayout.h"

namespace barulheira
{
Fabrica::Fabrica (ParameterState& state) : CircuitStage (state, "fabrica", { "volume", "gate", "comp", "drive", "stab" })
{
}

PedalType Fabrica::type()
{
    return { "fabrica", juce::String::fromUTF8 ("Fábrica"), juce::Colour (0xff2c9a4e), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",     false);
                 p.percent ("volume", "Volume", 10.0f);
                 p.percent ("gate",   "Gate",   80.0f);
                 p.percent ("comp",   "Comp",   20.0f);
                 p.percent ("drive",  "Drive",  100.0f);
                 p.percent ("stab",   "Stab",   100.0f);
                 p.choice  ("source", "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Fabrica> (state); },
             "UNSTABLE FUZZ" };
}

PedalLayout Fabrica::createLayout()
{
    namespace at = fabrica_layout;

    return { .enclosure = Artwork (FabricaAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "volume", at::volume }, { "gate", at::gate }, { "comp", at::comp }, { "drive", at::drive }, { "stab", at::stab } },
             .knobStyle = PedalLayout::KnobStyle::lobed,
             .pictures = Artwork (FabricaAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize,
             .choices = { { "source", "Plugged into it" } } };
}
}
