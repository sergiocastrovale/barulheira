#include "Motim.h"
#include "MotimAssets.h"
#include "MotimLayout.h"

namespace barulheira
{
Motim::Motim (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "low1", "middle1", "high1", "volume1", "presence1", "gain2", "low2", "middle2", "high2", "volume2", "presence2", "gain3", "low3", "middle3",
                                        "high3", "volume3", "presence3" }),
      channel (raw ("channel"))
{
}

AmpType Motim::type()
{
    return { "motim", "Motim", juce::Colour (0xffded3b4), "evh_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain1",     "Gain 1",     50.0f);
                 p.percent ("low1",      "Low 1",      50.0f);
                 p.percent ("middle1",   "Mid 1",      60.0f);
                 p.percent ("high1",     "High 1",     55.0f);
                 p.percent ("volume1",   "Volume 1",   50.0f);
                 p.percent ("presence1", "Presence 1", 50.0f);
                 p.percent ("gain2",     "Gain 2",     50.0f);
                 p.percent ("low2",      "Low 2",      50.0f);
                 p.percent ("middle2",   "Mid 2",      60.0f);
                 p.percent ("high2",     "High 2",     55.0f);
                 p.percent ("volume2",   "Volume 2",   35.0f);
                 p.percent ("presence2", "Presence 2", 50.0f);
                 p.percent ("gain3",     "Gain 3",     50.0f);
                 p.percent ("low3",      "Low 3",      50.0f);
                 p.percent ("middle3",   "Mid 3",      55.0f);
                 p.percent ("high3",     "High 3",     55.0f);
                 p.percent ("volume3",   "Volume 3",   30.0f);
                 p.percent ("presence3", "Presence 3", 50.0f);
                 p.choice ("channel", "Channel", { "1", "2", "3" }, 1);
             },
             []() -> PedalLayout
             {
                 namespace at = motim_layout;

                 return { juce::ImageCache::getFromMemory (MotimAssets::enclosure_png, MotimAssets::enclosure_pngSize),
                          { { "gain1", at::gain1 }, { "low1", at::low1 }, { "middle1", at::middle1 }, { "high1", at::high1 }, { "volume1", at::volume1 },
                            { "presence1", at::presence1 }, { "gain2", at::gain2 }, { "low2", at::low2 }, { "middle2", at::middle2 }, { "high2", at::high2 },
                            { "volume2", at::volume2 }, { "presence2", at::presence2 }, { "gain3", at::gain3 }, { "low3", at::low3 }, { "middle3", at::middle3 },
                            { "high3", at::high3 }, { "volume3", at::volume3 }, { "presence3", at::presence3 } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "channel", at::channelToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Motim> (state, slotAndID); } };
}

dsp::MotimCircuit::Controls Motim::getControls() const
{
    const auto from = [this] (size_t first) { return dsp::MotimCircuit::Channel { knob (first), knob (first + 1), knob (first + 2), knob (first + 3), knob (first + 4), knob (first + 5) }; };
    return { { from (0), from (6), from (12) }, juce::roundToInt (channel.load()), getSpeaker() };
}

int Motim::getSwitches() const
{
    return 4 * getSpeakerChanges() + juce::roundToInt (channel.load());
}
}
