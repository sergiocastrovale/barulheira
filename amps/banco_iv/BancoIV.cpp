#include "BancoIV.h"
#include "BancoIVAssets.h"
#include "BancoIVLayout.h"

namespace barulheira
{
BancoIV::BancoIV (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "treble1", "presence1", "master1", "gain2", "treble2", "presence2", "master2", "lead_gain", "lead_treble", "presence3",
                                        "master3", "bass", "middle", "lead_bass", "lead_middle", "lead_drive", "level", "reverb", "eq80", "eq240", "eq750", "eq2200",
                                        "eq6600" }),
      mode (raw ("mode")), bright1 (raw ("bright1")), fat2 (raw ("fat2")), shift2 (raw ("shift2")), leadFat (raw ("lead_fat")), leadBright (raw ("lead_bright")),
      shift3 (raw ("shift3")), midGain (raw ("mid_gain")), equalizer (raw ("equalizer")), pentode (raw ("pentode")), classA (raw ("class_a"))
{
}

AmpType BancoIV::type()
{
    return { "banco_iv", "Banco IV", juce::Colour (0xffe6e7e7), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain1", "R1 Gain", 55.0f);
                 p.percent ("treble1", "R1 Treble", 50.0f);
                 p.percent ("presence1", "R1 Presence", 40.0f);
                 p.percent ("master1", "R1 Master", 55.0f);
                 p.percent ("gain2", "R2 Gain", 75.0f);
                 p.percent ("treble2", "R2 Treble", 65.0f);
                 p.percent ("presence2", "R2 Presence", 40.0f);
                 p.percent ("master2", "R2 Master", 45.0f);
                 p.percent ("lead_gain", "Lead Gain", 70.0f);
                 p.percent ("lead_treble", "Lead Treble", 65.0f);
                 p.percent ("presence3", "Lead Presence", 35.0f);
                 p.percent ("master3", "Lead Master", 45.0f);
                 p.percent ("bass", "R1+R2 Bass", 30.0f);
                 p.percent ("middle", "R1+R2 Mid", 60.0f);
                 p.percent ("lead_bass", "Lead Bass", 25.0f);
                 p.percent ("lead_middle", "Lead Mid", 50.0f);
                 p.percent ("lead_drive", "Lead Drive", 60.0f);
                 p.percent ("level", "Output Level", 50.0f);
                 p.percent ("reverb", "Reverb", 0.0f);
                 p.percent ("eq80", "80 Hz", 70.0f);
                 p.percent ("eq240", "240 Hz", 55.0f);
                 p.percent ("eq750", "750 Hz", 25.0f);
                 p.percent ("eq2200", "2200 Hz", 55.0f);
                 p.percent ("eq6600", "6600 Hz", 70.0f);
                 p.choice ("mode", "Mode", { "Rhythm 1", "Rhythm 2", "Lead" }, 2);
                 p.onOff ("bright1", "R1 Bright", false);
                 p.onOff ("fat2", "R2 Fat", true);
                 p.onOff ("shift2", "R2 Presence Shift", false);
                 p.onOff ("lead_fat", "Lead Fat", true);
                 p.onOff ("lead_bright", "Lead Bright", true);
                 p.onOff ("shift3", "Lead Presence Shift", false);
                 p.onOff ("mid_gain", "Mid Gain", false);
                 p.onOff ("equalizer", "Equalizer", true);
                 p.onOff ("pentode", "Pentode", false);
                 p.onOff ("class_a", "Class A", false);
             },
             []() -> PedalLayout
             {
                 namespace at = banco_iv_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { Artwork (BancoIVAssets::getNamedResource, "enclosure.png"),
                          { { "gain1", at::gain1 }, { "treble1", at::treble1 }, { "presence1", at::presence1 }, { "master1", at::master1 }, { "gain2", at::gain2 },
                            { "treble2", at::treble2 }, { "presence2", at::presence2 }, { "master2", at::master2 }, { "lead_gain", at::lead_gain },
                            { "lead_treble", at::lead_treble }, { "presence3", at::presence3 }, { "master3", at::master3 }, { "bass", at::bass }, { "middle", at::middle },
                            { "lead_bass", at::lead_bass }, { "lead_middle", at::lead_middle }, { "lead_drive", at::lead_drive },
                            { "level", at::level, {}, {}, 0, at::levelSize / at::knobSize }, { "reverb", at::reverb } },
                          {},
                          {},
                          {},
                          at::body,
                          { { "eq80", at::eq80, at::faderTravel }, { "eq240", at::eq240, at::faderTravel }, { "eq750", at::eq750, at::faderTravel },
                            { "eq2200", at::eq2200, at::faderTravel }, { "eq6600", at::eq6600, at::faderTravel } },
                          PedalLayout::KnobStyle::dial,
                          Artwork (BancoIVAssets::getNamedResource, "switches.png"),
                          { { "bright1", at::bright1Area, at::bright1Picture }, { "fat2", at::fat2Area, at::fat2Picture },
                            { "shift2", at::shift2Area, at::shift2Picture }, { "lead_fat", at::lead_fatArea, at::lead_fatPicture },
                            { "lead_bright", at::lead_brightArea, at::lead_brightPicture }, { "shift3", at::shift3Area, at::shift3Picture },
                            { "mid_gain", at::mid_gainArea, at::mid_gainPicture }, { "equalizer", at::equalizerArea, at::equalizerPicture },
                            { "pentode", at::pentodeArea, at::pentodePicture }, { "class_a", at::class_aArea, at::class_aPicture },
                            { "mode", at::mode1Area, at::mode1Picture, Kind::button, { { "mode", 0 } } },
                            { "mode", at::mode2Area, at::mode2Picture, Kind::button, { { "mode", 1 } } },
                            { "mode", at::mode3Area, at::mode3Picture, Kind::button, { { "mode", 2 } } }, { PedalLayout::powerControl, at::powerArea, at::powerPicture } },
                          at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<BancoIV> (state, slotAndID); },
             "TWO RHYTHM MODES, LEAD, GRAPHIC EQ, 85 W" };
}

dsp::BancoIVCircuit::Controls BancoIV::getControls() const
{
    const auto isOn = [] (const std::atomic<float>& s) { return s.load() > 0.5f; };
    const auto of = [&] (size_t first) -> dsp::BancoIVCircuit::Channel { return { knob (first), knob (first + 1), knob (first + 2), knob (first + 3) }; };

    return { { of (0), of (4), of (8) }, knob (12), knob (13), knob (14), knob (15), knob (16), knob (17), knob (18),
             { knob (19), knob (20), knob (21), knob (22), knob (23) }, juce::roundToInt (mode.load()),
             isOn (bright1), isOn (fat2), isOn (shift2), isOn (leadFat), isOn (leadBright), isOn (shift3), isOn (midGain), isOn (equalizer), ! isOn (pentode), isOn (classA),
             getSpeaker() };
}

int BancoIV::getSwitches() const
{
    auto all = 3 * getSpeakerChanges() + juce::roundToInt (mode.load());
    for (const auto* one : { &bright1, &fat2, &shift2, &leadFat, &leadBright, &shift3, &midGain, &equalizer, &pentode, &classA })
        all = 2 * all + (*one > 0.5f ? 1 : 0);

    return all;
}
}
