#include "Joia.h"
#include "JoiaAssets.h"
#include "JoiaLayout.h"

namespace barulheira
{
Joia::Joia (ParameterState& state) : CircuitStage (state, "joia", { "pedal" })
{
}

PedalType Joia::type()
{
    return { "joia", "Joia", juce::Colour (0xffb9bcc0), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("pedal",   "Pedal",   60.0f);
                 p.choice  ("source",  "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Joia> (state); },
             "ITALIAN WAH" };
}

JoiaCircuit::Controls Joia::getControls() const
{
    return { knob (0), (JoiaCircuit::Source) getSwitches() };
}

PedalLayout Joia::createLayout()
{
    namespace at = joia_layout;

    return { .enclosure = Artwork (JoiaAssets::getNamedResource, "enclosure.png"),
             .choices = { { "source", "Plugged into it" } },
             .treadle = PedalLayout::Treadle { "pedal", "on", at::treadleArea, at::toe,
                                               Artwork (JoiaAssets::getNamedResource, "treadle.jpg"),
                                               Artwork (JoiaAssets::getNamedResource, "treadle_alpha.png") } };
}
}
