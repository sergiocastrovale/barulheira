#include "Pelucia.h"
#include "PeluciaAssets.h"
#include "PeluciaLayout.h"

namespace barulheira
{
Pelucia::Pelucia (ParameterState& state) : CircuitStage (state, "pelucia", { "volume", "tone", "sustain" })
{
}

PedalType Pelucia::type()
{
    return { "pelucia", juce::String::fromUTF8 ("Pel\xc3\xba" "cia"), juce::Colour (0xffc8283a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",      false);
                 p.percent ("volume",  "Volume",  22.0f);
                 p.percent ("tone",    "Tone",    50.0f);
                 p.percent ("sustain", "Sustain", 60.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Pelucia> (state); },
             "OP-AMP FUZZ" };
}

PedalLayout Pelucia::createLayout()
{
    namespace at = pelucia_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (PeluciaAssets::enclosure_png, PeluciaAssets::enclosure_pngSize),
             .knobs = { { "volume", at::volume }, { "tone", at::tone }, { "sustain", at::sustain } },
             .knobStyle = PedalLayout::KnobStyle::nib,
             .pictures = juce::ImageCache::getFromMemory (PeluciaAssets::switches_png, PeluciaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } } };
}
}
