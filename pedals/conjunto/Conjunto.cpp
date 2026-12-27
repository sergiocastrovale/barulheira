#include "Conjunto.h"
#include "ConjuntoAssets.h"
#include "ConjuntoLayout.h"

namespace barulheira
{
Conjunto::Conjunto (ParameterState& state) : CircuitStage (state, "conjunto", { "level", "intensity", "depth", "rate" })
{
}

PedalType Conjunto::type()
{
    return { "conjunto", "Conjunto", juce::Colour (0xff8f8f78), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",        "On",              false);
                 p.onOff   ("effect",    "Effect",          true);
                 p.onOff   ("vibrato",   "Vibrato",         false);
                 p.onOff   ("high",      "High Input",      false);
                 p.percent ("level",     "Level",           80.0f);
                 p.percent ("intensity", "Chorus Intensity", 40.0f);
                 p.percent ("depth",     "Vibrato Depth",   50.0f);
                 p.percent ("rate",      "Vibrato Rate",    50.0f);
                 p.choice  ("output",    "Output",          { "Mono", "Stereo" }, 0);
                 p.choice  ("source",    "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 3);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Conjunto> (state); },
             "CHORUS + VIBRATO" };
}

ConjuntoCircuit::Controls Conjunto::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), isOn (high), isOn (effect), isOn (vibrato), hasTwoCables(), (ConjuntoCircuit::Source) juce::roundToInt (source.load()) };
}

int Conjunto::getSwitches() const
{
    return (isOn (high) ? 1 : 0) + (isOn (effect) ? 2 : 0) + (isOn (vibrato) ? 4 : 0) + (hasTwoCables() ? 8 : 0) + 16 * juce::roundToInt (source.load());
}

void Conjunto::observe (ConjuntoCircuit& chorus)
{
    peak = juce::jmax ((float) chorus.takePeak(), 0.9f * peak.load());
    pulse = chorus.getSwing() < 0.0;
}

PedalLayout Conjunto::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = conjunto_layout;

    // The left light warns of a signal that the delay chip begins to clip. The right one pulses with the effect.
    return { .enclosure = juce::ImageCache::getFromMemory (ConjuntoAssets::enclosure_png, ConjuntoAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "intensity", at::intensity }, { "depth", at::depth }, { "rate", at::rate } },
             .knobStyle = PedalLayout::KnobStyle::ferrule,
             .pictures = juce::ImageCache::getFromMemory (ConjuntoAssets::switches_png, ConjuntoAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture },
                          { "high", at::highArea, at::highPicture },
                          { "effect", at::effectArea, at::effectPicture, Kind::foot },
                          { "vibrato", at::vibratoArea, at::vibratoPicture, Kind::foot },
                          { .control = "on", .area = at::peakArea, .picture = at::peakPicture, .kind = Kind::light, .brightness = [this] { return juce::jlimit (0.0f, 1.0f, 4.0f * (peak - 1.1f)); } },
                          { .control = "on", .area = at::pulseArea, .picture = at::pulsePicture, .kind = Kind::light, .brightness = [this] { return isOn (effect) && ! pulse ? 0.0f : 1.0f; } } },
             .choices = { { "output", "Output" }, { "source", "Plugged into it" } } };
}
}
