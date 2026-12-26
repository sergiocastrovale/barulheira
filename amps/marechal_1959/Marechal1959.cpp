#include "Marechal1959.h"
#include "Marechal1959Assets.h"
#include "Marechal1959Layout.h"

namespace barulheira
{
Marechal1959::Marechal1959 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "loudness1", "loudness2", "bass", "middle", "treble", "presence" }), input (raw ("input"))
{
}

AmpType Marechal1959::type()
{
    return { "marechal_1959", "Marechal 1959", juce::Colour (0xffc98a3c), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("loudness1", "Loudness 1", 60.0f);
                 p.percent ("loudness2", "Loudness 2", 40.0f);
                 p.percent ("bass",      "Bass",       40.0f);
                 p.percent ("middle",    "Middle",     60.0f);
                 p.percent ("treble",    "Treble",     60.0f);
                 p.percent ("presence",  "Presence",   40.0f);
                 p.choice  ("input",     "Input", { "1 High", "1 Low", "2 High", "2 Low", "1 and 2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_1959_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Marechal1959Circuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (Marechal1959Assets::enclosure_png, Marechal1959Assets::enclosure_pngSize),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "loudness1", at::loudness1 }, { "loudness2", at::loudness2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::gold,
                                      juce::ImageCache::getFromMemory (Marechal1959Assets::switches_png, Marechal1959Assets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal1959> (state, slotAndID); },
             "CLASSIC ROCK ROAR, 100 W" };
}

dsp::Marechal1959Circuit::Controls Marechal1959::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int Marechal1959::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
