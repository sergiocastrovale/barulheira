#include "Birra.h"
#include "BirraAssets.h"
#include "BirraLayout.h"

namespace barulheira
{
Birra::Birra (ParameterState& state) : CircuitStage (state, "birra", { "pedal" })
{
}

PedalType Birra::type()
{
    return { "birra", "Birra", juce::Colour (0xff8d9094), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("pedal",   "Pedal",   60.0f);
                 p.choice  ("version", "Circuit", { "1967", "1991, With Buffer" }, 0);
                 p.choice  ("source",  "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Birra> (state); },
             "WAH WITH A TREADLE" };
}

BirraCircuit::Controls Birra::getControls() const
{
    const auto choices = getSwitches();
    return { knob (0), (BirraCircuit::Version) (choices / 10), (BirraCircuit::Source) (choices % 10) };
}

PedalLayout Birra::createLayout()
{
    namespace at = birra_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (BirraAssets::enclosure_png, BirraAssets::enclosure_pngSize),
             .choices = { { "version", "Circuit" }, { "source", "Plugged into it" } },
             .treadle = PedalLayout::Treadle { "pedal", "on", at::treadleArea, at::toe,
                                               juce::ImageCache::getFromMemory (BirraAssets::treadle_jpg, BirraAssets::treadle_jpgSize),
                                               juce::ImageCache::getFromMemory (BirraAssets::treadle_alpha_png, BirraAssets::treadle_alpha_pngSize) } };
}
}
