#include "Cola.h"
#include "ColaAssets.h"
#include "ColaLayout.h"

namespace barulheira
{
Cola::Cola (ParameterState& state) : CircuitStage (state, "cola", { "volume", "blend" })
{
}

PedalType Cola::type()
{
    return { "cola", "Cola", juce::Colour (0xffe9e9e6), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("volume",   "Volume",   55.0f);
                 p.percent ("blend",    "Blend",    70.0f);
                 p.choice  ("sustain",  "Sustain",  { "High", "Low", "Mid" }, 2);
                 p.choice  ("speed",    "Attack and Release", { "Slow", "Medium", "Fast", "Fastest" }, 0);
                 p.choice  ("high_cut", "High Cut", { "Off", "On" }, 1);
                 p.choice  ("pad",      "Input Pad", { "Off", "On" }, 0);
                 p.choice  ("source",   "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Cola> (state); },
             "SMALL COMPRESSOR" };
}

ColaCircuit::Controls Cola::getControls() const
{
    return { knob (0), knob (1), chosen (sustain), chosen (speed), chosen (highCut) == 1, chosen (pad) == 1, (ColaCircuit::Source) chosen (source) };
}

int Cola::getSwitches() const
{
    return chosen (sustain) + 4 * chosen (speed) + 16 * chosen (highCut) + 32 * chosen (pad) + 64 * chosen (source);
}

PedalLayout Cola::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = cola_layout;

    return { .enclosure = Artwork (ColaAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "blend", at::blend }, { "volume", at::volume } },
             .knobStyle = PedalLayout::KnobStyle::frost,
             .pictures = Artwork (ColaAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { "sustain", at::sustainArea, at::sustainPicture } },
             .knobSize = at::knobSize,
             .choices = { { "speed", "Attack and release" }, { "high_cut", "High cut" }, { "pad", "Input pad" }, { "source", "Plugged into it" } } };
}
}
