#include "Marechal1987.h"
#include "Marechal1987Assets.h"
#include "Marechal1987Layout.h"

namespace barulheira
{
Marechal1987::Marechal1987 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "volume2", "bass", "middle", "treble", "presence" }), input (raw ("input"))
{
}

AmpType Marechal1987::type()
{
    return { "marechal_1987", "Marechal 1987", juce::Colour (0xffc98a3c), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume1", "Volume 1", 60.0f);
                 p.percent ("volume2", "Volume 2", 40.0f);
                 p.percent ("bass",      "Bass",       40.0f);
                 p.percent ("middle",    "Middle",     60.0f);
                 p.percent ("treble",    "Treble",     60.0f);
                 p.percent ("presence",  "Presence",   40.0f);
                 p.choice  ("input",     "Input", { "1 High", "1 Low", "2 High", "2 Low", "1 and 2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_1987_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Marechal1987Circuit;

                 PedalLayout layout { Artwork (Marechal1987Assets::getNamedResource, "enclosure.png"),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "volume1", at::volume1 }, { "volume2", at::volume2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::silver,
                                      Artwork (Marechal1987Assets::getNamedResource, "switches.png"),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal1987> (state, slotAndID); },
             "BRITISH LEAD WITH AMERICAN TUBES, 50 W" };
}

dsp::Marechal1987Circuit::Controls Marechal1987::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int Marechal1987::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
