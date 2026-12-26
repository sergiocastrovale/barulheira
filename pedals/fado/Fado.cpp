#include "Fado.h"
#include "FadoAssets.h"
#include "FadoLayout.h"

namespace barulheira
{
Fado::Fado (ParameterState& state) : CircuitStage (state, "fado", { "level", "tone", "gain" })
{
}

PedalType Fado::type()
{
    return { "fado", "Fado", juce::Colour (0xff1c5fa8), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("level", "Level", 32.0f);
                 p.percent ("tone",  "Tone",  50.0f);
                 p.percent ("gain",  "Gain",  45.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Fado> (state); },
             "FET OVERDRIVE" };
}

FadoCircuit::Controls Fado::getControls() const
{
    return { knob (2), knob (1), knob (0) };
}

PedalLayout Fado::createLayout()
{
    namespace at = fado_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (FadoAssets::enclosure_png, FadoAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "tone", at::tone, PedalLayout::KnobStyle::brassRibbed }, { "gain", at::gain } },
             .knobStyle = PedalLayout::KnobStyle::brassFlange,
             .pictures = juce::ImageCache::getFromMemory (FadoAssets::switches_png, FadoAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot }, { "on", at::lightArea, at::lightPicture, Kind::light } } };
}
}
