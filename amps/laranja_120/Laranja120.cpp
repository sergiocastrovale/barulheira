#include "Laranja120.h"
#include "Laranja120Assets.h"
#include "Laranja120Layout.h"

namespace barulheira
{
Laranja120::Laranja120 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "bass", "treble", "drive", "gain" }), fac (raw ("fac")), input (raw ("input"))
{
}

AmpType Laranja120::type()
{
    return { "laranja_120", "Laranja 120", juce::Colour (0xfff26a1b), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.choice  ("fac",    "F.A.C.", { "1", "2", "3", "4", "5", "6" }, 1);
                 p.percent ("bass",   "Bass",       50.0f);
                 p.percent ("treble", "Treble",     60.0f);
                 p.percent ("drive",  "H.F. Drive", 50.0f);
                 p.percent ("gain",   "Gain",       60.0f);
                 p.choice  ("input",  "Input", { "Low", "High" }, 1);
             },
             []() -> PedalLayout
             {
                 namespace at = laranja_120_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Style = PedalLayout::KnobStyle;
                 using Circuit = dsp::Laranja120Circuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (Laranja120Assets::enclosure_png, Laranja120Assets::enclosure_pngSize),
                                      { { .control = "fac",    .centre = at::fac,    .turn = at::facTurn },
                                        { .control = "bass",   .centre = at::bass,   .style = Style::stud, .turn = at::bassTurn },
                                        { .control = "treble", .centre = at::treble, .style = Style::stud, .turn = at::trebleTurn },
                                        { .control = "drive",  .centre = at::drive,  .turn = at::driveTurn },
                                        { .control = "gain",   .centre = at::gain,   .turn = at::gainTurn } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      Style::saucer,
                                      juce::ImageCache::getFromMemory (Laranja120Assets::switches_png, Laranja120Assets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::lowArea, at::lowPicture, Kind::button, { { "input", Circuit::Input::low } }, at::lowReach },
                                        { "input", at::highArea, at::highPicture, Kind::button, { { "input", Circuit::Input::high } }, at::highReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Laranja120> (state, slotAndID); },
             "THICK, FUZZY AND WARM, 120 W" };
}

dsp::Laranja120Circuit::Controls Laranja120::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), juce::roundToInt (fac.load()), juce::roundToInt (input.load()), getSpeaker() };
}

int Laranja120::getSwitches() const
{
    return 16 * getSpeakerChanges() + 2 * juce::roundToInt (fac.load()) + juce::roundToInt (input.load());
}
}
