#include "FendaTweed.h"
#include "FendaTweedAssets.h"
#include "FendaTweedLayout.h"

namespace barulheira
{
FendaTweed::FendaTweed (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "instrument", "microphone", "tone" }), input (raw ("input"))
{
}

AmpType FendaTweed::type()
{
    return { "fenda_tweed", "Fenda Tweed", juce::Colour (0xffe3b566), "p12r_1x12",
             [] (ParameterList& p)
             {
                 p.percent ("instrument", "Inst. Volume", 60.0f);
                 p.percent ("microphone", "Mic. Volume",  30.0f);
                 p.percent ("tone",       "Tone",         60.0f);
                 p.choice  ("input",      "Input", { "Inst. 1", "Inst. 2", "Mic. 1", "Mic. 2", "Inst. and Mic." }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_tweed_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaTweedCircuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (FendaTweedAssets::enclosure_png, FendaTweedAssets::enclosure_pngSize),
                                      { { "tone", at::tone }, { "instrument", at::instrument }, { "microphone", at::microphone } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::chicken,
                                      juce::ImageCache::getFromMemory (FendaTweedAssets::switches_png, FendaTweedAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaTweed> (state, slotAndID); },
             "SMALL TWEED GROWL, 15 W" };
}

dsp::FendaTweedCircuit::Controls FendaTweed::getControls() const
{
    return { knob (0), knob (1), knob (2), juce::roundToInt (input.load()), getSpeaker() };
}

int FendaTweed::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
