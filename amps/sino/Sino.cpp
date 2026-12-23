#include "Sino.h"
#include "SinoAssets.h"
#include "SinoLayout.h"

namespace barulheira
{
Sino::Sino (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal", "volume", "treble", "bass", "cut" }), channel (raw ("channel"))
{
}

AmpType Sino::type()
{
    return { "sino", "Sino", juce::Colour (0xffb5533c), "blue_2x12",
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
                 namespace at = sino_layout;

                 return { juce::ImageCache::getFromMemory (SinoAssets::enclosure_png, SinoAssets::enclosure_pngSize),
                          { { "normal", at::normal }, { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass }, { "cut", at::cut } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "channel", at::channelToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Sino> (state, slotAndID); } };
}

dsp::SinoCircuit::Controls Sino::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), (dsp::SinoCircuit::Channel) juce::roundToInt (channel.load()), getSpeaker() };
}

int Sino::getSwitches() const
{
    return 4 * getSpeakerChanges() + juce::roundToInt (channel.load());
}
}
