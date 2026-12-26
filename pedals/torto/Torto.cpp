#include "Torto.h"
#include "TortoAssets.h"
#include "TortoLayout.h"

namespace barulheira
{
Torto::Torto (ParameterState& state) : CircuitStage (state, "torto", { "level", "attack" })
{
}

PedalType Torto::type()
{
    return { "torto", "Torto", juce::Colour (0xff85858a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",              false);
                 p.percent ("level",  "Level",           80.0f);
                 p.percent ("attack", "Attack",          80.0f);
                 p.choice  ("source", "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Torto> (state); },
             "HIGH-GAIN SIXTIES FUZZ" };
}

TortoCircuit::Controls Torto::getControls() const
{
    return { knob (0), knob (1), (TortoCircuit::Source) getSwitches() };
}

PedalLayout Torto::createLayout()
{
    namespace at = torto_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (TortoAssets::enclosure_png, TortoAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "attack", at::attack } },
             .knobStyle = PedalLayout::KnobStyle::beak,
             .pictures = juce::ImageCache::getFromMemory (TortoAssets::switches_png, TortoAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } },
             .choices = { { "source", "Plugged into it" } } };
}
}
