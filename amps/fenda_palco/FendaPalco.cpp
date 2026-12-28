#include "FendaPalco.h"
#include "FendaPalcoAssets.h"
#include "FendaPalcoLayout.h"

namespace barulheira
{
FendaPalco::FendaPalco (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "middle", "bass", "speed", "intensity", "normal_volume", "normal_treble", "normal_bass" }),
      bright (raw ("bright")), normalBright (raw ("normal_bright")), input (raw ("input"))
{
}

AmpType FendaPalco::type()
{
    return { "fenda_palco", "Fenda Palco", juce::Colour (0xff8f9aa6), "b15_1x15",
             [] (ParameterList& p)
             {
                 p.percent ("volume",        "Volume",        45.0f);
                 p.percent ("treble",        "Treble",        60.0f);
                 p.percent ("middle",        "Middle",        50.0f);
                 p.percent ("bass",          "Bass",          40.0f);
                 p.percent ("speed",         "Speed",         45.0f);
                 p.percent ("intensity",     "Intensity",     0.0f);
                 p.onOff   ("bright",        "Bright",        false);
                 p.percent ("normal_volume", "Normal Volume", 45.0f);
                 p.percent ("normal_treble", "Normal Treble", 60.0f);
                 p.percent ("normal_bass",   "Normal Bass",   40.0f);
                 p.onOff   ("normal_bright", "Normal Bright", false);
                 p.choice  ("input",         "Input", { "Normal 1", "Normal 2", "Vibrato 1", "Vibrato 2" }, dsp::FendaPalcoCircuit::vibrato1);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_palco_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaPalcoCircuit;

                 return { juce::ImageCache::getFromMemory (FendaPalcoAssets::enclosure_png, FendaPalcoAssets::enclosure_pngSize),
                          { { "normal_volume", at::normal_volume }, { "normal_treble", at::normal_treble }, { "normal_bass", at::normal_bass },
                            { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle }, { "bass", at::bass },
                            { "speed", at::speed }, { "intensity", at::intensity } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::skirt,
                          juce::ImageCache::getFromMemory (FendaPalcoAssets::switches_png, FendaPalcoAssets::switches_pngSize),
                          { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { "normal_bright", at::normal_brightArea, at::normal_brightPicture },
                            { "bright", at::brightArea, at::brightPicture },
                            { "input", at::normal1Area, at::normal1Picture, Kind::button, { { "input", Circuit::normal1 } }, at::normal1Reach },
                            { "input", at::normal2Area, at::normal2Picture, Kind::button, { { "input", Circuit::normal2 } }, at::normal2Reach },
                            { "input", at::vibrato1Area, at::vibrato1Picture, Kind::button, { { "input", Circuit::vibrato1 } }, at::vibrato1Reach },
                            { "input", at::vibrato2Area, at::vibrato2Picture, Kind::button, { { "input", Circuit::vibrato2 } }, at::vibrato2Reach } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaPalco> (state, slotAndID); },
             "LOUD CLEAN HEAD WITH TREMOLO, 85 W" };
}

dsp::FendaPalcoCircuit::Controls FendaPalco::getControls() const
{
    // The Normal channel has no Middle knob. A resistor is in its place.
    return { { knob (0), knob (1), knob (2), knob (3), bright > 0.5f }, { knob (6), knob (7), 0.0, knob (8), normalBright > 0.5f },
             knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int FendaPalco::getSwitches() const
{
    return 16 * getSpeakerChanges() + (bright > 0.5f ? 8 : 0) + (normalBright > 0.5f ? 4 : 0) + juce::roundToInt (input.load());
}
}
