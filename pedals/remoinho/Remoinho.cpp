#include "Remoinho.h"
#include "RemoinhoAssets.h"
#include "RemoinhoLayout.h"

namespace barulheira
{
Remoinho::Remoinho (ParameterState& state) : CircuitStage (state, "remoinho", { "speed", "intensity", "volume" })
{
}

PedalType Remoinho::type()
{
    return { "remoinho", "Remoinho", juce::Colour (0xffb42a36), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",        "On",        false);
                 p.percent ("volume",    "Volume",    75.0f);
                 p.choice  ("mode",      "Mode",      { "Chorus", "Vibrato" }, 0);
                 p.percent ("intensity", "Intensity", 70.0f);
                 p.percent ("speed",     "Speed",     50.0f);
                 p.choice  ("source",    "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 3);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Remoinho> (state); },
             "PHOTOCELL PHASER + VIBRATO" };
}

RemoinhoCircuit::Controls Remoinho::getControls() const
{
    const auto choices = getSwitches();
    return { knob (0), knob (1), knob (2), (RemoinhoCircuit::Mode) (choices / 10), (RemoinhoCircuit::Source) (choices % 10) };
}

PedalLayout Remoinho::createLayout()
{
    namespace at = remoinho_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (RemoinhoAssets::enclosure_png, RemoinhoAssets::enclosure_pngSize),
             .knobs = { { "volume", at::volume }, { "intensity", at::intensity } },
             .knobStyle = PedalLayout::KnobStyle::beak,
             .pictures = juce::ImageCache::getFromMemory (RemoinhoAssets::switches_png, RemoinhoAssets::switches_pngSize),
             .painted = { { "mode", at::modeArea, at::modePicture },
                          { "on", at::onArea, at::onPicture },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize,
             .choices = { { "source", "Plugged into it" } },
             .treadle = PedalLayout::Treadle { "speed", {}, at::treadleArea, {},
                                               juce::ImageCache::getFromMemory (RemoinhoAssets::treadle_jpg, RemoinhoAssets::treadle_jpgSize),
                                               juce::ImageCache::getFromMemory (RemoinhoAssets::treadle_alpha_png, RemoinhoAssets::treadle_alpha_pngSize) } };
}
}
