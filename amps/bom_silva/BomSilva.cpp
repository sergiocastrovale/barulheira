#include "BomSilva.h"
#include "BomSilvaAssets.h"
#include "BomSilvaLayout.h"

namespace barulheira
{
BomSilva::BomSilva (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "gain", "lead_treble", "lead_middle", "lead_bass", "lead_volume", "master", "presence" }),
      lead (raw ("lead")), bright (raw ("bright")), leadBright (raw ("lead_bright")), shift (raw ("shift"))
{
}

AmpType BomSilva::type()
{
    return { "bom_silva", "Bom Silva", juce::Colour (0xffd07a5c), "v30_2x12",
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
                 namespace at = bom_silva_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (BomSilvaAssets::enclosure_png, BomSilvaAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass }, { "gain", at::gain },
                            { "lead_treble", at::lead_treble }, { "lead_middle", at::lead_middle }, { "lead_bass", at::lead_bass },
                            { "lead_volume", at::lead_volume }, { "master", at::master }, { "presence", at::presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::round,
                          juce::ImageCache::getFromMemory (BomSilvaAssets::switches_png, BomSilvaAssets::switches_pngSize),
                          { { "bright", at::brightArea, at::brightPicture }, { "lead", at::leadArea, at::leadPicture },
                            { "lead_bright", at::lead_brightArea, at::lead_brightPicture }, { "shift", at::shiftArea, at::shiftPicture },
                            { "lead", at::first_lightArea, at::first_lightPicture, Kind::light, { { "lead", 0 } } },
                            { "lead", at::lead_lightArea, at::lead_lightPicture, Kind::light }, { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<BomSilva> (state, slotAndID); },
             "CLEAN + SINGING LEAD, 80 W" };
}

dsp::BomSilvaCircuit::Controls BomSilva::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9),
             lead > 0.5f, bright > 0.5f, leadBright > 0.5f, shift > 0.5f, getSpeaker() };
}

int BomSilva::getSwitches() const
{
    return 16 * getSpeakerChanges() + (lead > 0.5f ? 8 : 0) + (bright > 0.5f ? 4 : 0) + (leadBright > 0.5f ? 2 : 0) + (shift > 0.5f ? 1 : 0);
}
}
