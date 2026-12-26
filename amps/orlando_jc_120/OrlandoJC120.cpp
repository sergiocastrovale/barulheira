#include "OrlandoJC120.h"
#include "OrlandoJC120Assets.h"
#include "OrlandoJC120Layout.h"

namespace barulheira
{
OrlandoJC120::OrlandoJC120 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal_volume", "normal_treble", "normal_middle", "normal_bass", "volume", "treble", "middle", "bass", "distortion", "reverb", "speed", "depth" }),
      effectChannel (raw ("effect_channel")), normalBright (raw ("normal_bright")), bright (raw ("bright")), low (raw ("low")), effect (raw ("effect"))
{
}

AmpType OrlandoJC120::type()
{
    return { "orlando_jc_120", "Orlando JC-120", juce::Colour (0xff6f7296), "jc120_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("normal_volume", "Normal Volume", 40.0f);
                 p.percent ("normal_treble", "Normal Treble", 50.0f);
                 p.percent ("normal_middle", "Normal Middle", 50.0f);
                 p.percent ("normal_bass",   "Normal Bass",   50.0f);
                 p.percent ("volume",        "Volume",        40.0f);
                 p.percent ("treble",        "Treble",        50.0f);
                 p.percent ("middle",        "Middle",        50.0f);
                 p.percent ("bass",          "Bass",          50.0f);
                 p.percent ("distortion",    "Distortion",    0.0f);
                 p.percent ("reverb",        "Reverb",        20.0f);
                 p.percent ("speed",         "Speed",         40.0f);
                 p.percent ("depth",         "Depth",         50.0f);
                 p.onOff ("effect_channel", "Effect Channel", true);
                 p.onOff ("normal_bright", "Normal Bright", false);
                 p.onOff ("bright", "Bright", false);
                 p.onOff ("low", "Low Input", false);
                 p.choice ("effect", "Effect", { "Vibrato", "Off", "Chorus" }, 2);
             },
             []() -> PedalLayout
             {
                 namespace at = orlando_jc_120_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (OrlandoJC120Assets::enclosure_png, OrlandoJC120Assets::enclosure_pngSize),
                          { { "normal_volume", at::normal_volume }, { "normal_treble", at::normal_treble }, { "normal_middle", at::normal_middle },
                            { "normal_bass", at::normal_bass }, { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle },
                            { "bass", at::bass }, { "distortion", at::distortion }, { "reverb", at::reverb }, { "speed", at::speed }, { "depth", at::depth } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::midget,
                          juce::ImageCache::getFromMemory (OrlandoJC120Assets::switches_png, OrlandoJC120Assets::switches_pngSize),
                          { { "effect_channel", at::normal_highArea, at::normal_highPicture, Kind::button, { { "effect_channel", 0 }, { "low", 0 } }, at::normal_highReach },
                            { "effect_channel", at::normal_lowArea, at::normal_lowPicture, Kind::button, { { "effect_channel", 0 }, { "low", 1 } }, at::normal_lowReach },
                            { "effect_channel", at::effect_highArea, at::effect_highPicture, Kind::button, { { "effect_channel", 1 }, { "low", 0 } }, at::effect_highReach },
                            { "effect_channel", at::effect_lowArea, at::effect_lowPicture, Kind::button, { { "effect_channel", 1 }, { "low", 1 } }, at::effect_lowReach },
                            { "normal_bright", at::normal_brightArea, at::normal_brightPicture },
                            { "bright", at::brightArea, at::brightPicture },
                            { "effect", at::effectArea, at::effectPicture, Kind::rotary },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<OrlandoJC120> (state, slotAndID); },
             "STEREO CLEAN WITH CHORUS, 2 X 60 W" };
}

dsp::OrlandoJC120Circuit::Controls OrlandoJC120::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9), knob (10), knob (11),
             effectChannel > 0.5f, normalBright > 0.5f, bright > 0.5f, low > 0.5f, juce::roundToInt (effect.load()), ! playsBothSides() || channels == 1 };
}

int OrlandoJC120::getSwitches() const
{
    return 16 * juce::roundToInt (effect.load()) + (effectChannel > 0.5f ? 8 : 0) + (normalBright > 0.5f ? 4 : 0) + (bright > 0.5f ? 2 : 0) + (low > 0.5f ? 1 : 0);
}
}
