#include "Estopa.h"
#include "EstopaAssets.h"
#include "EstopaLayout.h"

namespace barulheira
{
Estopa::Estopa (ParameterState& state) : CircuitStage (state, "estopa", { "level", "gain", "middle", "presence", "bass", "treble" })
{
}

PedalType Estopa::type()
{
    return { "estopa", "Estopa", juce::Colour (0xffd9a24a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("level",    "Level",    50.0f);
                 p.percent ("gain",     "Gain",     50.0f);
                 p.percent ("middle",   "Middle",   50.0f);
                 p.percent ("presence", "Presence", 40.0f);
                 p.percent ("bass",     "Bass",     40.0f);
                 p.percent ("treble",   "Treble",   60.0f);
                 p.choice  ("input",    "Input",    { "Bright In", "Input" }, 1);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Estopa> (state); },
             "TWEED AMP IN A PEDAL" };
}

PedalLayout Estopa::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    using Style = PedalLayout::KnobStyle;
    namespace at = estopa_layout;

    // Two pairs of knobs share a place. The inner one comes last, so that it lies on top.
    return { .enclosure = juce::ImageCache::getFromMemory (EstopaAssets::enclosure_png, EstopaAssets::enclosure_pngSize),
             .knobs = { { "presence", at::presence }, { "middle", at::middle, Style::pin }, { "bass", at::bass, Style::domed }, { "treble", at::treble, Style::domed },
                        { "level", at::level }, { "gain", at::gain, Style::pin } },
             .knobStyle = Style::hoop,
             .pictures = juce::ImageCache::getFromMemory (EstopaAssets::switches_png, EstopaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } },
             .choices = { { "input", "Cable in" } } };
}
}
