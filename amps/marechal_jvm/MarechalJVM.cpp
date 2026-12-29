#include "MarechalJVM.h"
#include "MarechalJVMAssets.h"
#include "MarechalJVMLayout.h"

namespace barulheira
{
MarechalJVM::MarechalJVM (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "volume1", "treble1", "middle1", "bass1",
                                        "gain2", "volume2", "treble2", "middle2", "bass2",
                                        "gain3", "volume3", "treble3", "middle3", "bass3",
                                        "gain4", "volume4", "treble4", "middle4", "bass4",
                                        "master1", "master2", "presence", "resonance" }),
      modes { &raw ("mode1"), &raw ("mode2"), &raw ("mode3"), &raw ("mode4") }, channel (raw ("channel")), second (raw ("second"))
{
}

AmpType MarechalJVM::type()
{
    return { "marechal_jvm", "Marechal JVM410", juce::Colour (0xffc9a45c), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain1", "Clean Gain", 50.0f);
                 p.percent ("volume1", "Clean Volume", 50.0f);
                 p.percent ("treble1", "Clean Treble", 50.0f);
                 p.percent ("middle1", "Clean Middle", 50.0f);
                 p.percent ("bass1", "Clean Bass", 50.0f);
                 p.percent ("gain2", "Crunch Gain", 55.0f);
                 p.percent ("volume2", "Crunch Volume", 50.0f);
                 p.percent ("treble2", "Crunch Treble", 50.0f);
                 p.percent ("middle2", "Crunch Middle", 50.0f);
                 p.percent ("bass2", "Crunch Bass", 50.0f);
                 p.percent ("gain3", "OD1 Gain", 50.0f);
                 p.percent ("volume3", "OD1 Volume", 50.0f);
                 p.percent ("treble3", "OD1 Treble", 50.0f);
                 p.percent ("middle3", "OD1 Middle", 50.0f);
                 p.percent ("bass3", "OD1 Bass", 50.0f);
                 p.percent ("gain4", "OD2 Gain", 45.0f);
                 p.percent ("volume4", "OD2 Volume", 50.0f);
                 p.percent ("treble4", "OD2 Treble", 50.0f);
                 p.percent ("middle4", "OD2 Middle", 55.0f);
                 p.percent ("bass4", "OD2 Bass", 50.0f);
                 p.percent ("master1", "Master 1", 45.0f);
                 p.percent ("master2", "Master 2", 60.0f);
                 p.percent ("presence", "Presence", 50.0f);
                 p.percent ("resonance", "Resonance", 50.0f);
                 p.choice ("channel", "Channel", { "Clean", "Crunch", "OD1", "OD2" }, 2);
                 p.choice ("mode1", "Clean Mode", { "Green", "Orange", "Red" }, 0);
                 p.choice ("mode2", "Crunch Mode", { "Green", "Orange", "Red" }, 1);
                 p.choice ("mode3", "OD1 Mode", { "Green", "Orange", "Red" }, 1);
                 p.choice ("mode4", "OD2 Mode", { "Green", "Orange", "Red" }, 1);
                 p.onOff ("second", "Master 2 On", false);
             },
             []() -> PedalLayout
             {
                 namespace at = marechal_jvm_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 // A button of a channel that is off switches that channel on. Pushed again, it goes on to the next mode.
                 return { Artwork (MarechalJVMAssets::getNamedResource, "enclosure.png"),
                          { { "gain1", at::gain1 }, { "volume1", at::volume1 }, { "treble1", at::treble1 }, { "middle1", at::middle1 }, { "bass1", at::bass1 },
                            { "gain2", at::gain2 }, { "volume2", at::volume2 }, { "treble2", at::treble2 }, { "middle2", at::middle2 }, { "bass2", at::bass2 },
                            { "gain3", at::gain3 }, { "volume3", at::volume3 }, { "treble3", at::treble3 }, { "middle3", at::middle3 }, { "bass3", at::bass3 },
                            { "gain4", at::gain4 }, { "volume4", at::volume4 }, { "treble4", at::treble4 }, { "middle4", at::middle4 }, { "bass4", at::bass4 },
                            { "master1", at::master1 }, { "master2", at::master2 }, { "presence", at::presence }, { "resonance", at::resonance } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::gold,
                          Artwork (MarechalJVMAssets::getNamedResource, "switches.png"),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "second", at::secondArea, at::secondPicture },
                            { "mode1", at::mode1Area, at::mode1Picture, Kind::next, { { "channel", 0 } } },
                            { "mode2", at::mode2Area, at::mode2Picture, Kind::next, { { "channel", 1 } } },
                            { "mode3", at::mode3Area, at::mode3Picture, Kind::next, { { "channel", 2 } } },
                            { "mode4", at::mode4Area, at::mode4Picture, Kind::next, { { "channel", 3 } } },
                            { "mode1", at::green1Area, at::green1Picture, Kind::light, { { "channel", 0 }, { "mode1", 0 } } },
                            { "mode1", at::orange1Area, at::orange1Picture, Kind::light, { { "channel", 0 }, { "mode1", 1 } } },
                            { "mode1", at::red1Area, at::red1Picture, Kind::light, { { "channel", 0 }, { "mode1", 2 } } },
                            { "mode2", at::green2Area, at::green2Picture, Kind::light, { { "channel", 1 }, { "mode2", 0 } } },
                            { "mode2", at::orange2Area, at::orange2Picture, Kind::light, { { "channel", 1 }, { "mode2", 1 } } },
                            { "mode2", at::red2Area, at::red2Picture, Kind::light, { { "channel", 1 }, { "mode2", 2 } } },
                            { "mode3", at::green3Area, at::green3Picture, Kind::light, { { "channel", 2 }, { "mode3", 0 } } },
                            { "mode3", at::orange3Area, at::orange3Picture, Kind::light, { { "channel", 2 }, { "mode3", 1 } } },
                            { "mode3", at::red3Area, at::red3Picture, Kind::light, { { "channel", 2 }, { "mode3", 2 } } },
                            { "mode4", at::green4Area, at::green4Picture, Kind::light, { { "channel", 3 }, { "mode4", 0 } } },
                            { "mode4", at::orange4Area, at::orange4Picture, Kind::light, { { "channel", 3 }, { "mode4", 1 } } },
                            { "mode4", at::red4Area, at::red4Picture, Kind::light, { { "channel", 3 }, { "mode4", 2 } } } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<MarechalJVM> (state, slotAndID); },
             "FOUR CHANNELS, TWELVE MODES, 100 W" };
}

dsp::MarechalJVMCircuit::Controls MarechalJVM::getControls() const
{
    const auto from = [this] (size_t first) { return dsp::MarechalJVMCircuit::Channel { knob (first), knob (first + 1), knob (first + 2), knob (first + 3), knob (first + 4) }; };
    const auto mode = [this] (size_t i) { return juce::roundToInt (modes[i]->load()); };
    return { { from (0), from (5), from (10), from (15) }, { mode (0), mode (1), mode (2), mode (3) }, juce::roundToInt (channel.load()),
             { knob (20), knob (21) }, second > 0.5f, knob (22), knob (23), getSpeaker() };
}

int MarechalJVM::getSwitches() const
{
    auto all = getSpeakerChanges();
    for (const auto* mode : modes)
        all = 3 * all + juce::roundToInt (mode->load());

    return 8 * all + 2 * juce::roundToInt (channel.load()) + int (second > 0.5f);
}
}
