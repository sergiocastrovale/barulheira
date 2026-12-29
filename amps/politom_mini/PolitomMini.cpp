#include "PolitomMini.h"
#include "PolitomMiniAssets.h"
#include "PolitomMiniLayout.h"

namespace barulheira
{
namespace
{
/** The knob Distortion ends in a switch: at zero the amp is clean. */
constexpr double clickedOff = 0.005;
}

PolitomMini::PolitomMini (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "bass", "middle", "treble", "drive", "distortion", "reverb" }), voice (raw ("voice")), input (raw ("input"))
{
}

AmpType PolitomMini::type()
{
    return { "politom_mini", "Politom Mini", juce::Colour (0xffc7a02a), "evm12l_1x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",     "Volume",     50.0f);
                 p.percent ("distortion", "Distortion", 0.0f);
                 p.percent ("drive",      "Gain",       50.0f);
                 p.percent ("bass",       "Bass",       50.0f);
                 p.percent ("middle",     "Mid",        50.0f);
                 p.percent ("treble",     "Treble",     50.0f);
                 p.percent ("reverb",     "Reverb",     0.0f);
                 p.choice  ("voice",      "Tone",       { "Dark", "Normal", "Brite" }, 1);
                 p.choice  ("input",      "Input",      { "Hi", "Lo" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = politom_mini_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Style = PedalLayout::KnobStyle;

                 // Two pairs of knobs share a place. The inner one comes last, so that it lies on top.
                 PedalLayout layout { .enclosure = Artwork (PolitomMiniAssets::getNamedResource, "enclosure.png"),
                                      .knobs = { { "bass", at::bass, Style::collar }, { "middle", at::middle, Style::crown, {}, 0, at::middleSize },
                                                 { "treble", at::treble, {}, {}, 0, at::knobSize }, { "drive", at::drive, {}, {}, 0, at::driveSize },
                                                 { "volume", at::volume, Style::collar }, { "distortion", at::distortion, Style::crown, {}, 0, at::distortionSize },
                                                 { "reverb", at::reverb, {}, {}, 0, at::knobSize } },
                                      .box = at::body,
                                      .knobStyle = Style::smooth,
                                      .pictures = Artwork (PolitomMiniAssets::getNamedResource, "switches.png"),
                                      .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                                   { "voice", at::voiceArea, at::voicePicture },
                                                   { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
                 layout.choices = { { "input", "Input" } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<PolitomMini> (state, slotAndID); },
             "TRANSISTOR JAZZ COMBO, 60 W" };
}

dsp::PolitomMiniCircuit::Controls PolitomMini::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), juce::roundToInt (voice.load()), knob (5) > clickedOff, input < 0.5f, getSpeaker() };
}

int PolitomMini::getSwitches() const
{
    return 12 * getSpeakerChanges() + 4 * juce::roundToInt (voice.load()) + 2 * juce::roundToInt (input.load()) + (knob (5) > clickedOff ? 1 : 0);
}
}
