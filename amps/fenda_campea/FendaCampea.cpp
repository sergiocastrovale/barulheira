#include "FendaCampea.h"
#include "FendaCampeaAssets.h"
#include "FendaCampeaLayout.h"

namespace barulheira
{
FendaCampea::FendaCampea (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume" }), input (raw ("input"))
{
}

AmpType FendaCampea::type()
{
    return { "fenda_campea", "Fenda Campeã", juce::Colour (0xffd9a441), "p8r_1x8",
             [] (ParameterList& p)
             {
                 p.percent ("volume", "Volume", 60.0f);
                 p.choice  ("input",  "Input", { "1", "2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_campea_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaCampeaCircuit;

                 PedalLayout layout { Artwork (FendaCampeaAssets::getNamedResource, "enclosure.png"),
                                      { { "volume", at::volume } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::chicken,
                                      Artwork (FendaCampeaAssets::getNamedResource, "switches.png"),
                                      { { PedalLayout::powerControl, at::lampArea, at::lampPicture },
                                        { "input", at::loudArea, at::loudPicture, Kind::button, { { "input", Circuit::Input::loud } }, at::loudReach },
                                        { "input", at::quietArea, at::quietPicture, Kind::button, { { "input", Circuit::Input::quiet } }, at::quietReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaCampea> (state, slotAndID); },
             "ONE KNOB, ONE TUBE, 5 W" };
}

dsp::FendaCampeaCircuit::Controls FendaCampea::getControls() const
{
    return { knob (0), juce::roundToInt (input.load()), getSpeaker() };
}

int FendaCampea::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
