#include "Galego800.h"
#include "Galego800Assets.h"
#include "Galego800Layout.h"

namespace barulheira
{
Galego800::Galego800 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "high_mid", "low_mid", "bass", "boost", "frequency", "high_master", "low_master" }),
      switches { &raw ("pad"), &raw ("low_cut"), &raw ("contour"), &raw ("high_boost"), &raw ("biamp") }
{
}

AmpType Galego800::type()
{
    return { "galego_800", "Galego 800", juce::Colour (0xffb9bcc0), "b15_1x15",
             [] (ParameterList& p)
             {
                 p.percent ("volume",      "Volume",         50.0f);
                 p.onOff   ("pad",         "-10 dB",         false);
                 p.onOff   ("low_cut",     "Low Cut",        false);
                 p.onOff   ("contour",     "Mid Contour",    false);
                 p.onOff   ("high_boost",  "High Boost",     false);
                 p.percent ("treble",      "Treble",         50.0f);
                 p.percent ("high_mid",    "High Mid",       50.0f);
                 p.percent ("low_mid",     "Low Mid",        50.0f);
                 p.percent ("bass",        "Bass",           50.0f);
                 p.percent ("boost",       "Boost",          50.0f);
                 p.percent ("frequency",   "Crossover",      50.0f);
                 p.onOff   ("biamp",       "Bi-amp",         false);
                 p.percent ("high_master", "100 W Master",   50.0f);
                 p.percent ("low_master",  "300 W Master",   50.0f);
             },
             []() -> PedalLayout
             {
                 namespace at = galego_800_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { .enclosure = Artwork (Galego800Assets::getNamedResource, "enclosure.png"),
                          .knobs = { { "volume", at::volume }, { "treble", at::treble }, { "high_mid", at::high_mid }, { "low_mid", at::low_mid }, { "bass", at::bass },
                                     { "boost", at::boost }, { "frequency", at::frequency }, { "high_master", at::high_master }, { "low_master", at::low_master } },
                          .box = at::body,
                          .knobStyle = PedalLayout::KnobStyle::pebble,
                          .pictures = Artwork (Galego800Assets::getNamedResource, "switches.png"),
                          .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                       { "pad", at::padArea, at::padPicture },
                                       { "low_cut", at::low_cutArea, at::low_cutPicture },
                                       { "contour", at::contourArea, at::contourPicture },
                                       { "high_boost", at::high_boostArea, at::high_boostPicture },
                                       { "biamp", at::biampArea, at::biampPicture },
                                       { PedalLayout::powerControl, at::boostedArea, at::boostedPicture, Kind::light },
                                       { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } },
                          .knobSize = at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Galego800> (state, slotAndID); },
             "TRANSISTOR BASS HEAD, 300 + 100 W" };
}

dsp::Galego800Circuit::Controls Galego800::getControls() const
{
    const auto on = [this] (size_t i) { return *switches[i] > 0.5f; };
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), on (0), on (1), on (2), on (3), on (4) };
}

int Galego800::getSwitches() const
{
    int all = 0;
    for (const auto* one : switches)
        all = 2 * all + (*one > 0.5f ? 1 : 0);

    return all;
}
}
