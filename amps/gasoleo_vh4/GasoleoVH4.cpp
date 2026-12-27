#include "GasoleoVH4.h"
#include "GasoleoVH4Assets.h"
#include "GasoleoVH4Layout.h"

namespace barulheira
{
GasoleoVH4::GasoleoVH4 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "volume1", "treble1", "middle1", "bass1", "gain2", "volume2", "treble2", "middle2", "bass2",
                                        "gain3", "volume3", "treble3", "middle3", "bass3", "gain4", "volume4", "treble4", "middle4", "bass4",
                                        "master", "presence", "deep" }),
      bright1 (raw ("bright1")), bright2 (raw ("bright2")), channel (raw ("channel"))
{
}

AmpType GasoleoVH4::type()
{
    return { "gasoleo_vh4", juce::String::fromUTF8 ("Gas\xc3\xb3leo VH4"), juce::Colour (0xffc9ccd0), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain1",     "Gain 1",     50.0f);
                 p.percent ("volume1",   "Volume 1",   45.0f);
                 p.percent ("treble1",   "Treble 1",   50.0f);
                 p.percent ("middle1",   "Middle 1",   50.0f);
                 p.percent ("bass1",     "Bass 1",     45.0f);
                 p.percent ("gain2",     "Gain 2",     50.0f);
                 p.percent ("volume2",   "Volume 2",   35.0f);
                 p.percent ("treble2",   "Treble 2",   50.0f);
                 p.percent ("middle2",   "Middle 2",   50.0f);
                 p.percent ("bass2",     "Bass 2",     50.0f);
                 p.percent ("gain3",     "Gain 3",     45.0f);
                 p.percent ("volume3",   "Volume 3",   30.0f);
                 p.percent ("treble3",   "Treble 3",   50.0f);
                 p.percent ("middle3",   "Middle 3",   45.0f);
                 p.percent ("bass3",     "Bass 3",     50.0f);
                 p.percent ("gain4",     "Gain 4",     45.0f);
                 p.percent ("volume4",   "Volume 4",   30.0f);
                 p.percent ("treble4",   "Treble 4",   50.0f);
                 p.percent ("middle4",   "Middle 4",   60.0f);
                 p.percent ("bass4",     "Bass 4",     45.0f);
                 p.percent ("master",    "Master",     45.0f);
                 p.percent ("presence",  "Presence",   40.0f);
                 p.percent ("deep",      "Deep",       40.0f);
                 p.onOff ("bright1", "Bright 1", false);
                 p.onOff ("bright2", "Bright 2", false);
                 p.choice ("channel", "Channel", { "1", "2", "3", "4" }, 2);
             },
             []() -> PedalLayout
             {
                 namespace at = gasoleo_vh4_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (GasoleoVH4Assets::enclosure_png, GasoleoVH4Assets::enclosure_pngSize),
                          { { "gain1", at::gain1 }, { "volume1", at::volume1 }, { "treble1", at::treble1 }, { "middle1", at::middle1 }, { "bass1", at::bass1 },
                            { "gain2", at::gain2 }, { "volume2", at::volume2 }, { "treble2", at::treble2 }, { "middle2", at::middle2 }, { "bass2", at::bass2 },
                            { "gain3", at::gain3 }, { "volume3", at::volume3 }, { "treble3", at::treble3 }, { "middle3", at::middle3 }, { "bass3", at::bass3 },
                            { "gain4", at::gain4 }, { "volume4", at::volume4 }, { "treble4", at::treble4 }, { "middle4", at::middle4 }, { "bass4", at::bass4 },
                            { "master", at::master }, { "presence", at::presence }, { "deep", at::deep } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::pointer,
                          juce::ImageCache::getFromMemory (GasoleoVH4Assets::switches_png, GasoleoVH4Assets::switches_pngSize),
                          { { "channel", at::channel1Area, at::channel1Picture, Kind::button, { { "channel", 0 } } },
                            { "channel", at::channel2Area, at::channel2Picture, Kind::button, { { "channel", 1 } } },
                            { "channel", at::channel3Area, at::channel3Picture, Kind::button, { { "channel", 2 } } },
                            { "channel", at::channel4Area, at::channel4Picture, Kind::button, { { "channel", 3 } } },
                            { "bright1", at::bright1Area, at::bright1Picture },
                            { "bright2", at::bright2Area, at::bright2Picture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<GasoleoVH4> (state, slotAndID); },
             "FOUR CHANNELS, DENSE HIGH GAIN, 100 W" };
}

dsp::GasoleoVH4Circuit::Controls GasoleoVH4::getControls() const
{
    const auto from = [this] (size_t first) { return dsp::GasoleoVH4Circuit::Channel { knob (first), knob (first + 1), knob (first + 2), knob (first + 3), knob (first + 4) }; };
    return { { from (0), from (5), from (10), from (15) }, { bright1 > 0.5f, bright2 > 0.5f }, juce::roundToInt (channel.load()), knob (20), knob (21), knob (22), getSpeaker() };
}

int GasoleoVH4::getSwitches() const
{
    return 16 * getSpeakerChanges() + 4 * juce::roundToInt (channel.load()) + 2 * int (bright1 > 0.5f) + int (bright2 > 0.5f);
}
}
