#include "Abraco.h"
#include "AbracoAssets.h"
#include "AbracoLayout.h"

namespace barulheira
{
Abraco::Abraco (ParameterState& state) : CircuitStage (state, "abraco", { "volume", "blend" })
{
}

PedalType Abraco::type()
{
    return { "abraco", juce::String::fromUTF8 ("Abraço"), juce::Colour (0xffe9e9e6), false,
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
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Abraco> (state); },
             "SMALL COMPRESSOR" };
}

AbracoCircuit::Controls Abraco::getControls() const
{
    return { knob (0), knob (1), chosen (sustain), chosen (speed), chosen (highCut) == 1, chosen (pad) == 1, (AbracoCircuit::Source) chosen (source) };
}

int Abraco::getSwitches() const
{
    return chosen (sustain) + 4 * chosen (speed) + 16 * chosen (highCut) + 32 * chosen (pad) + 64 * chosen (source);
}

PedalLayout Abraco::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = abraco_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (AbracoAssets::enclosure_png, AbracoAssets::enclosure_pngSize),
             .knobs = { { "blend", at::blend }, { "volume", at::volume } },
             .knobStyle = PedalLayout::KnobStyle::frost,
             .pictures = juce::ImageCache::getFromMemory (AbracoAssets::switches_png, AbracoAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { "sustain", at::sustainArea, at::sustainPicture } },
             .choices = { { "speed", "Attack and release" }, { "high_cut", "High cut" }, { "pad", "Input pad" }, { "source", "Plugged into it" } } };
}
}
