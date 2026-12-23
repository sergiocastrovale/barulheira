#include "Quintal.h"
#include "QuintalAssets.h"
#include "QuintalLayout.h"

namespace barulheira
{
Quintal::Quintal (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "reverb", "speed", "intensity" })
{
}

AmpType Quintal::type()
{
    return { "quintal", "Quintal", juce::Colour (0xffc39a5b), "c10r_1x10",
             [] (ParameterList& p)
             {
                 p.percent ("volume",    "Volume",    55.0f);
                 p.percent ("treble",    "Treble",    55.0f);
                 p.percent ("bass",      "Bass",      45.0f);
                 p.percent ("reverb",    "Reverb",    25.0f);
                 p.percent ("speed",     "Speed",     45.0f);
                 p.percent ("intensity", "Intensity", 0.0f);
             },
             []() -> PedalLayout
             {
                 namespace at = quintal_layout;

                 return { juce::ImageCache::getFromMemory (QuintalAssets::enclosure_png, QuintalAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Quintal> (state, slotAndID); } };
}

dsp::QuintalCircuit::Controls Quintal::getControls() const
{
    // There is no Middle knob, and no Bright switch.
    return { { knob (0), knob (1), 0.0, knob (2), knob (3), false }, knob (4), knob (5), getSpeaker() };
}
}
