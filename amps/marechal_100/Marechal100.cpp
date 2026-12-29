#include "Marechal100.h"
#include "Marechal100Assets.h"
#include "Marechal100Layout.h"

namespace barulheira
{
Marechal100::Marechal100 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "loudness1", "loudness2", "bass", "middle", "treble", "presence" }), input (raw ("input"))
{
}

AmpType Marechal100::type()
{
    return { "marechal_100", "Marechal 45/100", juce::Colour (0xffd8b45a), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("loudness1", "Loudness 1", 70.0f);
                 p.percent ("loudness2", "Loudness 2", 50.0f);
                 p.percent ("bass",      "Bass",       30.0f);
                 p.percent ("middle",    "Middle",     60.0f);
                 p.percent ("treble",    "Treble",     60.0f);
                 p.percent ("presence",  "Presence",   50.0f);
                 p.choice  ("input",     "Input", { "1 High", "1 Low", "2 High", "2 Low", "1 and 2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_100_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Marechal100Circuit;

                 PedalLayout layout { Artwork (Marechal100Assets::getNamedResource, "enclosure.png"),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "loudness1", at::loudness1 }, { "loudness2", at::loudness2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::silver,
                                      Artwork (Marechal100Assets::getNamedResource, "switches.png"),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal100> (state, slotAndID); },
             "FOUR KT66 AT 560 VOLTS, 100 W" };
}

dsp::Marechal100Circuit::Controls Marechal100::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int Marechal100::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
