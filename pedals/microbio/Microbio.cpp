#include "Microbio.h"
#include "MicrobioAssets.h"
#include "MicrobioLayout.h"

namespace barulheira
{
Microbio::Microbio (ParameterState& state)
    : CircuitStage (state, "microbio", { "trigger", "sub", "guitar", "octave", "square", "delay", "resonance", "start", "stop", "rate" })
{
}

PedalType Microbio::type()
{
    return { "microbio", juce::String::fromUTF8 ("Micróbio"), juce::Colour (0xffb9b4b0), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",        "On",              false);
                 p.percent ("trigger",   "Trigger",         80.0f);
                 p.percent ("sub",       "Sub Octave",      70.0f);
                 p.percent ("guitar",    "Guitar",          50.0f);
                 p.percent ("octave",    "Octave",          30.0f);
                 p.percent ("square",    "Square Wave",     50.0f);
                 p.percent ("delay",     "Attack Delay",    0.0f);
                 p.percent ("resonance", "Resonance",       50.0f);
                 p.percent ("start",     "Start Frequency", 90.0f);
                 p.percent ("stop",      "Stop Frequency",  25.0f);
                 p.percent ("rate",      "Rate",            40.0f);
                 p.choice  ("trimmer",   "Preamp Trimmer",  { "Humbuckers", "Factory", "Weak Pickups" }, 1);
                 p.choice  ("version",   "Version",         { "Guitar", "Bass" }, 0);
                 p.choice  ("source",    "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Microbio> (state); },
             "GUITAR SYNTHESIZER" };
}

MicrobioCircuit::Controls Microbio::getControls() const
{
    constexpr double gains[] { 2.5, 5.0, 10.0 };
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9),
             gains[juce::roundToInt (trimmer.load())], version > 0.5f, (MicrobioCircuit::Source) juce::roundToInt (source.load()) };
}

PedalLayout Microbio::createLayout()
{
    namespace at = microbio_layout;

    PedalLayout layout { .enclosure = juce::ImageCache::getFromMemory (MicrobioAssets::enclosure_png, MicrobioAssets::enclosure_pngSize),
                         .pictures = juce::ImageCache::getFromMemory (MicrobioAssets::switches_png, MicrobioAssets::switches_pngSize),
                         .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                                      { "on", at::powerArea, at::powerPicture, PedalLayout::Painted::Kind::light } },
                         .choices = { { "version", "Version" }, { "trimmer", "Trimmer of the preamp, for" }, { "source", "Plugged into it" } },
                         .faderStyle = PedalLayout::FaderStyle::ivory };

    for (const auto& [control, centre] : std::initializer_list<std::pair<const char*, juce::Point<float>>> {
             { "trigger", at::trigger }, { "sub", at::sub }, { "guitar", at::guitar }, { "octave", at::octave }, { "square", at::square },
             { "delay", at::delay }, { "resonance", at::resonance }, { "start", at::start }, { "stop", at::stop }, { "rate", at::rate } })
        layout.faders.push_back ({ control, centre, at::faderTravel });

    return layout;
}
}
