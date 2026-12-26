#include "Faisca.h"
#include "FaiscaAssets.h"
#include "FaiscaLayout.h"

namespace barulheira
{
Faisca::Faisca (ParameterState& state) : CircuitStage (state, "faisca", { "drive", "tone", "level" })
{
}

PedalType Faisca::type()
{
    return { "faisca", juce::String::fromUTF8 ("Faísca"), juce::Colour (0xffe8cf5a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("drive", "Drive", 40.0f);
                 p.percent ("tone",  "Tone",  50.0f);
                 p.percent ("level", "Level", 42.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Faisca> (state); },
             "LOPSIDED OVERDRIVE" };
}

PedalLayout Faisca::createLayout()
{
    namespace at = faisca_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (FaiscaAssets::enclosure_png, FaiscaAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "tone", at::tone, PedalLayout::KnobStyle::ribbed }, { "drive", at::drive } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = juce::ImageCache::getFromMemory (FaiscaAssets::switches_png, FaiscaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } } };
}
}
