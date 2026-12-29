#include "BancoIII.h"
#include "BancoIIIAssets.h"
#include "BancoIIILayout.h"

namespace barulheira
{
BancoIII::BancoIII (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "bass", "middle", "master", "lead_drive", "lead_master", "reverb", "presence", "eq80", "eq240", "eq750",
                                        "eq2200", "eq6600" }),
      rhythmTwo (raw ("rhythm_two")), lead (raw ("lead")), bright (raw ("bright")), trebleShift (raw ("treble_shift")), bassShift (raw ("bass_shift")),
      deep (raw ("deep")), leadBright (raw ("lead_bright")), equalizer (raw ("equalizer")), fullPower (raw ("full_power"))
{
}

AmpType BancoIII::type()
{
    return { "banco_iii", "Banco III", juce::Colour (0xffd99a4e), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume", "Volume", 65.0f);
                 p.percent ("treble", "Treble", 65.0f);
                 p.percent ("bass", "Bass", 20.0f);
                 p.percent ("middle", "Middle", 45.0f);
                 p.percent ("master", "Master", 45.0f);
                 p.percent ("lead_drive", "Lead Drive", 60.0f);
                 p.percent ("lead_master", "Lead Master", 45.0f);
                 p.percent ("reverb", "Reverb", 0.0f);
                 p.percent ("presence", "Presence", 35.0f);
                 p.percent ("eq80", "80 Hz", 70.0f);
                 p.percent ("eq240", "240 Hz", 55.0f);
                 p.percent ("eq750", "750 Hz", 25.0f);
                 p.percent ("eq2200", "2200 Hz", 55.0f);
                 p.percent ("eq6600", "6600 Hz", 70.0f);
                 p.onOff ("rhythm_two", "Rhythm 2", false);
                 p.onOff ("lead", "Lead", true);
                 p.onOff ("bright", "Bright", false);
                 p.onOff ("treble_shift", "Treble Shift", false);
                 p.onOff ("bass_shift", "Bass Shift", false);
                 p.onOff ("deep", "Deep", false);
                 p.onOff ("lead_bright", "Lead Bright", false);
                 p.onOff ("equalizer", "Equalizer", true);
                 p.onOff ("full_power", "Full Power", true);
             },
             []() -> PedalLayout
             {
                 namespace at = banco_iii_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { Artwork (BancoIIIAssets::getNamedResource, "enclosure.png"),
                          { { "volume", at::volume }, { "treble", at::treble }, { "bass", at::bass }, { "middle", at::middle }, { "master", at::master },
                            { "lead_drive", at::lead_drive }, { "lead_master", at::lead_master }, { "reverb", at::reverb }, { "presence", at::presence } },
                          {},
                          {},
                          {},
                          at::body,
                          { { "eq80", at::eq80, at::faderTravel }, { "eq240", at::eq240, at::faderTravel }, { "eq750", at::eq750, at::faderTravel },
                            { "eq2200", at::eq2200, at::faderTravel }, { "eq6600", at::eq6600, at::faderTravel } },
                          PedalLayout::KnobStyle::dial,
                          Artwork (BancoIIIAssets::getNamedResource, "switches.png"),
                          { { "rhythm_two", at::rhythm_twoArea, at::rhythm_twoPicture }, { "lead", at::leadArea, at::leadPicture },
                            { "bright", at::brightArea, at::brightPicture }, { "treble_shift", at::treble_shiftArea, at::treble_shiftPicture },
                            { "bass_shift", at::bass_shiftArea, at::bass_shiftPicture }, { "deep", at::deepArea, at::deepPicture },
                            { "lead_bright", at::lead_brightArea, at::lead_brightPicture }, { "equalizer", at::equalizerArea, at::equalizerPicture },
                            { "full_power", at::full_powerArea, at::full_powerPicture }, { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                            { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<BancoIII> (state, slotAndID); },
             "TWO RHYTHM MODES, LEAD, GRAPHIC EQ, 85 W" };
}

dsp::BancoIIICircuit::Controls BancoIII::getControls() const
{
    const auto isOn = [] (const std::atomic<float>& s) { return s.load() > 0.5f; };

    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), { knob (9), knob (10), knob (11), knob (12), knob (13) },
             isOn (rhythmTwo), isOn (lead), isOn (bright), isOn (trebleShift), isOn (bassShift), isOn (deep), isOn (leadBright), isOn (equalizer), ! isOn (fullPower), getSpeaker() };
}

int BancoIII::getSwitches() const
{
    auto bits = getSpeakerChanges();
    for (const auto* one : { &rhythmTwo, &lead, &bright, &trebleShift, &bassShift, &deep, &leadBright, &equalizer, &fullPower })
        bits = 2 * bits + (*one > 0.5f ? 1 : 0);

    return bits;
}
}
