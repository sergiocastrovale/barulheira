#include "Miau.h"
#include "MiauAssets.h"
#include "MiauLayout.h"

namespace barulheira
{
Miau::Miau (ParameterState& state) : CircuitStage (state, "miau", { "gain", "peak" })
{
}

PedalType Miau::type()
{
    return { "miau", "Miau", juce::Colour (0xff3c64b4), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",              false);
                 p.choice  ("mode",   "Mode",            { "Low Pass", "Band Pass", "High Pass" }, 1);
                 p.percent ("peak",   "Peak",            90.0f);
                 p.percent ("gain",   "Gain",            45.0f);
                 p.onOff   ("range",  "High Range",      false);
                 p.onOff   ("drive",  "Drive Up",        true);
                 p.choice  ("reach",  "Sweep Reaches",   { "Lower", "Typical", "Higher" }, 1);
                 p.choice  ("source", "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Miau> (state); },
             "ENVELOPE FILTER" };
}

MiauCircuit::Controls Miau::getControls() const
{
    constexpr double resistors[] { 6.8e3, 3.9e3, 2.2e3 };
    return { knob (0), knob (1), (MiauCircuit::Mode) juce::roundToInt (mode.load()), range > 0.5f, drive > 0.5f,
             resistors[juce::roundToInt (reach.load())], (MiauCircuit::Source) juce::roundToInt (source.load()) };
}

PedalLayout Miau::createLayout()
{
    namespace at = miau_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (MiauAssets::enclosure_png, MiauAssets::enclosure_pngSize),
             .knobs = { { "peak", at::peak }, { "gain", at::gain } },
             .knobStyle = PedalLayout::KnobStyle::rimmed,
             .pictures = juce::ImageCache::getFromMemory (MiauAssets::switches_png, MiauAssets::switches_pngSize),
             .painted = { { "mode", at::modeArea, at::modePicture, Kind::rotary },
                          { "range", at::rangeArea, at::rangePicture },
                          { "drive", at::driveArea, at::drivePicture },
                          { "on", at::powerArea, at::powerPicture },
                          { "on", at::onArea, at::onPicture, Kind::foot } },
             .choices = { { "reach", "The sweep reaches" }, { "source", "Plugged into it" } } };
}
}
