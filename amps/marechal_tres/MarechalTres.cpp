#include "MarechalTres.h"
#include "MarechalTresAssets.h"
#include "MarechalTresLayout.h"

namespace barulheira
{
MarechalTres::MarechalTres (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain", "loudness1", "loudness2", "bass", "middle", "treble", "presence", "master" }), boost (raw ("boost")), jump (raw ("jump"))
{
}

AmpType MarechalTres::type()
{
    return { "marechal_tres", juce::String::fromUTF8 ("Marechal Três-em-Um"), juce::Colour (0xffb8944a), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain",      "Gain",       45.0f);
                 p.percent ("loudness1", "Loudness 1", 55.0f);
                 p.percent ("loudness2", "Loudness 2", 40.0f);
                 p.percent ("bass",      "Bass",       40.0f);
                 p.percent ("middle",    "Middle",     60.0f);
                 p.percent ("treble",    "Treble",     60.0f);
                 p.percent ("presence",  "Presence",   40.0f);
                 p.percent ("master",    "Master",     45.0f);
                 p.onOff   ("boost",     "Extra Tube", true);
                 p.onOff   ("jump",      "Join Channels", false);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_tres_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 PedalLayout layout { juce::ImageCache::getFromMemory (MarechalTresAssets::enclosure_png, MarechalTresAssets::enclosure_pngSize),
                                      { { "master", at::master }, { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "loudness1", at::loudness1 }, { "loudness2", at::loudness2 }, { "gain", at::gain } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::gold,
                                      juce::ImageCache::getFromMemory (MarechalTresAssets::switches_png, MarechalTresAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "boost", at::boostArea, at::boostPicture }, { "jump", at::jumpArea, at::jumpPicture } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<MarechalTres> (state, slotAndID); },
             "ROAR WITH AN EXTRA TUBE, 100 W" };
}

dsp::MarechalTresCircuit::Controls MarechalTres::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), boost > 0.5f, jump > 0.5f, getSpeaker() };
}

int MarechalTres::getSwitches() const
{
    return 4 * getSpeakerChanges() + 2 * (int) (boost > 0.5f) + (int) (jump > 0.5f);
}
}
