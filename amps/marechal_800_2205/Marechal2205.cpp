#include "Marechal2205.h"
#include "Marechal2205Assets.h"
#include "Marechal2205Layout.h"

namespace barulheira
{
Marechal2205::Marechal2205 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "bass", "treble", "gain", "boost_volume", "boost_treble", "boost_middle", "boost_bass", "master", "reverb", "presence" }), boost (raw ("boost"))
{
}

AmpType Marechal2205::type()
{
    return { "marechal_800_2205", "Marechal 800-2205", juce::Colour (0xffb0282c), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",       "Volume",       50.0f);
                 p.percent ("bass",         "Bass",         50.0f);
                 p.percent ("treble",       "Treble",       50.0f);
                 p.percent ("gain",         "Boost Gain",   60.0f);
                 p.percent ("boost_volume", "Boost Volume", 65.0f);
                 p.percent ("boost_treble", "Boost Treble", 60.0f);
                 p.percent ("boost_middle", "Boost Middle", 60.0f);
                 p.percent ("boost_bass",   "Boost Bass",   50.0f);
                 p.percent ("master",       "Master",       70.0f);
                 p.percent ("reverb",       "Reverb",       10.0f);
                 p.percent ("presence",     "Presence",     40.0f);
                 p.onOff   ("boost",        "Boost", true);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_800_2205_layout;

                 return { juce::ImageCache::getFromMemory (Marechal2205Assets::enclosure_png, Marechal2205Assets::enclosure_pngSize),
                          { { "gain", at::gain }, { "boost_volume", at::boost_volume }, { "boost_bass", at::boost_bass }, { "boost_middle", at::boost_middle }, { "boost_treble", at::boost_treble }, { "reverb", at::reverb },
                            { "volume", at::volume }, { "bass", at::bass }, { "treble", at::treble }, { "master", at::master }, { "presence", at::presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::silver,
                          juce::ImageCache::getFromMemory (Marechal2205Assets::switches_png, Marechal2205Assets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "boost", at::boostArea, at::boostPicture },
                            { "boost", at::channelArea, at::channelPicture, PedalLayout::Painted::Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal2205> (state, slotAndID); },
             "TWO-CHANNEL ROCK, 50 W" };
}

dsp::Marechal2205Circuit::Controls Marechal2205::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9), knob (10), boost > 0.5f, getSpeaker() };
}

int Marechal2205::getSwitches() const
{
    return 2 * getSpeakerChanges() + (boost > 0.5f ? 1 : 0);
}
}
