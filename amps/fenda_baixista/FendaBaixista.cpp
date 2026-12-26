#include "FendaBaixista.h"
#include "FendaBaixistaAssets.h"
#include "FendaBaixistaLayout.h"

namespace barulheira
{
FendaBaixista::FendaBaixista (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "bright", "normal", "treble", "bass", "middle", "presence" }), input (raw ("input"))
{
}

AmpType FendaBaixista::type()
{
    return { "fenda_baixista", "Fenda Baixista", juce::Colour (0xffd9a45c), "p10r_4x10",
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
                 namespace at = fenda_baixista_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaBaixistaCircuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (FendaBaixistaAssets::enclosure_png, FendaBaixistaAssets::enclosure_pngSize),
                                      { { "presence", at::presence }, { "middle", at::middle }, { "bass", at::bass }, { "treble", at::treble }, { "bright", at::bright }, { "normal", at::normal } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::chicken,
                                      juce::ImageCache::getFromMemory (FendaBaixistaAssets::switches_png, FendaBaixistaAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaBaixista> (state, slotAndID); },
             "FAT TWEED BITE, 40 W" };
}

dsp::FendaBaixistaCircuit::Controls FendaBaixista::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int FendaBaixista::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
