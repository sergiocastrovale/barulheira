#include "FendaRei.h"
#include "FendaReiAssets.h"
#include "FendaReiLayout.h"

namespace barulheira
{
FendaRei::FendaRei (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "dwell", "mix", "tone", "volume", "treble", "bass", "middle", "speed", "intensity" }), fat (raw ("fat")), input (raw ("input"))
{
}

AmpType FendaRei::type()
{
    return { "fenda_rei", "Fenda Rei", juce::Colour (0xffd8c49a), "p10r_3x10",
             [] (ParameterList& p)
             {
                 p.percent ("dwell",     "Dwell",     40.0f);
                 p.percent ("mix",       "Mix",       30.0f);
                 p.percent ("tone",      "Tone",      50.0f);
                 p.percent ("volume",    "Volume",    35.0f);
                 p.percent ("treble",    "Treble",    60.0f);
                 p.percent ("bass",      "Bass",      30.0f);
                 p.percent ("middle",    "Middle",    50.0f);
                 p.percent ("speed",     "Speed",     60.0f);
                 p.percent ("intensity", "Intensity", 0.0f);
                 p.onOff   ("fat",       "Fat",       false);
                 p.choice  ("input",     "Input", { "1", "2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_rei_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaReiCircuit;

                 return { Artwork (FendaReiAssets::getNamedResource, "enclosure.png"),
                          { { "dwell", at::dwell }, { "mix", at::mix }, { "tone", at::tone }, { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass },
                            { "middle", at::middle }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::barrel,
                          Artwork (FendaReiAssets::getNamedResource, "switches.png"),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "fat", at::fatArea, at::fatPicture },
                            { "input", at::input1Area, at::input1Picture, Kind::button, { { "input", Circuit::Input::full } }, at::input1Reach },
                            { "input", at::input2Area, at::input2Picture, Kind::button, { { "input", Circuit::Input::half } }, at::input2Reach } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaRei> (state, slotAndID); },
             "REVERB IN FRONT, TREMOLO, 60 W" };
}

dsp::FendaReiCircuit::Controls FendaRei::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), fat > 0.5f, juce::roundToInt (input.load()), getSpeaker() };
}

int FendaRei::getSwitches() const
{
    return 8 * getSpeakerChanges() + (fat > 0.5f ? 4 : 0) + juce::roundToInt (input.load());
}
}
