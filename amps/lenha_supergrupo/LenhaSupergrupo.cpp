#include "LenhaSupergrupo.h"
#include "LenhaSupergrupoAssets.h"
#include "LenhaSupergrupoLayout.h"

namespace barulheira
{
LenhaSupergrupo::LenhaSupergrupo (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain_one", "gain_two", "bass", "middle", "treble", "presence" }), input (raw ("input"))
{
}

AmpType LenhaSupergrupo::type()
{
    return { "lenha_supergrupo", "Lenha Supergrupo", juce::Colour (0xffd9d6cc), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain_one", "Gain One", 60.0f);
                 p.percent ("gain_two", "Gain Two", 40.0f);
                 p.percent ("bass",     "Bass",     30.0f);
                 p.percent ("middle",   "Middle",   70.0f);
                 p.percent ("treble",   "Treble",   60.0f);
                 p.percent ("presence", "Presence", 50.0f);
                 p.choice  ("input",    "Input", { "Treble 1", "Treble 2", "Bass 1", "Bass 2", "Both" }, 2);
             },
             []() -> PedalLayout
             {
                 namespace at = lenha_supergrupo_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::LenhaSupergrupoCircuit;

                 return { juce::ImageCache::getFromMemory (LenhaSupergrupoAssets::enclosure_png, LenhaSupergrupoAssets::enclosure_pngSize),
                                      { { "presence", at::presence }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "gain_one", at::gain_one }, { "gain_two", at::gain_two } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::engraved,
                                      juce::ImageCache::getFromMemory (LenhaSupergrupoAssets::switches_png, LenhaSupergrupoAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::treble1Area, at::treble1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::treble1Reach },
                                        { "input", at::treble2Area, at::treble2Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::treble2Reach },
                                        { "input", at::bass1Area, at::bass1Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::bass1Reach },
                                        { "input", at::bass2Area, at::bass2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::bass2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<LenhaSupergrupo> (state, slotAndID); },
             "HEAVY AND DARK, 100 W" };
}

dsp::LenhaSupergrupoCircuit::Controls LenhaSupergrupo::getControls() const
{
    return { knob (1), knob (0), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int LenhaSupergrupo::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
