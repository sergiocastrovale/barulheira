#include "Quimera.h"
#include "QuimeraAssets.h"
#include "QuimeraLayout.h"

namespace barulheira
{
Quimera::Quimera (ParameterState& state) : CircuitStage (state, "quimera", { "gain", "treble", "output" })
{
}

PedalType Quimera::type()
{
    return { "quimera", "Quimera", juce::Colour (0xffc9a04a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",     false);
                 p.percent ("gain",   "Gain",   40.0f);
                 p.percent ("treble", "Treble", 50.0f);
                 p.percent ("output", "Output", 11.0f);     // as loud as the clean signal
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Quimera> (state); },
             "CLEAN + DRIVE" };
}

PedalLayout Quimera::createLayout()
{
    namespace at = quimera_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (QuimeraAssets::enclosure_png, QuimeraAssets::enclosure_pngSize),
             .knobs = { { "gain", at::gain }, { "treble", at::treble }, { "output", at::output } },
             .box = { 104.0f, 136.5f, 598.0f, 470.0f },
             .knobStyle = PedalLayout::KnobStyle::oxblood,
             .pictures = juce::ImageCache::getFromMemory (QuimeraAssets::switches_png, QuimeraAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot }, { "on", at::lightArea, at::lightPicture, Kind::light } } };
}
}
