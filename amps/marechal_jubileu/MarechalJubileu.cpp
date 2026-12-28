#include "MarechalJubileu.h"
#include "MarechalJubileuAssets.h"
#include "MarechalJubileuLayout.h"

namespace barulheira
{
MarechalJubileu::MarechalJubileu (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "presence", "bass", "middle", "treble", "master", "lead_master", "gain" }),
      lead (raw ("lead")), clip (raw ("clip")), low (raw ("low"))
{
}

AmpType MarechalJubileu::type()
{
    return { "marechal_jubileu", "Marechal Jubileu", juce::Colour (0xffb9b4a6), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("presence",    "Presence",    50.0f);
                 p.percent ("bass",        "Bass",        50.0f);
                 p.percent ("middle",      "Middle",      50.0f);
                 p.percent ("treble",      "Treble",      60.0f);
                 p.percent ("master",      "Master",      50.0f);
                 p.percent ("lead_master", "Lead Master", 50.0f);
                 p.percent ("gain",        "Gain",        60.0f);
                 p.onOff   ("lead",        "Lead",        true);
                 p.onOff   ("clip",        "Rhythm Clip", false);
                 p.onOff   ("low",         "Low Power",   false);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_jubileu_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 PedalLayout layout { juce::ImageCache::getFromMemory (MarechalJubileuAssets::enclosure_png, MarechalJubileuAssets::enclosure_pngSize),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "master", at::master }, { "lead_master", at::lead_master }, { "gain", at::gain } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::silver,
                                      juce::ImageCache::getFromMemory (MarechalJubileuAssets::switches_png, MarechalJubileuAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "low", at::lowArea, at::lowPicture }, { "lead", at::leadArea, at::leadPicture }, { "clip", at::clipArea, at::clipPicture } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<MarechalJubileu> (state, slotAndID); },
             "LEAD CUT BY DIODES, 100 OR 50 W" };
}

dsp::MarechalJubileuCircuit::Controls MarechalJubileu::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), lead > 0.5f, clip > 0.5f, low > 0.5f, getSpeaker() };
}

int MarechalJubileu::getSwitches() const
{
    return 8 * getSpeakerChanges() + (lead > 0.5f ? 4 : 0) + (clip > 0.5f ? 2 : 0) + (low > 0.5f ? 1 : 0);
}
}
