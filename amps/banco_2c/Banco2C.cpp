#include "Banco2C.h"
#include "Banco2CAssets.h"
#include "Banco2CLayout.h"

namespace barulheira
{
Banco2C::Banco2C (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "middle", "master", "lead_drive", "lead_master", "presence", "eq80", "eq240", "eq750", "eq2200", "eq6600" }),
      lead (raw ("lead")), bright (raw ("bright")), trebleShift (raw ("treble_shift")), bassShift (raw ("bass_shift")), deep (raw ("deep")),
      leadBright (raw ("lead_bright")), equalizer (raw ("equalizer"))
{
}

AmpType Banco2C::type()
{
    return { "banco_2c", "Banco 2C+", juce::Colour (0xff5f79d8), "evm12l_1x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",      "Volume",      70.0f);
                 p.percent ("treble",      "Treble",      70.0f);
                 p.percent ("bass",        "Bass",        25.0f);
                 p.percent ("middle",      "Middle",      40.0f);
                 p.percent ("master",      "Master",      40.0f);
                 p.percent ("lead_drive",  "Lead Drive",  60.0f);
                 p.percent ("lead_master", "Lead Master", 40.0f);
                 p.percent ("presence",    "Presence",    40.0f);
                 p.percent ("eq80",        "80 Hz",       75.0f);
                 p.percent ("eq240",       "240 Hz",      60.0f);
                 p.percent ("eq750",       "750 Hz",      20.0f);
                 p.percent ("eq2200",      "2200 Hz",     60.0f);
                 p.percent ("eq6600",      "6600 Hz",     70.0f);
                 p.onOff ("lead", "Lead", true);
                 p.onOff ("bright", "Bright", false);
                 p.onOff ("treble_shift", "Treble Shift", false);
                 p.onOff ("bass_shift", "Bass Shift", false);
                 p.onOff ("deep", "Deep", false);
                 p.onOff ("lead_bright", "Lead Bright", false);
                 p.onOff ("equalizer", "Equalizer", true);
             },
             []() -> PedalLayout
             {
                 namespace at = banco_2c_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (Banco2CAssets::enclosure_png, Banco2CAssets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass }, { "middle", at::middle }, { "master", at::master },
                            { "lead_drive", at::lead_drive }, { "lead_master", at::lead_master }, { "presence", at::presence } },
                          {},
                          {},
                          {},
                          at::body,
                          { { "eq80", at::eq80, at::faderTravel }, { "eq240", at::eq240, at::faderTravel }, { "eq750", at::eq750, at::faderTravel },
                            { "eq2200", at::eq2200, at::faderTravel }, { "eq6600", at::eq6600, at::faderTravel } },
                          PedalLayout::KnobStyle::dial,
                          juce::ImageCache::getFromMemory (Banco2CAssets::switches_png, Banco2CAssets::switches_pngSize),
                          { { "bright", at::brightArea, at::brightPicture }, { "treble_shift", at::treble_shiftArea, at::treble_shiftPicture },
                            { "bass_shift", at::bass_shiftArea, at::bass_shiftPicture }, { "deep", at::deepArea, at::deepPicture }, { "lead", at::leadArea, at::leadPicture },
                            { "lead_bright", at::lead_brightArea, at::lead_brightPicture }, { "equalizer", at::equalizerArea, at::equalizerPicture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Banco2C> (state, slotAndID); },
             "LEAD AMP WITH GRAPHIC EQ, 100 W" };
}

dsp::Banco2CCircuit::Controls Banco2C::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), { knob (8), knob (9), knob (10), knob (11), knob (12) },
             lead > 0.5f, bright > 0.5f, trebleShift > 0.5f, bassShift > 0.5f, deep > 0.5f, leadBright > 0.5f, equalizer > 0.5f, getSpeaker() };
}

int Banco2C::getSwitches() const
{
    auto bits = getSpeakerChanges();
    for (const auto* one : { &lead, &bright, &trebleShift, &bassShift, &deep, &leadBright, &equalizer })
        bits = 2 * bits + (*one > 0.5f ? 1 : 0);

    return bits;
}
}
