#include "Dado.h"
#include "DadoAssets.h"
#include "DadoLayout.h"

namespace barulheira
{
Dado::Dado (ParameterState& state) : CircuitStage (state, "dado", { "level", "gain" })
{
}

PedalType Dado::type()
{
    return { "dado", "Dado 250", juce::Colour (0xffe6d92e), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("level", "Level", 62.0f);
                 p.percent ("gain",  "Gain",  50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Dado> (state); },
             "OVERDRIVE PREAMP" };
}

PedalLayout Dado::createLayout()
{
    namespace at = dado_layout;

    return { .enclosure = Artwork (DadoAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "level", at::level }, { "gain", at::gain } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = Artwork (DadoAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize };
}
}
