#include "Vaivem.h"
#include "NoteLength.h"
#include "VaivemAssets.h"
#include "VaivemLayout.h"

namespace barulheira
{
Vaivem::Vaivem (ParameterState& state) : CircuitStage (state, "vaivem", { "sustain", "record", "volume", "delay" })
{
}

PedalType Vaivem::type()
{
    return { "vaivem", juce::String::fromUTF8 ("Vaiv\xc3\xa9" "m"), juce::Colour (0xffb8943c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",      "On",           false);
                 p.percent ("sustain", "Echo Sustain", 30.0f);
                 p.percent ("record",  "Record Level", 95.0f);
                 p.percent ("volume",  "Echo Volume",  15.0f);
                 p.percentAs ("delay", "Echo Delay",   50.0f, "ms", [] (float knob) { return 1000.0 * VaivemCircuit::seconds (knob); });
                 p.choice  ("sync",    "Sync",         { "Off", "On" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Vaivem> (state); },
             "TAPE ECHO + PREAMP" };
}

double Vaivem::delayInTime() const
{
    if (! follows())
        return knob (3);

    const auto beat = 60.0 / transport.beatsPerMinute, shortest = VaivemCircuit::shortest, longest = VaivemCircuit::longest;
    const auto note = beat * nearestNote (VaivemCircuit::seconds (knob (3)) / beat, shortest / beat, longest / beat);
    return (note - shortest) / (longest - shortest);
}

PedalLayout Vaivem::createLayout()
{
    namespace at = vaivem_layout;
    using Kind = PedalLayout::Painted::Kind;
    using Style = PedalLayout::KnobStyle;

    return { .enclosure = juce::ImageCache::getFromMemory (VaivemAssets::enclosure_png, VaivemAssets::enclosure_pngSize),
             .knobs = { { "sustain", at::sustain }, { "record", at::record, Style::trimmer }, { "volume", at::volume } },
             .box = { 104.0f, 141.5f, 1105.0f, 486.5f },
             .faders = { { "delay", at::delay, at::faderTravel, true } },
             .knobStyle = Style::ribbed,
             .pictures = juce::ImageCache::getFromMemory (VaivemAssets::switches_png, VaivemAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture }, { "on", at::lightArea, at::lightPicture, Kind::light } },
             .choices = { { "sync", "Echo delay in time with the song" } },
             .faderStyle = PedalLayout::FaderStyle::block };
}
}
