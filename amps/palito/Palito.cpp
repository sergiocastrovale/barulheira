#include "Palito.h"
#include "PalitoAssets.h"
#include "PalitoLayout.h"

namespace barulheira
{
Palito::Palito (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "bass", "treble", "volume2", "cut", "master" }), tone (raw ("tone")), first (raw ("first")), half (raw ("half"))
{
}

AmpType Palito::type()
{
    return { "palito", "Palito", juce::Colour (0xff8d99a8), "g12h_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",  "Volume",   45.0f);
                 p.percent ("bass",    "Bass",     50.0f);
                 p.percent ("treble",  "Treble",   55.0f);
                 p.percent ("volume2", "Volume 2", 45.0f);
                 p.percent ("cut",     "Cut",      30.0f);
                 p.percent ("master",  "Master",   70.0f);
                 p.choice  ("tone",    "Tone 2", { "1", "2", "3", "4", "5", "6" }, 2);
                 p.onOff   ("first",   "Channel 1", true);
                 p.onOff   ("half",    "Half Power", false);
             },
             []() -> PedalLayout
             {
                 namespace at = palito_layout;

                 return { juce::ImageCache::getFromMemory (PalitoAssets::enclosure_png, PalitoAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "bass", at::bass }, { "treble", at::treble }, { "volume2", at::volume2 },
                            { "tone", at::tone }, { "cut", at::cut }, { "master", at::master } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "first", at::firstToggle }, { "half", at::halfToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Palito> (state, slotAndID); } };
}

dsp::PalitoCircuit::Controls Palito::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), juce::roundToInt (tone.load()), knob (4), knob (5), first < 0.5f, half > 0.5f, getSpeaker() };
}

int Palito::getSwitches() const
{
    return 32 * getSpeakerChanges() + 4 * juce::roundToInt (tone.load()) + (first > 0.5f ? 2 : 0) + (half > 0.5f ? 1 : 0);
}
}
