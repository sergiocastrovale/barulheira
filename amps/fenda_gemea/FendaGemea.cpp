#include "FendaGemea.h"
#include "FendaGemeaAssets.h"
#include "FendaGemeaLayout.h"

namespace barulheira
{
FendaGemea::FendaGemea (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "bright", "normal", "treble", "bass", "middle", "presence" }), input (raw ("input"))
{
}

AmpType FendaGemea::type()
{
    return { "fenda_gemea", juce::String::fromUTF8 ("Fenda Gêmea"), juce::Colour (0xffe0b060), "p12n_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("bright",   "Volume Bright", 50.0f);
                 p.percent ("normal",   "Volume Normal", 40.0f);
                 p.percent ("treble",   "Treble",        60.0f);
                 p.percent ("bass",     "Bass",          40.0f);
                 p.percent ("middle",   "Middle",        60.0f);
                 p.percent ("presence", "Presence",      40.0f);
                 p.choice  ("input",    "Input", { "Bright 1", "Bright 2", "Normal 1", "Normal 2", "Bright and Normal" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_gemea_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaGemeaCircuit;

                 PedalLayout layout { Artwork (FendaGemeaAssets::getNamedResource, "enclosure.png"),
                                      { { "presence", at::presence }, { "middle", at::middle }, { "bass", at::bass }, { "treble", at::treble }, { "bright", at::bright }, { "normal", at::normal } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::chicken,
                                      Artwork (FendaGemeaAssets::getNamedResource, "switches.png"),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaGemea> (state, slotAndID); },
             "THE LOUDEST TWEED, 80 W" };
}

dsp::FendaGemeaCircuit::Controls FendaGemea::getControls() const
{
    return { knob (0), knob (1), knob (3), knob (4), knob (2), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int FendaGemea::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
