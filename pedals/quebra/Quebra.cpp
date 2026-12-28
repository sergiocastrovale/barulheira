#include "Quebra.h"
#include "QuebraAssets.h"
#include "QuebraLayout.h"

namespace barulheira
{
Quebra::Quebra (ParameterState& state) : CircuitStage (state, "quebra", { "gain", "tone", "volume" })
{
}

PedalType Quebra::type()
{
    return { "quebra", juce::String::fromUTF8 ("Quebra-Mágoas"), juce::Colour (0xff2f9be0), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("gain",    "Gain",    50.0f);
                 p.percent ("tone",    "Tone",    60.0f);
                 p.percent ("volume",  "Volume",  75.0f);
                 p.choice  ("version", "Version", { "First", "Second" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Quebra> (state); },
             "BLUES OVERDRIVE" };
}

PedalLayout Quebra::createLayout()
{
    namespace at = quebra_layout;

    return { .enclosure = Artwork (QuebraAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "gain", at::gain }, { "tone", at::tone }, { "volume", at::volume } },
             .knobStyle = PedalLayout::KnobStyle::azure,
             .pictures = Artwork (QuebraAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .choices = { { "version", "Version" } } };
}
}
