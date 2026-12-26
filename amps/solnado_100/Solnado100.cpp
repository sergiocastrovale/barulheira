#include "Solnado100.h"
#include "Solnado100Assets.h"
#include "Solnado100Layout.h"

namespace barulheira
{
Solnado100::Solnado100 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal", "overdrive", "bass", "middle", "treble", "normal_master", "overdrive_master", "presence" }),
      lead (raw ("lead")), crunch (raw ("crunch")), bright (raw ("bright"))
{
}

AmpType Solnado100::type()
{
    return { "solnado_100", "Solnado 100", juce::Colour (0xffdfe5ec), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("normal",           "Normal Gain",      50.0f);
                 p.percent ("overdrive",        "Overdrive Gain",   60.0f);
                 p.percent ("bass",             "Bass",             50.0f);
                 p.percent ("middle",           "Middle",           60.0f);
                 p.percent ("treble",           "Treble",           55.0f);
                 p.percent ("normal_master",    "Normal Master",    45.0f);
                 p.percent ("overdrive_master", "Overdrive Master", 35.0f);
                 p.percent ("presence",         "Presence",         45.0f);
                 p.onOff ("lead", "Overdrive", true);
                 p.onOff ("crunch", "Crunch", true);
                 p.onOff ("bright", "Bright", false);
             },
             []() -> PedalLayout
             {
                 namespace at = solnado_100_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (Solnado100Assets::enclosure_png, Solnado100Assets::enclosure_pngSize),
                          { { "normal", at::normal }, { "overdrive", at::overdrive }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble },
                            { "normal_master", at::normal_master }, { "overdrive_master", at::overdrive_master }, { "presence", at::presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::silver,
                          juce::ImageCache::getFromMemory (Solnado100Assets::switches_png, Solnado100Assets::switches_pngSize),
                          { { "lead", at::leadArea, at::leadPicture }, { "bright", at::brightArea, at::brightPicture }, { "crunch", at::crunchArea, at::crunchPicture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Solnado100> (state, slotAndID); },
             "SATURATED LEAD, 100 W" };
}

dsp::Solnado100Circuit::Controls Solnado100::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), lead > 0.5f, crunch > 0.5f, bright > 0.5f, getSpeaker() };
}

int Solnado100::getSwitches() const
{
    return 8 * getSpeakerChanges() + (lead > 0.5f ? 4 : 0) + (crunch > 0.5f ? 2 : 0) + (bright > 0.5f ? 1 : 0);
}
}
