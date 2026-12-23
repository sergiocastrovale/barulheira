#include "Baile.h"
#include "BaileAssets.h"
#include "BaileLayout.h"

namespace barulheira
{
Baile::Baile (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "gain", "lead_treble", "lead_middle", "lead_bass", "lead_volume", "master", "presence" }),
      lead (raw ("lead")), bright (raw ("bright")), leadBright (raw ("lead_bright")), shift (raw ("shift"))
{
}

AmpType Baile::type()
{
    return { "baile", "Baile", juce::Colour (0xffb8324a), "v30_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",      "Volume",      50.0f);
                 p.percent ("treble",      "Treble",      55.0f);
                 p.percent ("bass",        "Bass",        45.0f);
                 p.percent ("gain",        "Gain",        55.0f);
                 p.percent ("lead_treble", "Lead Treble", 55.0f);
                 p.percent ("lead_middle", "Lead Middle", 55.0f);
                 p.percent ("lead_bass",   "Lead Bass",   50.0f);
                 p.percent ("lead_volume", "Lead Volume", 50.0f);
                 p.percent ("master",      "Master",      50.0f);
                 p.percent ("presence",    "Presence",    45.0f);
                 p.onOff ("lead", "Lead Channel", true);
                 p.onOff ("bright", "Bright", false);
                 p.onOff ("lead_bright", "Lead Bright", false);
                 p.onOff ("shift", "Shift", false);
             },
             []() -> PedalLayout
             {
                 namespace at = baile_layout;

                 return { juce::ImageCache::getFromMemory (BaileAssets::enclosure_png, BaileAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass }, { "gain", at::gain },
                            { "lead_treble", at::lead_treble }, { "lead_middle", at::lead_middle }, { "lead_bass", at::lead_bass },
                            { "lead_volume", at::lead_volume }, { "master", at::master }, { "presence", at::presence } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "lead", at::leadToggle }, { "bright", at::brightToggle },
                            { "lead_bright", at::lead_brightToggle }, { "shift", at::shiftToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Baile> (state, slotAndID); } };
}

dsp::BaileCircuit::Controls Baile::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9),
             lead > 0.5f, bright > 0.5f, leadBright > 0.5f, shift > 0.5f, getSpeaker() };
}

int Baile::getSwitches() const
{
    return 16 * getSpeakerChanges() + (lead > 0.5f ? 8 : 0) + (bright > 0.5f ? 4 : 0) + (leadBright > 0.5f ? 2 : 0) + (shift > 0.5f ? 1 : 0);
}
}
