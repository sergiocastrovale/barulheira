#include "Rendeiro100.h"
#include "Rendeiro100Assets.h"
#include "Rendeiro100Layout.h"

namespace barulheira
{
Rendeiro100::Rendeiro100 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "master1", "gain2", "master2", "treble", "middle", "bass", "presence", "reverb" }), channel (raw ("channel")), boost (raw ("boost"))
{
}

AmpType Rendeiro100::type()
{
    return { "rendeiro_100", "Rendeiro 100", juce::Colour (0xffc9ced2), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.choice  ("channel",  "Channel",  { "Green", "Red", "Both" }, 1);
                 p.onOff   ("boost",    "Boost",    false);
                 p.percent ("gain1",    "Green Gain",   50.0f);
                 p.percent ("master1",  "Green Master", 50.0f);
                 p.percent ("gain2",    "Red Gain",     60.0f);
                 p.percent ("master2",  "Red Master",   30.0f);
                 p.percent ("treble",   "Treble",   60.0f);
                 p.percent ("middle",   "Middle",   40.0f);
                 p.percent ("bass",     "Bass",     60.0f);
                 p.percent ("presence", "Presence", 50.0f);
                 p.percent ("reverb",   "Reverb",   0.0f);
             },
             []() -> PedalLayout
             {
                 namespace at = rendeiro_100_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Rendeiro100Circuit;

                 PedalLayout layout { .enclosure = Artwork (Rendeiro100Assets::getNamedResource, "enclosure.png"),
                                      .knobs = { { "reverb", at::reverb }, { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble },
                                                 { "master2", at::master2 }, { "gain2", at::gain2 }, { "master1", at::master1 }, { "gain1", at::gain1 } },
                                      .box = at::body,
                                      .knobStyle = PedalLayout::KnobStyle::drum,
                                      .pictures = Artwork (Rendeiro100Assets::getNamedResource, "switches.png"),
                                      .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                                   { "channel", at::redArea, at::redPicture, Kind::button, { { "channel", Circuit::red } } },
                                                   { "channel", at::greenArea, at::greenPicture, Kind::button, { { "channel", Circuit::green } } },
                                                   { "boost", at::boostArea, at::boostPicture },
                                                   { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } },
                                      .knobSize = at::knobSize };
                 layout.choices = { { "channel", "Channel" } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Rendeiro100> (state, slotAndID); },
             "TRANSISTOR HEAD, 120 W" };
}

dsp::Rendeiro100Circuit::Controls Rendeiro100::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), juce::roundToInt (channel.load()), boost > 0.5f, getSpeaker() };
}

int Rendeiro100::getSwitches() const
{
    return 8 * getSpeakerChanges() + 2 * juce::roundToInt (channel.load()) + (boost > 0.5f ? 1 : 0);
}
}
