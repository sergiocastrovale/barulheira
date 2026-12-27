#include "Ciclone.h"
#include "CicloneAssets.h"
#include "CicloneLayout.h"

namespace barulheira
{
Ciclone::Ciclone (ParameterState& state) : CircuitStage (state, "ciclone", { "manual", "width", "speed", "regen" })
{
}

PedalType Ciclone::type()
{
    return { "ciclone", "Ciclone", juce::Colour (0xff5a626c), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",     "On",           false);
                 p.percent ("manual", "Manual",       35.0f);
                 p.percent ("width",  "Width",        55.0f);
                 p.percent ("speed",  "Speed",        25.0f);
                 p.percent ("regen",  "Regeneration", 60.0f);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Ciclone> (state); },
             "FOUR-KNOB FLANGER" };
}

PedalLayout Ciclone::createLayout()
{
    namespace at = ciclone_layout;
    using Style = PedalLayout::KnobStyle;

    return { .enclosure = juce::ImageCache::getFromMemory (CicloneAssets::enclosure_png, CicloneAssets::enclosure_pngSize),
             .knobs = { { "manual", at::manual, Style::tyre }, { "width", at::width }, { "speed", at::speed }, { "regen", at::regen, Style::tyre } },
             .knobStyle = Style::lobed,
             .pictures = juce::ImageCache::getFromMemory (CicloneAssets::switches_png, CicloneAssets::switches_pngSize),
             .painted = { { "on", at::onArea, at::onPicture, PedalLayout::Painted::Kind::foot } } };
}
}
