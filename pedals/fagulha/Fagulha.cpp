#include "Fagulha.h"
#include "FagulhaAssets.h"
#include "FagulhaLayout.h"

namespace barulheira
{
Fagulha::Fagulha (ParameterState& state) : CircuitStage (state, "fagulha", { "drive", "level" })
{
}

PedalType Fagulha::type()
{
    return { "fagulha", "Fagulha", juce::Colour (0xfff0b030), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("drive", "Drive", 40.0f);
                 p.percent ("level", "Level", 42.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Fagulha> (state); },
             "FIRST OF ITS KIND" };
}

PedalLayout Fagulha::createLayout()
{
    namespace at = fagulha_layout;

    return { .enclosure = Artwork (FagulhaAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "level", at::level }, { "drive", at::drive } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = Artwork (FagulhaAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize };
}
}
