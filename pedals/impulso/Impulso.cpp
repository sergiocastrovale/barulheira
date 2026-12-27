#include "Impulso.h"
#include "ImpulsoAssets.h"
#include "ImpulsoLayout.h"

namespace barulheira
{
Impulso::Impulso (ParameterState& state) : CircuitStage (state, "impulso", { "gain" })
{
}

PedalType Impulso::type()
{
    return { "impulso", "Impulso", juce::Colour (0xff7c1f2b), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",        "On",         false);
                 p.percent ("gain",      "Gain",       25.0f);
                 p.choice  ("resonance", "Resonance",  { "1, Vintage", "0, As It Is", "2, High Output" }, 1);
                 p.choice  ("source",    "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Impulso> (state); },
             "CLEAN BOOST" };
}

ImpulsoCircuit::Controls Impulso::getControls() const
{
    const auto choices = getSwitches();
    return { knob (0), (ImpulsoCircuit::Resonance) (choices / 10), (ImpulsoCircuit::Source) (choices % 10) };
}

PedalLayout Impulso::createLayout()
{
    namespace at = impulso_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (ImpulsoAssets::enclosure_png, ImpulsoAssets::enclosure_pngSize),
             .knobs = { { "gain", at::gain } },
             .knobStyle = PedalLayout::KnobStyle::ivory,
             .pictures = juce::ImageCache::getFromMemory (ImpulsoAssets::switches_png, ImpulsoAssets::switches_pngSize),
             .painted = { { "resonance", at::resonanceArea, at::resonancePicture },
                          { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } },
             .choices = { { "source", "Plugged into it" } } };
}
}
