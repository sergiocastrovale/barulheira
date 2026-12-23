#include "Olhar.h"
#include "OlharAssets.h"
#include "OlharLayout.h"

namespace barulheira
{
Olhar::Olhar (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain", "bass", "middle", "treble", "master", "presence", "clean_volume", "clean_bass", "clean_treble" }),
      channel (raw ("channel")), bright (raw ("bright")), voice (raw ("voice")), fat (raw ("fat")), c45 (raw ("c45")), saturation (raw ("saturation"))
{
}

AmpType Olhar::type()
{
    return { "olhar", "Olhar", juce::Colour (0xff9a6bd6), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain",         "Gain",         55.0f);
                 p.percent ("bass",         "Bass",         50.0f);
                 p.percent ("middle",       "Middle",       60.0f);
                 p.percent ("treble",       "Treble",       55.0f);
                 p.percent ("master",       "Master",       50.0f);
                 p.percent ("presence",     "Presence",     45.0f);
                 p.percent ("clean_volume", "Clean Volume", 60.0f);
                 p.percent ("clean_bass",   "Clean Bass",   50.0f);
                 p.percent ("clean_treble", "Clean Treble", 50.0f);
                 p.choice ("channel", "Channel", { "Clean", "BE", "HBE" }, 1);
                 p.choice ("bright", "Bright", { "220 pF", "Off", "100 pF" }, 1);
                 p.choice ("voice", "Voice", { "Dark", "Normal", "Full" }, 1);
                 p.onOff ("fat", "Fat", false);
                 p.onOff ("c45", "C45", false);
                 p.onOff ("saturation", "Saturation", false);
             },
             []() -> PedalLayout
             {
                 namespace at = olhar_layout;

                 return { juce::ImageCache::getFromMemory (OlharAssets::enclosure_png, OlharAssets::enclosure_pngSize),
                          { { "gain", at::gain }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "master", at::master },
                            { "presence", at::presence }, { "clean_volume", at::clean_volume }, { "clean_bass", at::clean_bass },
                            { "clean_treble", at::clean_treble } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "channel", at::channelToggle }, { "bright", at::brightToggle },
                            { "voice", at::voiceToggle }, { "fat", at::fatToggle }, { "c45", at::c45Toggle }, { "saturation", at::saturationToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Olhar> (state, slotAndID); } };
}

dsp::OlharCircuit::Controls Olhar::getControls() const
{
    const auto position = [] (const std::atomic<float>& choice) { return juce::roundToInt (choice.load()); };
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8),
             position (channel), position (bright), position (voice), fat > 0.5f, c45 > 0.5f, saturation > 0.5f, getSpeaker() };
}

int Olhar::getSwitches() const
{
    return 512 * getSpeakerChanges() + 128 * juce::roundToInt (channel.load()) + 32 * juce::roundToInt (bright.load()) + 8 * juce::roundToInt (voice.load())
             + (fat > 0.5f ? 4 : 0) + (c45 > 0.5f ? 2 : 0) + (saturation > 0.5f ? 1 : 0);
}
}
