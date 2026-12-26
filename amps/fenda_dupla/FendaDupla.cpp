#include "FendaDupla.h"
#include "FendaDuplaAssets.h"
#include "FendaDuplaLayout.h"

namespace barulheira
{
FendaDupla::FendaDupla (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "middle", "bass", "reverb", "speed", "intensity" }), bright (raw ("bright"))
{
}

AmpType FendaDupla::type()
{
    return { "fenda_dupla", "Fenda Dupla", juce::Colour (0xffa9b4c0), "oxford_2x12",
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
                 namespace at = fenda_dupla_layout;

                 return { juce::ImageCache::getFromMemory (FendaDuplaAssets::enclosure_png, FendaDuplaAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::skirt,
                          juce::ImageCache::getFromMemory (FendaDuplaAssets::switches_png, FendaDuplaAssets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "bright", at::brightArea, at::brightPicture } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaDupla> (state, slotAndID); },
             "LOUD SPARKLING CLEAN, 85 W" };
}

dsp::FendaDuplaCircuit::Controls FendaDupla::getControls() const
{
    return { { knob (0), knob (1), knob (2), knob (3), knob (4), bright > 0.5f }, knob (5), knob (6), getSpeaker() };
}

int FendaDupla::getSwitches() const
{
    return 2 * getSpeakerChanges() + (bright > 0.5f ? 1 : 0);
}
}
