#include "Valvula.h"
#include "ValvulaAssets.h"
#include "ValvulaLayout.h"

namespace barulheira
{
Valvula::Valvula (ParameterState& state) : CircuitStage (state, "valvula", { "drive", "high", "low", "level" })
{
}

PedalType Valvula::type()
{
    return { "valvula", juce::String::fromUTF8 ("Válvula"), juce::Colour (0xffe6dfc4), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",         false);
                 p.percent ("level", "Out Level",  42.0f);
                 p.percent ("high",  "Hi",         50.0f);
                 p.percent ("low",   "Lo",         50.0f);
                 p.percent ("drive", "Tube Drive", 50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Valvula> (state); },
             "TUBE OVERDRIVE" };
}

PedalLayout Valvula::createLayout()
{
    namespace at = valvula_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (ValvulaAssets::enclosure_png, ValvulaAssets::enclosure_pngSize),
             .knobs = { { "level", at::level }, { "high", at::high }, { "low", at::low }, { "drive", at::drive } },
             .knobStyle = PedalLayout::KnobStyle::canary,
             .pictures = juce::ImageCache::getFromMemory (ValvulaAssets::switches_png, ValvulaAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot },
                          { "on", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } } };
}
}
