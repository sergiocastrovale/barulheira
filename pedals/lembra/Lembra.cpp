#include "Lembra.h"
#include "LembraAssets.h"
#include "LembraLayout.h"
#include "core/NoteLength.h"

namespace barulheira
{
using Circuit = LembraCircuit;

Lembra::Lembra (ParameterState& state) : CircuitStage (state, "lembra", { "delay", "feedback", "level" })
{
}

PedalType Lembra::type()
{
    return { "lembra", "Lembra", juce::Colour (0xff1c6fb4), false,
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
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Lembra> (state); },
             "DELAY WITH TEN FACES" };
}

Circuit::Controls Lembra::getControls() const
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
int Lembra::getSwitches() const
{
    return chosen (character) + 16 * chosen (notes) + (follows() ? 64 * juce::roundToInt (100.0 * transport.beatsPerMinute) : 0);
}

/** With Feedback nearly full up, and in a loop, they never end. */
double Lembra::secondsOfEchoes() const
{
    return chosen (character) == Circuit::loop || knob (1) > 0.9 ? 0.0 : 60.0;
}

PedalLayout Lembra::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = lembra_layout;

    return { .enclosure = Artwork (LembraAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "delay", at::delay }, { "feedback", at::feedback }, { "level", at::level }, { .control = "type", .centre = at::type, .turn = at::typeTurn } },
             .knobStyle = PedalLayout::KnobStyle::bar,
             .pictures = Artwork (LembraAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { "notes", at::notesArea, at::notesPicture } },
             .knobSize = at::knobSize,
             .choices = { { "sync", "Tempo" } } };
}
}
