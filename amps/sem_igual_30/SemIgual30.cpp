#include "SemIgual30.h"
#include "SemIgual30Assets.h"
#include "SemIgual30Layout.h"

namespace barulheira
{
SemIgual30::SemIgual30 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "bass", "treble", "volume2", "cut", "master" }), tone (raw ("tone")), first (raw ("first")), half (raw ("half"))
{
}

AmpType SemIgual30::type()
{
    return { "sem_igual_30", "Sem Igual 30", juce::Colour (0xff8f9088), "g12h_2x12",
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
                 namespace at = sem_igual_30_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (SemIgual30Assets::enclosure_png, SemIgual30Assets::enclosure_pngSize),
                          { { "volume", at::volume }, { "bass", at::bass }, { "treble", at::treble }, { "volume2", at::volume2 },
                            { "tone", at::tone }, { "cut", at::cut }, { "master", at::master } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::cream,
                          juce::ImageCache::getFromMemory (SemIgual30Assets::switches_png, SemIgual30Assets::switches_pngSize),
                          { { "first", at::firstArea, at::firstPicture, Kind::button, { { "first", 1 } }, at::firstReach },
                            { "first", at::secondArea, at::secondPicture, Kind::button, { { "first", 0 } }, at::secondReach },
                            { "half", at::halfArea, at::halfPicture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<SemIgual30> (state, slotAndID); },
             "BOUTIQUE CHIME, 30 W" };
}

dsp::SemIgual30Circuit::Controls SemIgual30::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), juce::roundToInt (tone.load()), knob (4), knob (5), first < 0.5f, half > 0.5f, getSpeaker() };
}

int SemIgual30::getSwitches() const
{
    return 32 * getSpeakerChanges() + 4 * juce::roundToInt (tone.load()) + (first > 0.5f ? 2 : 0) + (half > 0.5f ? 1 : 0);
}
}
