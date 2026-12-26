#include "FendaVibrante.h"
#include "FendaVibranteAssets.h"
#include "FendaVibranteLayout.h"

namespace barulheira
{
FendaVibrante::FendaVibrante (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "reverb", "speed", "intensity" }), bright (raw ("bright"))
{
}

AmpType FendaVibrante::type()
{
    return { "fenda_vibrante", "Fenda Vibrante", juce::Colour (0xff4f97a6), "c15n_1x15",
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
                 namespace at = fenda_vibrante_layout;

                 return { juce::ImageCache::getFromMemory (FendaVibranteAssets::enclosure_png, FendaVibranteAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::skirt,
                          juce::ImageCache::getFromMemory (FendaVibranteAssets::switches_png, FendaVibranteAssets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "bright", at::brightArea, at::brightPicture } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaVibrante> (state, slotAndID); },
             "BLUES CLEAN WITH TREMOLO, 40 W" };
}

dsp::FendaVibranteCircuit::Controls FendaVibrante::getControls() const
{
    // There is no Middle knob. A resistor is in its place.
    return { { knob (0), knob (1), 0.0, knob (2), knob (3), bright > 0.5f }, knob (4), knob (5), getSpeaker() };
}

int FendaVibrante::getSwitches() const
{
    return 2 * getSpeakerChanges() + (bright > 0.5f ? 1 : 0);
}
}
