#include "Enxame.h"
#include "EnxameAssets.h"
#include "EnxameLayout.h"

namespace barulheira
{
Enxame::Enxame (ParameterState& state)
    : CircuitStage (state, "enxame", { "square", "sub", "osc", "level", "rate" }), oscInterval (raw ("osc_interval")), subInterval (raw ("sub_interval")),
      oscRoot (raw ("osc_root")), subRoot (raw ("sub_root")), vibrato (raw ("vibrato"))
{
}

PedalType Enxame::type()
{
    return { "enxame", "Enxame", juce::Colour (0xffdcdcda), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",           "On",         false);
                 p.percent ("square",       "Square",     35.0f);
                 p.percent ("sub",          "Sub",        50.0f);
                 p.percent ("osc",          "Oscillator", 50.0f);
                 p.percent ("level",        "Level",      30.0f);
                 p.choice  ("osc_interval", "Oscillator Interval", { "Root", "+1 Octave", "+1 Octave and a Fifth", "+2 Octaves", "+2 Octaves and a Major Third",
                                                                     "+2 Octaves and a Fifth", "+2 Octaves and a Minor Seventh", "+3 Octaves" }, 2);
                 p.choice  ("sub_interval", "Sub Interval", { "-1 Octave", "-1 Octave and a Fifth", "-2 Octaves", "-2 Octaves and a Major Third",
                                                              "-2 Octaves and a Fifth", "-2 Octaves and a Minor Seventh", "-3 Octaves", "-3 Octaves and a Second" }, 0);
                 p.percent ("rate",         "Rate",       80.0f);
                 p.choice  ("osc_root",     "Oscillator Root", { "Unison", "-1 Octave", "-2 Octaves" }, 0);
                 p.onOff   ("sub_root",     "Sub from Oscillator", false);
                 p.onOff   ("vibrato",      "Vibrato",    false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Enxame> (state); },
             "LOCKED OSCILLATOR SWARM" };
}

EnxameCircuit::Controls Enxame::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3),
             { (int) oscRoot, (int) oscInterval + 1, (int) subInterval + 2, subRoot > 0.5f, vibrato > 0.5f, knob (4) } };
}

int Enxame::getSwitches() const
{
    return (int) oscRoot + 3 * ((int) oscInterval + 8 * ((int) subInterval + 8 * ((subRoot > 0.5f ? 1 : 0) + (vibrato > 0.5f ? 2 : 0))));
}

PedalLayout Enxame::createLayout()
{
    namespace at = enxame_layout;
    using Style = PedalLayout::KnobStyle;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (EnxameAssets::enclosure_png, EnxameAssets::enclosure_pngSize),
             .knobs = { { "square", at::square }, { "sub", at::sub }, { "osc", at::osc }, { .control = "level", .centre = at::level, .style = Style::flange, .size = at::levelSize },
                        { "osc_interval", at::osc_interval, Style::frost }, { "sub_interval", at::sub_interval, Style::frost },
                        { "rate", at::rate }, { .control = "osc_root", .centre = at::osc_root, .turn = at::osc_rootTurn } },
             .knobStyle = Style::snow,
             .pictures = juce::ImageCache::getFromMemory (EnxameAssets::switches_png, EnxameAssets::switches_pngSize),
             .painted = { { "sub_root", at::sub_rootArea, at::sub_rootPicture },
                          { "vibrato",  at::vibratoArea,  at::vibratoPicture },
                          { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light } } };
}
}
