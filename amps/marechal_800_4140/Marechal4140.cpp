#include "Marechal4140.h"
#include "Marechal4140Assets.h"
#include "Marechal4140Layout.h"

namespace barulheira
{
Marechal4140::Marechal4140 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "treble1", "middle1", "bass1", "reverb", "master", "volume2", "treble2", "middle2", "bass2" }),
      input (raw ("input")), bright (raw ("bright")), boost (raw ("boost"))
{
}

AmpType Marechal4140::type()
{
    return { "marechal_800_4140", "Marechal 800-4140", juce::Colour (0xffb08a4a), "lead80_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume1", "Volume 1", 50.0f);
                 p.percent ("treble1", "Treble 1", 50.0f);
                 p.percent ("middle1", "Middle 1", 50.0f);
                 p.percent ("bass1",   "Bass 1",   50.0f);
                 p.percent ("reverb",  "Reverb",   15.0f);
                 p.onOff   ("bright",  "Bright",   false);
                 p.onOff   ("boost",   "Boost",    false);
                 p.percent ("master",  "Master",   70.0f);
                 p.percent ("volume2", "Volume 2", 50.0f);
                 p.percent ("treble2", "Treble 2", 60.0f);
                 p.percent ("middle2", "Middle 2", 60.0f);
                 p.percent ("bass2",   "Bass 2",   40.0f);
                 p.choice  ("input",   "Input", { "High 1", "Low 1", "High 2", "Low 2" }, 2);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_800_4140_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Marechal4140Circuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (Marechal4140Assets::enclosure_png, Marechal4140Assets::enclosure_pngSize),
                                      { { "volume1", at::volume1 }, { "treble1", at::treble1 }, { "middle1", at::middle1 }, { "bass1", at::bass1 }, { "reverb", at::reverb }, { "master", at::master },
                                        { "bass2", at::bass2 }, { "middle2", at::middle2 }, { "treble2", at::treble2 }, { "volume2", at::volume2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::silver,
                                      juce::ImageCache::getFromMemory (Marechal4140Assets::switches_png, Marechal4140Assets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { "bright", at::brightArea, at::brightPicture }, { "boost", at::boostArea, at::boostPicture },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Marechal4140> (state, slotAndID); },
             "TWO CHANNELS AND REVERB, 100 W" };
}

dsp::Marechal4140Circuit::Controls Marechal4140::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), bright > 0.5f, boost > 0.5f, knob (5), knob (6), knob (7), knob (8), knob (9), juce::roundToInt (input.load()), getSpeaker() };
}

int Marechal4140::getSwitches() const
{
    return 16 * getSpeakerChanges() + 4 * juce::roundToInt (input.load()) + (bright > 0.5f ? 2 : 0) + (boost > 0.5f ? 1 : 0);
}
}
