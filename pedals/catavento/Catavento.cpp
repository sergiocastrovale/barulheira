#include "Catavento.h"
#include "CataventoAssets.h"
#include "CataventoLayout.h"

namespace barulheira
{
Catavento::Catavento (ParameterState& state) : CircuitStage (state, "catavento", { "fuzz_level", "wah_level", "blend", "pedal" })
{
}

PedalType Catavento::type()
{
    return { "catavento", "Catavento", juce::Colour (0xffb4b6b8), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",         "On",         false);
                 p.onOff   ("fuzz",       "Fuzz",       true);
                 p.onOff   ("wah",        "Wah",        true);
                 p.percent ("pedal",      "Pedal",      60.0f);
                 p.percent ("fuzz_level", "Fuzz Level", 60.0f);
                 p.percent ("wah_level",  "Wah Level",  60.0f);
                 p.percent ("blend",      "Blend",      100.0f);
                 p.choice  ("source",     "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Catavento> (state); },
             "FUZZ, WAH AND VOLUME" };
}

CataventoCircuit::Controls Catavento::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), fuzz > 0.5f, wah > 0.5f, (CataventoCircuit::Source) juce::roundToInt (source.load()) };
}

PedalLayout Catavento::createLayout()
{
    namespace at = catavento_layout;
    using Style = PedalLayout::KnobStyle;

    return { .enclosure = Artwork (CataventoAssets::getNamedResource, "enclosure.png"),
             .knobs = { { "fuzz_level", at::fuzz_level }, { "wah_level", at::wah_level }, { "blend", at::blend } },
             .knobStyle = Style::wheel,
             .knobSize = at::knobSize,
             .choices = { { "source", "Plugged into it" } },
             .treadle = PedalLayout::Treadle { "pedal", "on", at::treadleArea, at::toe,
                                               Artwork (CataventoAssets::getNamedResource, "treadle.jpg"),
                                               Artwork (CataventoAssets::getNamedResource, "treadle_alpha.png"),
                                               { { "wah", at::wahSwitch }, { "fuzz", at::fuzzSwitch } } } };
}
}
