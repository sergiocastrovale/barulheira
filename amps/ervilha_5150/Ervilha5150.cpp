#include "Ervilha5150.h"
#include "Ervilha5150Assets.h"
#include "Ervilha5150Layout.h"

namespace barulheira
{
Ervilha5150::Ervilha5150 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "rhythm", "lead", "low", "middle", "high", "rhythm_post", "lead_post", "resonance", "presence" }),
      leadChannel (raw ("lead_channel")), crunch (raw ("crunch")), bright (raw ("bright"))
{
}

AmpType Ervilha5150::type()
{
    return { "ervilha_5150", "Ervilha 5150", juce::Colour (0xff767a80), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("rhythm",      "Rhythm Gain", 50.0f);
                 p.percent ("lead",        "Lead Gain",   50.0f);
                 p.percent ("low",         "Low",         55.0f);
                 p.percent ("middle",      "Mid",         50.0f);
                 p.percent ("high",        "High",        55.0f);
                 p.percent ("rhythm_post", "Rhythm Post", 40.0f);
                 p.percent ("lead_post",   "Lead Post",   30.0f);
                 p.percent ("resonance",   "Resonance",   50.0f);
                 p.percent ("presence",    "Presence",    50.0f);
                 p.onOff ("lead_channel", "Lead Channel", true);
                 p.onOff ("crunch", "Crunch", true);
                 p.onOff ("bright", "Bright", false);
             },
             []() -> PedalLayout
             {
                 namespace at = ervilha_5150_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (Ervilha5150Assets::enclosure_png, Ervilha5150Assets::enclosure_pngSize),
                          { { "rhythm", at::rhythm }, { "lead", at::lead }, { "low", at::low }, { "middle", at::middle }, { "high", at::high }, { "rhythm_post", at::rhythm_post },
                            { "lead_post", at::lead_post }, { "resonance", at::resonance }, { "presence", at::presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::pointer,
                          juce::ImageCache::getFromMemory (Ervilha5150Assets::switches_png, Ervilha5150Assets::switches_pngSize),
                          { { "lead_channel", at::lead_channelArea, at::lead_channelPicture },
                            { "lead_channel", at::rhythm_lightArea, at::rhythm_lightPicture, Kind::light, { { "lead_channel", 0 } } },
                            { "lead_channel", at::lead_lightArea, at::lead_lightPicture, Kind::light }, { "bright", at::brightArea, at::brightPicture },
                            { "crunch", at::crunchArea, at::crunchPicture }, { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Ervilha5150> (state, slotAndID); },
             "HIGH-GAIN METAL, 120 W" };
}

dsp::Ervilha5150Circuit::Controls Ervilha5150::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), leadChannel > 0.5f, crunch > 0.5f, bright > 0.5f, getSpeaker() };
}

int Ervilha5150::getSwitches() const
{
    return 8 * getSpeakerChanges() + (leadChannel > 0.5f ? 4 : 0) + (crunch > 0.5f ? 2 : 0) + (bright > 0.5f ? 1 : 0);
}
}
