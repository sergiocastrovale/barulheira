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
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Quimera> (state); } };
}

PedalLayout Quimera::createLayout()
{
    namespace at = quimera_layout;

    return { juce::ImageCache::getFromMemory (QuimeraAssets::enclosure_png, QuimeraAssets::enclosure_pngSize),
             { { "gain", at::gain }, { "treble", at::treble }, { "output", at::output } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } } };
}
}
