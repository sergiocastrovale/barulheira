#include "FendaPrincipe.h"
#include "FendaPrincipeAssets.h"
#include "FendaPrincipeLayout.h"

namespace barulheira
{
FendaPrincipe::FendaPrincipe (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "reverb", "speed", "intensity" })
{
}

AmpType FendaPrincipe::type()
{
    return { "fenda_principe", juce::String::fromUTF8 ("Fenda Pr\xc3\xadncipe"), juce::Colour (0xffc39a5b), "c10r_1x10",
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
                 namespace at = fenda_principe_layout;

                 return { juce::ImageCache::getFromMemory (FendaPrincipeAssets::enclosure_png, FendaPrincipeAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::skirt,
                          juce::ImageCache::getFromMemory (FendaPrincipeAssets::switches_png, FendaPrincipeAssets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaPrincipe> (state, slotAndID); },
             "SMALL CLEAN AMP, 12 W" };
}

dsp::FendaPrincipeCircuit::Controls FendaPrincipe::getControls() const
{
    // There is no Middle knob, and no Bright switch.
    return { { knob (0), knob (1), 0.0, knob (2), knob (3), false }, knob (4), knob (5), getSpeaker() };
}
}
