#include "FritoBE100.h"
#include "FritoBE100Assets.h"
#include "FritoBE100Layout.h"

namespace barulheira
{
FritoBE100::FritoBE100 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain", "bass", "middle", "treble", "master", "presence", "clean_volume", "clean_bass", "clean_treble" }),
      channel (raw ("channel")), bright (raw ("bright")), voice (raw ("voice")), fat (raw ("fat")), c45 (raw ("c45")), saturation (raw ("saturation"))
{
}

AmpType FritoBE100::type()
{
    return { "frito_be_100", "Frito BE-100", juce::Colour (0xffd9a648), "v30_4x12",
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
                 namespace at = frito_be_100_layout;

                 return { juce::ImageCache::getFromMemory (FritoBE100Assets::enclosure_png, FritoBE100Assets::enclosure_pngSize),
                          { { "gain", at::gain }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "master", at::master },
                            { "presence", at::presence }, { "clean_volume", at::clean_volume }, { "clean_bass", at::clean_bass },
                            { "clean_treble", at::clean_treble } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::gold,
                          juce::ImageCache::getFromMemory (FritoBE100Assets::switches_png, FritoBE100Assets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { "channel", at::channelArea, at::channelPicture },
                            { "voice", at::voiceArea, at::voicePicture }, { "bright", at::brightArea, at::brightPicture }, { "fat", at::fatArea, at::fatPicture },
                            { "c45", at::c45Area, at::c45Picture }, { "saturation", at::saturationArea, at::saturationPicture } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FritoBE100> (state, slotAndID); },
             "MODDED BRITISH HIGH GAIN, 100 W" };
}

dsp::FritoBE100Circuit::Controls FritoBE100::getControls() const
{
    const auto position = [] (const std::atomic<float>& choice) { return juce::roundToInt (choice.load()); };
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8),
             position (channel), position (bright), position (voice), fat > 0.5f, c45 > 0.5f, saturation > 0.5f, getSpeaker() };
}

int FritoBE100::getSwitches() const
{
    return 512 * getSpeakerChanges() + 128 * juce::roundToInt (channel.load()) + 32 * juce::roundToInt (bright.load()) + 8 * juce::roundToInt (voice.load())
             + (fat > 0.5f ? 4 : 0) + (c45 > 0.5f ? 2 : 0) + (saturation > 0.5f ? 1 : 0);
}
}
