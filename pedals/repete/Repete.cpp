#include "Repete.h"
#include "NoteLength.h"
#include "RepeteAssets.h"
#include "RepeteLayout.h"

namespace barulheira
{
Repete::Repete (ParameterState& state) : CircuitStage (state, "repete", { "level", "feedback", "time" })
{
}

PedalType Repete::type()
{
    return { "repete", "Repete", juce::Colour (0xffe9e4d6), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",           false);
                 p.percent ("level",    "Effect Level", 50.0f);
                 p.percent ("feedback", "Feedback",     35.0f);
                 p.percent ("time",     "Delay Time",   80.0f);
                 p.choice  ("mode",     "Mode",         { "S 50 ms", "M 200 ms", "L 800 ms", "Hold" }, 2);
                 p.onOff   ("hold",     "Keep",         false);
                 p.onOff   ("sync",     "Sync",         false);
                 p.onOff   ("stereo",   "Stereo",       false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Repete> (state); },
             "DIGITAL DELAY" };
}

double Repete::getDelay() const
{
    const auto wanted = RepeteCircuit::seconds (knob (2), getMode());
    if (! follows())
        return wanted;

    const auto beat = 60.0 / transport.beatsPerMinute;
    return beat * nearestNote (wanted / beat, RepeteCircuit::seconds (0.0, getMode()) / beat, RepeteCircuit::seconds (1.0, getMode()) / beat);
}

PedalLayout Repete::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = repete_layout;

    return { .enclosure = Artwork (RepeteAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "level", at::level }, { "feedback", at::feedback }, { "time", at::time },
                        { .control = "mode", .centre = at::mode, .turn = at::modeTurn } },
             .knobStyle = PedalLayout::KnobStyle::lagoon,
             .pictures = Artwork (RepeteAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { .control = "stereo", .area = at::stereoArea, .picture = at::stereoPicture, .reach = at::stereoReach },
                          { "hold", at::holdArea, at::holdPicture },
                          { "sync", at::syncArea, at::syncPicture } } };
}
}
