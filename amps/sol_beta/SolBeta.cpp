#include "SolBeta.h"
#include "SolBetaAssets.h"
#include "SolBetaLayout.h"

namespace barulheira
{
SolBeta::SolBeta (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "a_drive", "a_bass", "a_middle", "a_treble", "a_reverb", "a_level", "b_drive", "b_bass", "b_middle", "b_treble", "b_reverb", "b_level", "master" }),
      input (raw ("input"))
{
}

AmpType SolBeta::type()
{
    return { "sol_beta", "Sol Beta", juce::Colour (0xffd8352b), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("a_drive",  "A Drive",  45.0f);
                 p.percent ("a_bass",   "A Bass",   50.0f);
                 p.percent ("a_middle", "A Middle", 50.0f);
                 p.percent ("a_treble", "A Treble", 50.0f);
                 p.percent ("a_reverb", "A Reverb", 0.0f);
                 p.percent ("a_level",  "A Level",  50.0f);
                 p.percent ("b_drive",  "B Drive",  20.0f);
                 p.percent ("b_bass",   "B Bass",   50.0f);
                 p.percent ("b_middle", "B Middle", 50.0f);
                 p.percent ("b_treble", "B Treble", 50.0f);
                 p.percent ("b_reverb", "B Reverb", 30.0f);
                 p.percent ("b_level",  "B Level",  85.0f);
                 p.percent ("master",   "Master",   55.0f);
                 p.choice ("input", "Input", { "A", "Both", "B" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = sol_beta_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::SolBetaCircuit;

                 return { Artwork (SolBetaAssets::getNamedResource, "enclosure.png"),
                          { { "a_drive", at::a_drive }, { "a_bass", at::a_bass }, { "a_middle", at::a_middle }, { "a_treble", at::a_treble }, { "a_reverb", at::a_reverb }, { "a_level", at::a_level },
                            { "b_drive", at::b_drive }, { "b_bass", at::b_bass }, { "b_middle", at::b_middle }, { "b_treble", at::b_treble }, { "b_reverb", at::b_reverb }, { "b_level", at::b_level },
                            { "master", at::master, PedalLayout::KnobStyle::dial, {}, 0, at::masterSize } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::ember,
                          Artwork (SolBetaAssets::getNamedResource, "switches.png"),
                          { { "input", at::input_aArea, at::input_aPicture, Kind::button, { { "input", Circuit::a } }, at::input_aReach },
                            { "input", at::input_bothArea, at::input_bothPicture, Kind::button, { { "input", Circuit::both } }, at::input_bothReach },
                            { "input", at::input_bArea, at::input_bPicture, Kind::button, { { "input", Circuit::b } }, at::input_bReach },
                            { "input", at::light_aArea, at::light_aPicture, Kind::light, { { "input", Circuit::a } } },
                            { "input", at::light_aArea, at::light_aPicture, Kind::light, { { "input", Circuit::both } } },
                            { "input", at::light_bArea, at::light_bPicture, Kind::light, { { "input", Circuit::b } } },
                            { "input", at::light_bArea, at::light_bPicture, Kind::light, { { "input", Circuit::both } } },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<SolBeta> (state, slotAndID); },
             "THICK FUZZ FROM LOGIC CHIPS, 100 W" };
}

dsp::SolBetaCircuit::Controls SolBeta::getControls() const
{
    return { { dsp::SolBetaCircuit::Channel { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5) }, { knob (6), knob (7), knob (8), knob (9), knob (10), knob (11) } },
             knob (12), juce::roundToInt (input.load()) };
}

int SolBeta::getSwitches() const
{
    return juce::roundToInt (input.load());
}
}
