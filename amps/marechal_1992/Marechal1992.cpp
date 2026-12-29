#include "Marechal1992.h"
#include "Marechal1992Assets.h"
#include "Marechal1992Layout.h"

namespace barulheira
{
Marechal1992::Marechal1992 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "loudness1", "loudness2", "bass", "middle", "treble", "presence" }), input (raw ("input"))
{
}

AmpType Marechal1992::type()
{
    return { "marechal_1992", "Marechal 1992", juce::Colour (0xffb3232b), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("loudness1", "Loudness 1", 60.0f);
                 p.percent ("loudness2", "Loudness 2", 50.0f);
                 p.percent ("bass",      "Bass",       30.0f);
                 p.percent ("middle",    "Middle",     60.0f);
                 p.percent ("treble",    "Treble",     60.0f);
                 p.percent ("presence",  "Presence",   40.0f);
                 p.choice  ("input",     "Input", { "1 High", "1 Low", "2 High", "2 Low", "1 and 2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_1992_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Marechal1992Circuit;

                 PedalLayout layout { Artwork (Marechal1992Assets::getNamedResource, "enclosure.png"),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "loudness1", at::loudness1 }, { "loudness2", at::loudness2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::silver,
                                      Artwork (Marechal1992Assets::getNamedResource, "switches.png"),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal1992> (state, slotAndID); },
             "FULLER SISTER OF THE 1959, 100 W" };
}

dsp::Marechal1992Circuit::Controls Marechal1992::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int Marechal1992::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
