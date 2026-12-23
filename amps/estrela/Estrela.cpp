#include "Estrela.h"
#include "EstrelaAssets.h"
#include "EstrelaLayout.h"

namespace barulheira
{
Estrela::Estrela (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "treble1", "middle1", "bass1", "presence1", "master1", "reverb1", "gain2", "treble2", "middle2", "bass2", "presence2", "master2", "reverb2",
                                        "drive" }),
      second (raw ("second")), driveOn (raw ("drive_on")), thick (raw ("thick")), half1 (raw ("half1")), half2 (raw ("half2"))
{
}

AmpType Estrela::type()
{
    return { "estrela", "Estrela", juce::Colour (0xff4a63b8), "lead80_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain1",     "Gain 1",     50.0f);
                 p.percent ("treble1",   "Treble 1",   55.0f);
                 p.percent ("middle1",   "Mid 1",      50.0f);
                 p.percent ("bass1",     "Bass 1",     40.0f);
                 p.percent ("presence1", "Presence 1", 50.0f);
                 p.percent ("master1",   "Master 1",   45.0f);
                 p.percent ("reverb1",   "Reverb 1",   20.0f);
                 p.percent ("gain2",     "Gain 2",     55.0f);
                 p.percent ("treble2",   "Treble 2",   60.0f);
                 p.percent ("middle2",   "Mid 2",      55.0f);
                 p.percent ("bass2",     "Bass 2",     35.0f);
                 p.percent ("presence2", "Presence 2", 55.0f);
                 p.percent ("master2",   "Master 2",   40.0f);
                 p.percent ("reverb2",   "Reverb 2",   15.0f);
                 p.percent ("drive",     "Drive 2",    55.0f);
                 p.onOff ("second", "Channel 2", false);
                 p.onOff ("drive_on", "Drive On 2", true);
                 p.choice ("thick", "Thick 2", { "Normal", "Thick", "Thicker" }, 0);
                 p.onOff ("half1", "Half Power 1", false);
                 p.onOff ("half2", "Half Power 2", false);
             },
             []() -> PedalLayout
             {
                 namespace at = estrela_layout;

                 return { juce::ImageCache::getFromMemory (EstrelaAssets::enclosure_png, EstrelaAssets::enclosure_pngSize),
                          { { "gain1", at::gain1 }, { "treble1", at::treble1 }, { "middle1", at::middle1 }, { "bass1", at::bass1 }, { "presence1", at::presence1 },
                            { "master1", at::master1 }, { "reverb1", at::reverb1 }, { "gain2", at::gain2 }, { "treble2", at::treble2 }, { "middle2", at::middle2 },
                            { "bass2", at::bass2 }, { "presence2", at::presence2 }, { "master2", at::master2 }, { "reverb2", at::reverb2 }, { "drive", at::drive } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "second", at::secondToggle }, { "drive_on", at::drive_onToggle }, { "thick", at::thickToggle },
                            { "half1", at::half1Toggle }, { "half2", at::half2Toggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Estrela> (state, slotAndID); } };
}

dsp::EstrelaCircuit::Controls Estrela::getControls() const
{
    const auto from = [this] (size_t first) { return dsp::EstrelaCircuit::Channel { knob (first), knob (first + 1), knob (first + 2), knob (first + 3), knob (first + 4), knob (first + 5), knob (first + 6) }; };
    return { { from (0), from (7) }, knob (14), second > 0.5f, driveOn > 0.5f, juce::roundToInt (thick.load()), { half1 > 0.5f, half2 > 0.5f }, getSpeaker() };
}

int Estrela::getSwitches() const
{
    return 64 * getSpeakerChanges() + 16 * juce::roundToInt (thick.load()) + (second > 0.5f ? 8 : 0) + (driveOn > 0.5f ? 4 : 0) + (half1 > 0.5f ? 2 : 0) + (half2 > 0.5f ? 1 : 0);
}
}
