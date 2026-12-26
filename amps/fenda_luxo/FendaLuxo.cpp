#include "FendaLuxo.h"
#include "FendaLuxoAssets.h"
#include "FendaLuxoLayout.h"

namespace barulheira
{
FendaLuxo::FendaLuxo (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "reverb", "speed", "intensity", "normal_volume", "normal_treble", "normal_bass" }), input (raw ("input"))
{
}

AmpType FendaLuxo::type()
{
    return { "fenda_luxo", "Fenda Luxo", juce::Colour (0xff7f95b8), "oxford_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",        "Volume",        45.0f);
                 p.percent ("treble",        "Treble",        60.0f);
                 p.percent ("bass",          "Bass",          40.0f);
                 p.percent ("reverb",        "Reverb",        25.0f);
                 p.percent ("speed",         "Speed",         40.0f);
                 p.percent ("intensity",     "Intensity",     0.0f);
                 p.percent ("normal_volume", "Normal Volume", 45.0f);
                 p.percent ("normal_treble", "Normal Treble", 60.0f);
                 p.percent ("normal_bass",   "Normal Bass",   40.0f);
                 p.choice  ("input",         "Input", { "Normal 1", "Normal 2", "Vibrato 1", "Vibrato 2" }, dsp::FendaLuxoCircuit::vibrato1);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_luxo_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaLuxoCircuit;

                 return { juce::ImageCache::getFromMemory (FendaLuxoAssets::enclosure_png, FendaLuxoAssets::enclosure_pngSize),
                          { { "normal_volume", at::normal_volume }, { "normal_treble", at::normal_treble }, { "normal_bass", at::normal_bass },
                            { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass },
                            { "reverb", at::reverb }, { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::skirt,
                          juce::ImageCache::getFromMemory (FendaLuxoAssets::switches_png, FendaLuxoAssets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "input", at::normal1Area, at::normal1Picture, Kind::button, { { "input", Circuit::normal1 } }, at::normal1Reach },
                            { "input", at::normal2Area, at::normal2Picture, Kind::button, { { "input", Circuit::normal2 } }, at::normal2Reach },
                            { "input", at::vibrato1Area, at::vibrato1Picture, Kind::button, { { "input", Circuit::vibrato1 } }, at::vibrato1Reach },
                            { "input", at::vibrato2Area, at::vibrato2Picture, Kind::button, { { "input", Circuit::vibrato2 } }, at::vibrato2Reach } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaLuxo> (state, slotAndID); },
             "SWEET CLEAN WITH REVERB, 22 W" };
}

dsp::FendaLuxoCircuit::Controls FendaLuxo::getControls() const
{
    // There is no Middle knob. A resistor is in its place.
    return { { knob (0), knob (1), 0.0, knob (2), knob (3), true }, knob (4), knob (5), getSpeaker(),
             { knob (6), knob (7), 0.0, knob (8), false }, juce::roundToInt (input.load()) };
}

int FendaLuxo::getSwitches() const
{
    return 4 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
