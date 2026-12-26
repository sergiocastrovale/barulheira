#include "Orbita.h"
#include "OrbitaAssets.h"
#include "OrbitaLayout.h"
#include "NoteLength.h"

namespace barulheira
{
Orbita::Orbita (ParameterState& state) : CircuitStage (state, "orbita", { "instrument", "mic1", "mic2", "bass", "treble", "reverb", "rate", "intensity", "echo" })
{
}

PedalType Orbita::type()
{
    return { "orbita", juce::String::fromUTF8 ("Órbita"), juce::Colour (0xff5d7a2c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",         "On",                false);
                 p.percent ("mic1",       "Mic Volume 1",      0.0f);
                 p.percent ("mic2",       "Mic Volume 2",      0.0f);
                 p.percent ("instrument", "Instrument Volume", 25.0f);
                 p.choice  ("mode",       "Mode",              { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "Reverb Only" }, 1);
                 p.percent ("bass",       "Bass",              50.0f);
                 p.percent ("treble",     "Treble",            50.0f);
                 p.percent ("reverb",     "Reverb Volume",     30.0f);
                 p.percentAs ("rate",     "Repeat Rate",       50.0f, "ms", [] (float knob) { return 1000.0 * OrbitaCircuit::seconds (0, knob); });
                 p.percent ("intensity",  "Intensity",         45.0f);
                 p.percent ("echo",       "Echo Volume",       50.0f);
                 p.onOff   ("normal",     "Normal",            false);
                 p.choice  ("level",      "Output Level",      { "H", "M", "L" }, 0);
                 p.choice  ("sync",       "Sync",              { "Off", "On" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Orbita> (state); },
             "TAPE ECHO + SPRING REVERB" };
}

OrbitaCircuit::Controls Orbita::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), rateInTime(), knob (7), knob (8), getMode(), normal > 0.5f, juce::roundToInt (level.load()) };
}

/** A new tempo moves the motor like a switch. */
int Orbita::getSwitches() const
{
    return getMode() + (normal > 0.5f ? 16 : 0) + 32 * juce::roundToInt (level.load()) + (follows() ? 128 * juce::roundToInt (1000.0 * transport.beatsPerMinute) : 0);
}

double Orbita::rateInTime() const
{
    if (! follows())
        return knob (6);

    const auto beat = 60.0 / transport.beatsPerMinute, shortest = OrbitaCircuit::seconds (0, 1.0), longest = OrbitaCircuit::seconds (0, 0.0);
    const auto note = beat * nearestNote (OrbitaCircuit::seconds (0, knob (6)) / beat, shortest / beat, longest / beat);
    // The time is turned around: twice the speed is half the time.
    return (1.0 / note - 1.0 / longest) / (1.0 / shortest - 1.0 / longest);
}

/** Beyond a point the echoes grow by themselves, and would never end. The more heads play, the earlier. */
double Orbita::secondsOfEchoes() const
{
    auto heads = 0;
    for (int i = 0; i < 3; ++i)
        heads += OrbitaCircuit::plays (getMode(), i) ? 1 : 0;

    return heads * knob (7) > 0.75 ? 0.0 : 15.0;
}

void Orbita::observe (OrbitaCircuit& machine)
{
    const auto now = (float) machine.takeLevel();
    peak = juce::jmax (now, peak.load() * 0.9f);
    average = (float) machine.getAverage();
}

PedalLayout Orbita::createLayout()
{
    namespace at = orbita_layout;
    using Kind = PedalLayout::Painted::Kind;
    using Style = PedalLayout::KnobStyle;

    // The lamp starts to glow where the needle reaches 0, and is bright 3 dB later. 0 is at 71 % of the way of the needle.
    return { .enclosure = juce::ImageCache::getFromMemory (OrbitaAssets::enclosure_png, OrbitaAssets::enclosure_pngSize),
             .knobs = { { "mic1", at::mic1 }, { "mic2", at::mic2 }, { "instrument", at::instrument }, { "mode", at::mode, Style::selector },
                        { "bass", at::bass }, { "treble", at::treble }, { "reverb", at::reverb }, { "rate", at::rate }, { "intensity", at::intensity }, { "echo", at::echo } },
             .box = { 104.0f, 141.5f, 1105.0f, 486.5f },
             .knobStyle = Style::turned,
             .pictures = juce::ImageCache::getFromMemory (OrbitaAssets::switches_png, OrbitaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture },
                          { "on", at::powerArea, at::powerPicture, Kind::light },
                          { .control = "on", .area = at::peakArea, .picture = at::peakPicture, .kind = Kind::light, .brightness = [this] { return juce::jlimit (0.0f, 1.0f, 2.5f * (peak - 1.0f)); } },
                          { "normal", at::normalArea, at::normalPicture },
                          { "level", at::levelArea, at::levelPicture, Kind::rotary } },
             .choices = { { "sync", "Repeat rate in time with the song" } },
             .needles = { { at::meterAxis, at::meterLength, at::meterSwing, at::meterWindow, [this] { return 0.708f * average; } } } };
}
}
