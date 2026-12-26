#include "Marechal2203.h"
#include "Marechal2203Assets.h"
#include "Marechal2203Layout.h"

namespace barulheira
{
Marechal2203::Marechal2203 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain", "master", "bass", "middle", "treble", "presence" }), low (raw ("low"))
{
}

AmpType Marechal2203::type()
{
    return { "marechal_800_2203", "Marechal 800-2203", juce::Colour (0xffc79a45), "v30_4x12",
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
                 namespace at = marechal_800_2203_layout;

                 return { juce::ImageCache::getFromMemory (Marechal2203Assets::enclosure_png, Marechal2203Assets::enclosure_pngSize),
                          { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "master", at::master }, { "gain", at::gain } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::gold,
                          juce::ImageCache::getFromMemory (Marechal2203Assets::switches_png, Marechal2203Assets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "low", at::lowArea, at::lowPicture, PedalLayout::Painted::Kind::jacks } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal2203> (state, slotAndID); },
             "EIGHTIES ROCK CRUNCH, 100 W" };
}

dsp::Marechal2203Circuit::Controls Marechal2203::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), low > 0.5f, getSpeaker() };
}

int Marechal2203::getSwitches() const
{
    return 2 * getSpeakerChanges() + (low > 0.5f ? 1 : 0);
}
}
