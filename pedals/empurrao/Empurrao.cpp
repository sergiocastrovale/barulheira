#include "Empurrao.h"
#include "EmpurraoAssets.h"
#include "EmpurraoLayout.h"

namespace barulheira
{
Empurrao::Empurrao (ParameterState& state) : CircuitStage (state, "empurrao", { "volume", "treble", "bass" })
{
}

PedalType Empurrao::type()
{
    return { "empurrao", juce::String::fromUTF8 ("Empurr\xc3\xa3o"), juce::Colour (0xffeb6a1c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",     false);
                 p.percent ("volume", "Volume", 40.0f);
                 p.percent ("treble", "Treble", 50.0f);
                 p.percent ("bass",   "Bass",   50.0f);
                 p.choice  ("source", "Plugged Into It", dsp::circuit::GuitarSource::getNames(), 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Empurrao> (state); },
             "BOOSTER" };
}

PedalLayout Empurrao::createLayout()
{
    namespace at = empurrao_layout;

    return { .enclosure = juce::ImageCache::getFromMemory (EmpurraoAssets::enclosure_png, EmpurraoAssets::enclosure_pngSize),
             .knobs = { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass } },
             .knobStyle = PedalLayout::KnobStyle::ribbed,
             .pictures = juce::ImageCache::getFromMemory (EmpurraoAssets::switches_png, EmpurraoAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } },
             .knobSize = at::knobSize,
             .choices = { { "source", "Plugged into it" } } };
}
}
