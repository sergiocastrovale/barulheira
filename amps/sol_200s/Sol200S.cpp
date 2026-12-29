#include "Sol200S.h"
#include "Sol200SAssets.h"
#include "Sol200SLayout.h"

namespace barulheira
{
Sol200S::Sol200S (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "bass", "treble" }), lowBoost (raw ("low_boost")), highBoost (raw ("high_boost"))
{
}

AmpType Sol200S::type()
{
    return { "sol_200s", "Sol 200S", juce::Colour (0xffcfcdc6), "b15_1x15",
             [] (ParameterList& p)
             {
                 p.percent ("volume",     "Volume", 45.0f);
                 p.percent ("treble",     "Treble", 50.0f);
                 p.percent ("bass",       "Bass",   50.0f);
                 p.onOff   ("low_boost",  "Low boost",  true);
                 p.onOff   ("high_boost", "High boost", false);
             },
             []() -> PedalLayout
             {
                 namespace at = sol_200s_layout;

                 return { .enclosure = Artwork (Sol200SAssets::getNamedResource, "enclosure.png"),
                          .knobs = { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass } },
                          .box = at::body,
                          .knobStyle = PedalLayout::KnobStyle::skirt,
                          .pictures = Artwork (Sol200SAssets::getNamedResource, "switches.png"),
                          .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                       { "low_boost", at::low_boostArea, at::low_boostPicture },
                                       { "high_boost", at::high_boostArea, at::high_boostPicture } },
                          .knobSize = at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Sol200S> (state, slotAndID); },
             "TWO KT88, HIFI POWER AMP" };
}

dsp::Sol200SCircuit::Controls Sol200S::getControls() const
{
    return { knob (0), knob (1), knob (2), lowBoost > 0.5f, highBoost > 0.5f, getSpeaker() };
}

int Sol200S::getSwitches() const
{
    return 4 * getSpeakerChanges() + (lowBoost > 0.5f ? 2 : 0) + (highBoost > 0.5f ? 1 : 0);
}
}
