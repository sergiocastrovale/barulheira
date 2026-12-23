#include "Gelo.h"
#include "GeloAssets.h"
#include "GeloLayout.h"

namespace barulheira
{
Gelo::Gelo (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal_volume", "normal_treble", "normal_middle", "normal_bass", "volume", "treble", "middle", "bass", "distortion", "reverb", "speed", "depth" }),
      effectChannel (raw ("effect_channel")), normalBright (raw ("normal_bright")), bright (raw ("bright")), low (raw ("low")), effect (raw ("effect"))
{
}

AmpType Gelo::type()
{
    return { "gelo", "Gelo", juce::Colour (0xff9fd3e8), "c12n_2x12",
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
                 namespace at = gelo_layout;

                 return { juce::ImageCache::getFromMemory (GeloAssets::enclosure_png, GeloAssets::enclosure_pngSize),
                          { { "normal_volume", at::normal_volume }, { "normal_treble", at::normal_treble }, { "normal_middle", at::normal_middle },
                            { "normal_bass", at::normal_bass }, { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle },
                            { "bass", at::bass }, { "distortion", at::distortion }, { "reverb", at::reverb }, { "speed", at::speed }, { "depth", at::depth } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "effect_channel", at::effect_channelToggle },
                            { "normal_bright", at::normal_brightToggle }, { "bright", at::brightToggle }, { "low", at::lowToggle },
                            { "effect", at::effectToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Gelo> (state, slotAndID); } };
}

dsp::GeloCircuit::Controls Gelo::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9), knob (10), knob (11),
             effectChannel > 0.5f, normalBright > 0.5f, bright > 0.5f, low > 0.5f, juce::roundToInt (effect.load()), ! playsBothSides() || channels == 1 };
}

int Gelo::getSwitches() const
{
    return 16 * juce::roundToInt (effect.load()) + (effectChannel > 0.5f ? 8 : 0) + (normalBright > 0.5f ? 4 : 0) + (bright > 0.5f ? 2 : 0) + (low > 0.5f ? 1 : 0);
}
}
