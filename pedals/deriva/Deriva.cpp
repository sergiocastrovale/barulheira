#include "Deriva.h"
#include "DerivaAssets.h"
#include "DerivaLayout.h"

namespace barulheira
{
Deriva::Deriva (ParameterState& state) : CircuitPedal (state, "deriva", { "rate", "damp", "depth", "lpg", "mix", "volume" })
{
}

PedalType Deriva::type()
{
    return { "deriva", "Deriva", juce::Colour (0xffc9b48a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",            false);
                 p.percent ("rate",   "Rate",          50.0f);
                 p.percent ("damp",   "Damp",          45.0f);
                 p.percent ("depth",  "Depth",         45.0f);
                 p.percent ("lpg",    "Low-pass gate", 65.0f);
                 p.percent ("mix",    "Mix",           60.0f);
                 p.percent ("volume", "Volume",        36.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Deriva> (state); } };
}

PedalLayout Deriva::createLayout()
{
    namespace at = deriva_layout;

    return { juce::ImageCache::getFromMemory (DerivaAssets::enclosure_png, DerivaAssets::enclosure_pngSize),
             { { "rate", at::rate }, { "damp", at::damp }, { "depth", at::depth }, { "lpg", at::lpg }, { "mix", at::mix }, { "volume", at::volume } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } } };
}
}
