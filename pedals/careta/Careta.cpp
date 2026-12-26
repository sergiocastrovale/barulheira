#include "Careta.h"
#include "CaretaAssets.h"
#include "CaretaLayout.h"

namespace barulheira
{
Careta::Careta (ParameterState& state) : CircuitStage (state, "careta", { "volume", "fuzz" })
{
}

PedalType Careta::type()
{
    return { "careta", "Careta", juce::Colour (0xff3f8396), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",          false);
                 p.percent ("volume",  "Volume",      90.0f);
                 p.percent ("fuzz",    "Fuzz",        80.0f);
                 p.choice  ("version", "Transistors", { "Silicon", "Germanium" }, 0);
                 p.choice  ("source",  "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Careta> (state); },
             "SIXTIES FUZZ" };
}

CaretaCircuit::Controls Careta::getControls() const
{
    const auto choices = getSwitches();
    return { knob (0), knob (1), (CaretaCircuit::Version) (choices / 10), (CaretaCircuit::Source) (choices % 10) };
}

PedalLayout Careta::createLayout()
{
    namespace at = careta_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (CaretaAssets::enclosure_png, CaretaAssets::enclosure_pngSize),
             .knobs = { { "volume", at::volume }, { "fuzz", at::fuzz } },
             .knobStyle = PedalLayout::KnobStyle::hat,
             .pictures = juce::ImageCache::getFromMemory (CaretaAssets::switches_png, CaretaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } },
             .choices = { { "version", "Transistors" }, { "source", "Plugged into it" } } };
}
}
