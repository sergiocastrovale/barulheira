#include "Lava.h"
#include "LavaAssets.h"
#include "LavaLayout.h"

namespace barulheira
{
Lava::Lava (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal", "overdrive", "bass", "middle", "treble", "normal_master", "overdrive_master", "presence" }),
      lead (raw ("lead")), crunch (raw ("crunch")), bright (raw ("bright"))
{
}

AmpType Lava::type()
{
    return { "lava", "Lava", juce::Colour (0xffd4552a), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("normal",           "Normal Gain",      50.0f);
                 p.percent ("overdrive",        "Overdrive Gain",   60.0f);
                 p.percent ("bass",             "Bass",             50.0f);
                 p.percent ("middle",           "Middle",           60.0f);
                 p.percent ("treble",           "Treble",           55.0f);
                 p.percent ("normal_master",    "Normal Master",    45.0f);
                 p.percent ("overdrive_master", "Overdrive Master", 35.0f);
                 p.percent ("presence",         "Presence",         45.0f);
                 p.onOff ("lead", "Overdrive", true);
                 p.onOff ("crunch", "Crunch", true);
                 p.onOff ("bright", "Bright", false);
             },
             []() -> PedalLayout
             {
                 namespace at = lava_layout;

                 return { juce::ImageCache::getFromMemory (LavaAssets::enclosure_png, LavaAssets::enclosure_pngSize),
                          { { "normal", at::normal }, { "overdrive", at::overdrive }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble },
                            { "normal_master", at::normal_master }, { "overdrive_master", at::overdrive_master }, { "presence", at::presence } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "lead", at::leadToggle }, { "crunch", at::crunchToggle }, { "bright", at::brightToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Lava> (state, slotAndID); } };
}

dsp::LavaCircuit::Controls Lava::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), lead > 0.5f, crunch > 0.5f, bright > 0.5f, getSpeaker() };
}

int Lava::getSwitches() const
{
    return 8 * getSpeakerChanges() + (lead > 0.5f ? 4 : 0) + (crunch > 0.5f ? 2 : 0) + (bright > 0.5f ? 1 : 0);
}
}
