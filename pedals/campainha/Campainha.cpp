#include "Campainha.h"
#include "CampainhaAssets.h"
#include "CampainhaLayout.h"

namespace barulheira
{
Campainha::Campainha (ParameterState& state) : CircuitStage (state, "campainha", { "volume", "pitch", "modulation" })
{
}

PedalType Campainha::type()
{
    return { "campainha", "Campainha", juce::Colour (0xffe8603c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",         "On",              false);
                 p.percent ("volume",     "Volume",          50.0f);
                 p.percent ("pitch",      "Pitch",           35.0f);
                 p.percent ("modulation", "Modulation",      70.0f);
                 p.onOff   ("range",      "High Pitch",      true);
                 p.choice  ("squelch",    "Squelch",         { "Tight", "Balanced", "Loose" }, 1);
                 p.choice  ("null",       "Carrier Null",    { "Exact", "A Little Off" }, 0);
                 p.choice  ("source",     "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Campainha> (state); },
             "RING MODULATOR" };
}

CampainhaCircuit::Controls Campainha::getControls() const
{
    constexpr double trimmers[] { 0.20, 0.30, 0.37 };
    return { knob (0), knob (1), knob (2), range > 0.5f, trimmers[juce::roundToInt (squelch.load())], leak > 0.5f ? 0.03 : 0.0,
             (CampainhaCircuit::Source) juce::roundToInt (source.load()) };
}

PedalLayout Campainha::createLayout()
{
    namespace at = campainha_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (CampainhaAssets::enclosure_png, CampainhaAssets::enclosure_pngSize),
             .faders = { { "volume", at::volume, at::faderTravel, true }, { "pitch", at::pitch, at::faderTravel, true }, { "modulation", at::modulation, at::faderTravel, true } },
             .pictures = juce::ImageCache::getFromMemory (CampainhaAssets::switches_png, CampainhaAssets::switches_pngSize),
             .painted = { { "range", at::rangeArea, at::rangePicture }, { "on", at::onArea, at::onPicture } },
             .choices = { { "squelch", "Squelch, the trimmer inside" }, { "null", "Carrier null, the trimmer inside" }, { "source", "Plugged into it" } },
             .faderStyle = PedalLayout::FaderStyle::block };
}
}
