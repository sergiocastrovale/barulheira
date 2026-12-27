#include "Lembranca.h"
#include "LembrancaAssets.h"
#include "LembrancaLayout.h"
#include "core/NoteLength.h"

namespace barulheira
{
using Circuit = LembrancaCircuit;

Lembranca::Lembranca (ParameterState& state) : CircuitStage (state, "lembranca", { "delay", "feedback", "level" })
{
}

PedalType Lembranca::type()
{
    return { "lembranca", juce::String::fromUTF8 ("Lembrança"), juce::Colour (0xff1c6fb4), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("delay",    "Delay",    50.0f);
                 p.percent ("feedback", "Feedback", 30.0f);
                 p.percent ("level",    "FX Level", 50.0f);
                 p.choice  ("type",     "Type",     { "2290", "Analog", "Tape", "Lo-Fi", "Dynamic", "Mod", "Ping-Pong", "Slap", "Reverse", "Loop" }, 0);
                 p.choice  ("notes",    "Notes",    { "Quarter", "Dotted Eighth", "Both" }, 0);
                 p.choice  ("sync",     "Tempo",    { "Delay Knob", "Song" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Lembranca> (state); },
             "DELAY WITH TEN FACES" };
}

Circuit::Controls Lembranca::getControls() const
{
    const auto kind = chosen (character);
    auto seconds = Circuit::secondsAt (knob (0), kind);
    if (follows())
    {
        const auto beat = 60.0 / transport.beatsPerMinute;
        seconds = beat * nearestNote (seconds / beat, Circuit::shortest / beat, Circuit::secondsAt (1.0, kind) / beat);
    }

    return { seconds, knob (1), knob (2), kind, chosen (notes), channels == 1 };
}

/** A new tempo moves the delay like a switch. */
int Lembranca::getSwitches() const
{
    return chosen (character) + 16 * chosen (notes) + (follows() ? 64 * juce::roundToInt (100.0 * transport.beatsPerMinute) : 0);
}

/** With Feedback nearly full up, and in a loop, they never end. */
double Lembranca::secondsOfEchoes() const
{
    return chosen (character) == Circuit::loop || knob (1) > 0.9 ? 0.0 : 60.0;
}

PedalLayout Lembranca::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = lembranca_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (LembrancaAssets::enclosure_png, LembrancaAssets::enclosure_pngSize),
             .knobs = { { "delay", at::delay }, { "feedback", at::feedback }, { "level", at::level }, { .control = "type", .centre = at::type, .turn = at::typeTurn } },
             .knobStyle = PedalLayout::KnobStyle::bar,
             .pictures = juce::ImageCache::getFromMemory (LembrancaAssets::switches_png, LembrancaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { "notes", at::notesArea, at::notesPicture } },
             .knobSize = at::knobSize,
             .choices = { { "sync", "Tempo" } } };
}
}
