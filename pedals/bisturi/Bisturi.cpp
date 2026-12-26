#include "Bisturi.h"
#include "BisturiAssets.h"
#include "BisturiLayout.h"

namespace barulheira
{
namespace
{
/** How many octaves lie between the two frequencies where a band does half of what it does in its middle, in volts squared. */
double octaves (float knob)
{
    return 2.0 * std::asinh (0.5 / BisturiCircuit::quality (knob)) / std::log (2.0);
}

/** Nothing is left of the middle of the band at 0. */
double decibels (float knob)
{
    const auto gain = BisturiCircuit::gain (knob);
    return gain > 0.0 ? 20.0 * std::log10 (gain) : -std::numeric_limits<double>::infinity();
}
}

Bisturi::Bisturi (ParameterState& state)
    : CircuitStage (state, "bisturi", { "level", "bass_frequency", "bass_width", "bass_boost", "mid_frequency", "mid_width", "mid_boost", "treble_frequency", "treble_width", "treble_boost" })
{
}

PedalType Bisturi::type()
{
    return { "bisturi", "Bisturi", juce::Colour (0xffb8343c), false,
             [] (ParameterList& p)
             {
                 p.onOff     ("on",    "On",          false);
                 p.percent   ("level", "Input level", 26.5f);                // as loud as the clean signal
                 p.percentAs ("bass_frequency",   "Bass frequency",   42.7f, "Hz",  [] (float knob) { return BisturiCircuit::hertz (0, knob); });
                 p.percentAs ("bass_width",       "Bass bandwidth",   10.0f, "oct", octaves);
                 p.percentAs ("bass_boost",       "Bass boost",       50.0f, "dB",  decibels);
                 p.percentAs ("mid_frequency",    "Mid frequency",    62.5f, "Hz",  [] (float knob) { return BisturiCircuit::hertz (1, knob); });
                 p.percentAs ("mid_width",        "Mid bandwidth",    10.0f, "oct", octaves);
                 p.percentAs ("mid_boost",        "Mid boost",        50.0f, "dB",  decibels);
                 p.percentAs ("treble_frequency", "Treble frequency", 67.3f, "Hz",  [] (float knob) { return BisturiCircuit::hertz (2, knob); });
                 p.percentAs ("treble_width",     "Treble bandwidth", 10.0f, "oct", octaves);
                 p.percentAs ("treble_boost",     "Treble boost",     50.0f, "dB",  decibels);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Bisturi> (state); },
             "PARAMETRIC EQUALIZER" };
}

BisturiCircuit::Controls Bisturi::getControls() const
{
    BisturiCircuit::Controls controls { knob (0), {} };

    for (size_t i = 0; i < BisturiCircuit::bands; ++i)
        controls.settings[i] = { knob (1 + 3 * i), knob (2 + 3 * i), knob (3 + 3 * i) };

    return controls;
}

void Bisturi::observe (BisturiCircuit& equalizer)
{
    loudest = juce::jmax ((float) equalizer.takeLevel(), 0.9f * loudest.load());
}

PedalLayout Bisturi::createLayout()
{
    namespace at = bisturi_layout;
    using Kind = PedalLayout::Painted::Kind;

    // The lamp starts to glow 3 dB before the end of the supply.
    return { .enclosure = juce::ImageCache::getFromMemory (BisturiAssets::enclosure_png, BisturiAssets::enclosure_pngSize),
             .knobs = { { "level", at::level },
                        { "bass_frequency", at::bass_frequency }, { "bass_width", at::bass_width }, { "bass_boost", at::bass_boost },
                        { "mid_frequency", at::mid_frequency }, { "mid_width", at::mid_width }, { "mid_boost", at::mid_boost },
                        { "treble_frequency", at::treble_frequency }, { "treble_width", at::treble_width }, { "treble_boost", at::treble_boost } },
             .knobStyle = PedalLayout::KnobStyle::cherry,
             .pictures = juce::ImageCache::getFromMemory (BisturiAssets::switches_png, BisturiAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { .control = "on", .area = at::overloadArea, .picture = at::overloadPicture, .kind = Kind::light, .brightness = [this] { return juce::jlimit (0.0f, 1.0f, 3.4f * (loudest - 0.7f)); } } } };
}
}
