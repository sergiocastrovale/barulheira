#include "Ferrugem.h"
#include "FerrugemAssets.h"
#include "FerrugemLayout.h"

namespace barulheira
{
Ferrugem::Ferrugem (ParameterState& state) : CircuitStage (state, "ferrugem", { "distortion", "filter", "volume" })
{
}

PedalType Ferrugem::type()
{
    return { "ferrugem", "Ferrugem", juce::Colour (0xff3a3a3e), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",         "On",         false);
                 p.percent ("distortion", "Distortion", 50.0f);
                 p.percent ("filter",     "Filter",     40.0f);     // the more, the darker, like the original
                 p.percent ("volume",     "Volume",     47.0f);     // as loud as the clean signal
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Ferrugem> (state); },
             "SLOW-CHIP DISTORTION" };
}

PedalLayout Ferrugem::createLayout()
{
    namespace at = ferrugem_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (FerrugemAssets::enclosure_png, FerrugemAssets::enclosure_pngSize),
             .knobs = { { "distortion", at::distortion }, { "filter", at::filter }, { "volume", at::volume } },
             .knobStyle = PedalLayout::KnobStyle::drum,
             .pictures = juce::ImageCache::getFromMemory (FerrugemAssets::switches_png, FerrugemAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } } };
}
}
