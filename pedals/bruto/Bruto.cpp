#include "Bruto.h"
#include "BrutoAssets.h"
#include "BrutoLayout.h"

namespace barulheira
{
Bruto::Bruto (ParameterState& state) : CircuitPedal (state, "bruto", { "volume", "bass", "treble", "presence", "tight", "gain", "trim" })
{
}

PedalType Bruto::type()
{
    return { "bruto", "Bruto", juce::Colour (0xff9c2b20), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",       "On",       false);
                 p.percent ("volume",   "Volume",   30.0f);
                 p.percent ("bass",     "Bass",     50.0f);
                 p.percent ("treble",   "Treble",   50.0f);
                 p.percent ("presence", "Presence", 50.0f);
                 p.percent ("tight",    "Tight",    40.0f);
                 p.percent ("gain",     "Gain",     50.0f);
                 p.percent ("trim",     "Trim",     50.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Bruto> (state); } };
}

BrutoCircuit::Controls Bruto::getControls() const
{
    return { knob (5), knob (4), knob (1), knob (2), knob (3), knob (0), knob (6) };
}

PedalLayout Bruto::createLayout()
{
    namespace at = bruto_layout;

    return { juce::ImageCache::getFromMemory (BrutoAssets::enclosure_png, BrutoAssets::enclosure_pngSize),
             { { "volume", at::volume }, { "bass", at::bass }, { "treble", at::treble }, { "presence", at::presence },
               { "tight", at::tight }, { "gain", at::gain }, { "trim", at::trim } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } } } };
}
}
