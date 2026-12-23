#include "Maresia.h"
#include "MaresiaAssets.h"
#include "MaresiaLayout.h"

namespace barulheira
{
Maresia::Maresia (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "reverb", "speed", "intensity" }), bright (raw ("bright"))
{
}

AmpType Maresia::type()
{
    return { "maresia", "Maresia", juce::Colour (0xff4f97a6), "c15n_1x15",
             [] (ParameterList& p)
             {
                 p.percent ("volume",    "Volume",    50.0f);
                 p.percent ("treble",    "Treble",    55.0f);
                 p.percent ("bass",      "Bass",      45.0f);
                 p.percent ("reverb",    "Reverb",    25.0f);
                 p.percent ("speed",     "Speed",     40.0f);
                 p.percent ("intensity", "Intensity", 0.0f);
                 p.onOff   ("bright",    "Bright", false);
             },
             []() -> PedalLayout
             {
                 namespace at = maresia_layout;

                 return { juce::ImageCache::getFromMemory (MaresiaAssets::enclosure_png, MaresiaAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "bright", at::brightToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Maresia> (state, slotAndID); } };
}

dsp::MaresiaCircuit::Controls Maresia::getControls() const
{
    // There is no Middle knob. A resistor is in its place.
    return { { knob (0), knob (1), 0.0, knob (2), knob (3), bright > 0.5f }, knob (4), knob (5), getSpeaker() };
}

int Maresia::getSwitches() const
{
    return 2 * getSpeakerChanges() + (bright > 0.5f ? 1 : 0);
}
}
