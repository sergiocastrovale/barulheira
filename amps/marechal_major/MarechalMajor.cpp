#include "MarechalMajor.h"
#include "MarechalMajorAssets.h"
#include "MarechalMajorLayout.h"

namespace barulheira
{
MarechalMajor::MarechalMajor (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "presence", "bass", "middle", "treble", "volume1", "volume2" }), input (raw ("input"))
{
}

AmpType MarechalMajor::type()
{
    return { "marechal_major", "Marechal Major", juce::Colour (0xffa9793a), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("presence", "Presence",   50.0f);
                 p.percent ("bass",     "Bass",       40.0f);
                 p.percent ("middle",   "Middle",     60.0f);
                 p.percent ("treble",   "Treble",     60.0f);
                 p.percent ("volume1",  "Loudness 1", 60.0f);
                 p.percent ("volume2",  "Loudness 2", 50.0f);
                 p.choice  ("input",    "Input", { "1 High", "1 Low", "2 High", "2 Low", "1 and 2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_major_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::MarechalMajorCircuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (MarechalMajorAssets::enclosure_png, MarechalMajorAssets::enclosure_pngSize),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "volume1", at::volume1 }, { "volume2", at::volume2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::gold,
                                      juce::ImageCache::getFromMemory (MarechalMajorAssets::switches_png, MarechalMajorAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<MarechalMajor> (state, slotAndID); },
             "FOUR KT88, 200 W" };
}

dsp::MarechalMajorCircuit::Controls MarechalMajor::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int MarechalMajor::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
