#include "Dezena.h"
#include "DezenaAssets.h"
#include "DezenaLayout.h"

namespace barulheira
{
namespace
{
constexpr float range = 12.0f;                  // dB up and down
}

Dezena::Dezena (ParameterState& state)
    : CircuitStage (state, "dezena", { "gain", "volume", "hz31", "hz62", "hz125", "hz250", "hz500", "hz1000", "hz2000", "hz4000", "hz8000", "hz16000" })
{
}

PedalType Dezena::type()
{
    return { "dezena", "Dezena", juce::Colour (0xffb4b8bf), false,
             [] (ParameterList& p)
             {
                 p.onOff    ("on",      "On",     false);
                 p.decibels ("volume",  "Volume", -range, range, 0.0f);
                 p.decibels ("hz31",    "31 Hz",  -range, range, 0.0f);
                 p.decibels ("hz62",    "62 Hz",  -range, range, 0.0f);
                 p.decibels ("hz125",   "125 Hz", -range, range, 0.0f);
                 p.decibels ("hz250",   "250 Hz", -range, range, 0.0f);
                 p.decibels ("hz500",   "500 Hz", -range, range, 0.0f);
                 p.decibels ("hz1000",  "1 kHz",  -range, range, 0.0f);
                 p.decibels ("hz2000",  "2 kHz",  -range, range, 0.0f);
                 p.decibels ("hz4000",  "4 kHz",  -range, range, 0.0f);
                 p.decibels ("hz8000",  "8 kHz",  -range, range, 0.0f);
                 p.decibels ("hz16000", "16 kHz", -range, range, 0.0f);
                 p.decibels ("gain",    "Gain",   -range, range, 0.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Dezena> (state); },
             "TEN BAND EQUALIZER" };
}

DezenaCircuit::Controls Dezena::getControls() const
{
    // knob() turns percent into 0 to 1, and these are decibels.
    const auto level = [this] (size_t index) { return 100.0 * knob (index); };
    DezenaCircuit::Controls controls { level (0), level (1), {} };

    for (size_t k = 0; k < DezenaCircuit::bands; ++k)
        controls.levels[k] = level (2 + k);

    return controls;
}

PedalLayout Dezena::createLayout()
{
    namespace at = dezena_layout;

    PedalLayout layout { .enclosure = juce::ImageCache::getFromMemory (DezenaAssets::enclosure_png, DezenaAssets::enclosure_pngSize),
                         .pictures = juce::ImageCache::getFromMemory (DezenaAssets::switches_png, DezenaAssets::switches_pngSize),
                         .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } },
                         .faderStyle = PedalLayout::FaderStyle::lit };

    for (const auto& [control, centre] : std::initializer_list<std::pair<const char*, juce::Point<float>>> {
             { "volume", at::volume }, { "hz31", at::hz31 }, { "hz62", at::hz62 }, { "hz125", at::hz125 }, { "hz250", at::hz250 }, { "hz500", at::hz500 },
             { "hz1000", at::hz1000 }, { "hz2000", at::hz2000 }, { "hz4000", at::hz4000 }, { "hz8000", at::hz8000 }, { "hz16000", at::hz16000 }, { "gain", at::gain } })
        layout.faders.push_back ({ control, centre, at::faderTravel });

    return layout;
}
}
