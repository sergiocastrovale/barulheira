#include "Coro.h"
#include "CoroAssets.h"
#include "CoroLayout.h"

namespace barulheira
{
Coro::Coro (ParameterState& state) : CircuitStage (state, "coro", { "rate", "depth" })
{
}

PedalType Coro::type()
{
    return { "coro", "Coro", juce::Colour (0xff1bb4e6), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("rate",  "Rate",  30.0f);
                 p.percent ("depth", "Depth", 60.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Coro> (state); },
             "ANALOG CHORUS" };
}

PedalLayout Coro::createLayout()
{
    namespace at = coro_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (CoroAssets::enclosure_png, CoroAssets::enclosure_pngSize),
             .knobs = { { "rate", at::rate }, { "depth", at::depth } },
             .knobStyle = PedalLayout::KnobStyle::flange,
             .pictures = juce::ImageCache::getFromMemory (CoroAssets::switches_png, CoroAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
             .knobSize = at::knobSize };
}
}
