#include "Trovoada.h"
#include "TrovoadaAssets.h"
#include "TrovoadaLayout.h"

namespace barulheira
{
Trovoada::Trovoada (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain", "master", "bass", "middle", "treble", "presence" }), low (raw ("low"))
{
}

AmpType Trovoada::type()
{
    return { "trovoada", "Trovoada", juce::Colour (0xffc79a45), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain",     "Pre-Amp",  55.0f);
                 p.percent ("master",   "Master",   40.0f);
                 p.percent ("bass",     "Bass",     50.0f);
                 p.percent ("middle",   "Middle",   60.0f);
                 p.percent ("treble",   "Treble",   60.0f);
                 p.percent ("presence", "Presence", 40.0f);
                 p.onOff   ("low",      "Low Input", false);
             },
             []() -> PedalLayout
             {
                 namespace at = trovoada_layout;

                 return { juce::ImageCache::getFromMemory (TrovoadaAssets::enclosure_png, TrovoadaAssets::enclosure_pngSize),
                          { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "master", at::master }, { "gain", at::gain } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "low", at::lowToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Trovoada> (state, slotAndID); } };
}

dsp::TrovoadaCircuit::Controls Trovoada::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), low > 0.5f, getSpeaker() };
}

int Trovoada::getSwitches() const
{
    return 2 * getSpeakerChanges() + (low > 0.5f ? 1 : 0);
}
}
