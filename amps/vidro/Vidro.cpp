#include "Vidro.h"
#include "VidroAssets.h"
#include "VidroLayout.h"

namespace barulheira
{
Vidro::Vidro (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "middle", "bass", "reverb", "speed", "intensity" }), bright (raw ("bright"))
{
}

AmpType Vidro::type()
{
    return { "vidro", "Vidro", juce::Colour (0xffa9b4c0), "c12n_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",    "Volume",    40.0f);
                 p.percent ("treble",    "Treble",    60.0f);
                 p.percent ("middle",    "Middle",    50.0f);
                 p.percent ("bass",      "Bass",      45.0f);
                 p.percent ("reverb",    "Reverb",    25.0f);
                 p.percent ("speed",     "Speed",     45.0f);
                 p.percent ("intensity", "Intensity", 0.0f);
                 p.onOff   ("bright",    "Bright", false);
             },
             []() -> PedalLayout
             {
                 namespace at = vidro_layout;

                 return { juce::ImageCache::getFromMemory (VidroAssets::enclosure_png, VidroAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "bright", at::brightToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Vidro> (state, slotAndID); } };
}

dsp::VidroCircuit::Controls Vidro::getControls() const
{
    return { { knob (0), knob (1), knob (2), knob (3), knob (4), bright > 0.5f }, knob (5), knob (6), getSpeaker() };
}

int Vidro::getSwitches() const
{
    return 2 * getSpeakerChanges() + (bright > 0.5f ? 1 : 0);
}
}
