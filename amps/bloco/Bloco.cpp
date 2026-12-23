#include "Bloco.h"
#include "BlocoAssets.h"
#include "BlocoLayout.h"

namespace barulheira
{
Bloco::Bloco (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "rhythm", "lead", "low", "middle", "high", "rhythm_post", "lead_post", "resonance", "presence" }),
      leadChannel (raw ("lead_channel")), crunch (raw ("crunch")), bright (raw ("bright"))
{
}

AmpType Bloco::type()
{
    return { "bloco", "Bloco", juce::Colour (0xff6f7378), "v30_4x12",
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
                 namespace at = bloco_layout;

                 return { juce::ImageCache::getFromMemory (BlocoAssets::enclosure_png, BlocoAssets::enclosure_pngSize),
                          { { "rhythm", at::rhythm }, { "lead", at::lead }, { "low", at::low }, { "middle", at::middle }, { "high", at::high }, { "rhythm_post", at::rhythm_post },
                            { "lead_post", at::lead_post }, { "resonance", at::resonance }, { "presence", at::presence } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "lead_channel", at::lead_channelToggle }, { "crunch", at::crunchToggle },
                            { "bright", at::brightToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Bloco> (state, slotAndID); } };
}

dsp::BlocoCircuit::Controls Bloco::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), leadChannel > 0.5f, crunch > 0.5f, bright > 0.5f, getSpeaker() };
}

int Bloco::getSwitches() const
{
    return 8 * getSpeakerChanges() + (leadChannel > 0.5f ? 4 : 0) + (crunch > 0.5f ? 2 : 0) + (bright > 0.5f ? 1 : 0);
}
}
