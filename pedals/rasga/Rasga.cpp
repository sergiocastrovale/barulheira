#include "Rasga.h"
#include "RasgaAssets.h"
#include "RasgaLayout.h"

namespace barulheira
{
Rasga::Rasga (ParameterState& state) : CircuitStage (state, "rasga", { "drive", "high", "low", "level" })
{
}

PedalType Rasga::type()
{
    return { "rasga", "Rasga", juce::Colour (0xffe6dfc4), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",         false);
                 p.percent ("level", "Out Level",  42.0f);
                 p.percent ("high",  "Hi",         50.0f);
                 p.percent ("low",   "Lo",         50.0f);
                 p.percent ("drive", "Tube Drive", 50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Rasga> (state); },
             "TUBE OVERDRIVE" };
}

PedalLayout Rasga::createLayout()
{
    namespace at = rasga_layout;

    return { .enclosure = Artwork (RasgaAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "level", at::level }, { "high", at::high }, { "low", at::low }, { "drive", at::drive } },
             .knobStyle = PedalLayout::KnobStyle::canary,
             .pictures = Artwork (RasgaAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } } };
}
}
