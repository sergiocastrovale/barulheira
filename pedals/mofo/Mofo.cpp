#include "Mofo.h"
#include "MofoAssets.h"
#include "MofoLayout.h"

namespace barulheira
{
Mofo::Mofo (ParameterState& state) : CircuitStage (state, "mofo", { "volume", "tone", "sustain" })
{
}

PedalType Mofo::type()
{
    return { "mofo", "Mofo", juce::Colour (0xffc8283a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("volume",  "Volume",  22.0f);
                 p.percent ("tone",    "Tone",    50.0f);
                 p.percent ("sustain", "Sustain", 60.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Mofo> (state); },
             "OP-AMP FUZZ" };
}

PedalLayout Mofo::createLayout()
{
    namespace at = mofo_layout;

    return { .enclosure = Artwork (MofoAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "volume", at::volume }, { "tone", at::tone }, { "sustain", at::sustain } },
             .knobStyle = PedalLayout::KnobStyle::nib,
             .pictures = Artwork (MofoAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } } };
}
}
