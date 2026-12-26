#include "Voz30.h"
#include "Voz30Assets.h"
#include "Voz30Layout.h"

namespace barulheira
{
Voz30::Voz30 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal", "volume", "treble", "bass", "cut" }), channel (raw ("channel"))
{
}

AmpType Voz30::type()
{
    return { "voz_30", "Voz 30", juce::Colour (0xffb0246a), "blue_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("normal",  "Normal Volume",    40.0f);
                 p.percent ("volume",  "Top Boost Volume", 50.0f);
                 p.percent ("treble",  "Treble",           55.0f);
                 p.percent ("bass",    "Bass",             50.0f);
                 p.percent ("cut",     "Cut",              30.0f);
                 p.choice  ("channel", "Channel", { "Normal", "Both", "Top Boost" }, 2);
             },
             []() -> PedalLayout
             {
                 namespace at = voz_30_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (Voz30Assets::enclosure_png, Voz30Assets::enclosure_pngSize),
                          { { "normal", at::normal }, { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass }, { "cut", at::cut } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::pointer,
                          juce::ImageCache::getFromMemory (Voz30Assets::switches_png, Voz30Assets::switches_pngSize),
                          { { "channel", at::channelArea, at::channelPicture }, { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                            { PedalLayout::powerControl, at::standbyArea, at::standbyPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Voz30> (state, slotAndID); },
             "CHIME + BRIGHT CRUNCH, 30 W" };
}

dsp::Voz30Circuit::Controls Voz30::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), (dsp::Voz30Circuit::Channel) juce::roundToInt (channel.load()), getSpeaker() };
}

int Voz30::getSwitches() const
{
    return 4 * getSpeakerChanges() + juce::roundToInt (channel.load());
}
}
