#include "Crista.h"
#include "CristaAssets.h"
#include "CristaLayout.h"

namespace barulheira
{
Crista::Crista (ParameterState& state) : CircuitStage (state, "crista", { "level", "tone", "gain" })
{
}

PedalType Crista::type()
{
    return { "crista", "Crista", juce::Colour (0xff58752c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("level",    "Level",    12.0f);     // as loud as the clean signal, like the other pedals
                 p.percent ("tone",     "Tone",     50.0f);
                 p.percent ("gain",     "Gain",     45.0f);
                 p.choice  ("clipping", "Clipping", { "LED", "Open", "Silicon" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Crista> (state); },
             "THREE-WAY OVERDRIVE" };
}

CristaCircuit::Controls Crista::getControls() const
{
    return { knob (2), knob (1), knob (0), (CristaCircuit::Clipping) getSwitches() };
}

PedalLayout Crista::createLayout()
{
    namespace at = crista_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (CristaAssets::enclosure_png, CristaAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "tone", at::tone }, { "gain", at::gain } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = juce::ImageCache::getFromMemory (CristaAssets::switches_png, CristaAssets::switches_pngSize),
             .painted = { { "clipping", at::clippingArea, at::clippingPicture, Kind::rotary },
                          { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } },
             .knobSize = at::knobSize };
}
}
