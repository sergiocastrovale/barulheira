#include "BancoV.h"
#include "BancoVAssets.h"
#include "BancoVLayout.h"

namespace barulheira
{
BancoV::BancoV (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain1", "master1", "presence1", "treble1", "middle1", "bass1", "reverb1", "depth1",
                                        "gain2", "master2", "presence2", "treble2", "middle2", "bass2", "reverb2", "depth2",
                                        "gain3", "master3", "presence3", "treble3", "middle3", "bass3", "reverb3", "depth3",
                                        "eq80", "eq240", "eq750", "eq2200", "eq6600" }),
      modes (threeOf ("mode")), voices (threeOf ("voice")), halves (threeOf ("half")), equalizers (threeOf ("eq")), curves (threeOf ("curve")),
      channel (raw ("channel")), triode (raw ("triode"))
{
}

BancoV::Three BancoV::threeOf (const juce::String& name) const
{
    return { &raw ((name + "1").toRawUTF8()), &raw ((name + "2").toRawUTF8()), &raw ((name + "3").toRawUTF8()) };
}

AmpType BancoV::type()
{
    return { "banco_v", "Banco V", juce::Colour (0xffd8cfae), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain1", "1 Gain", 50.0f);
                 p.percent ("master1", "1 Master", 60.0f);
                 p.percent ("presence1", "1 Presence", 45.0f);
                 p.percent ("treble1", "1 Treble", 55.0f);
                 p.percent ("middle1", "1 Mid", 50.0f);
                 p.percent ("bass1", "1 Bass", 40.0f);
                 p.percent ("reverb1", "1 Reverb", 20.0f);
                 p.percent ("depth1", "1 Preset Depth", 50.0f);
                 p.percent ("gain2", "2 Gain", 60.0f);
                 p.percent ("master2", "2 Master", 45.0f);
                 p.percent ("presence2", "2 Presence", 45.0f);
                 p.percent ("treble2", "2 Treble", 55.0f);
                 p.percent ("middle2", "2 Mid", 55.0f);
                 p.percent ("bass2", "2 Bass", 35.0f);
                 p.percent ("reverb2", "2 Reverb", 0.0f);
                 p.percent ("depth2", "2 Preset Depth", 50.0f);
                 p.percent ("gain3", "3 Gain", 60.0f);
                 p.percent ("master3", "3 Master", 45.0f);
                 p.percent ("presence3", "3 Presence", 40.0f);
                 p.percent ("treble3", "3 Treble", 70.0f);
                 p.percent ("middle3", "3 Mid", 40.0f);
                 p.percent ("bass3", "3 Bass", 25.0f);
                 p.percent ("reverb3", "3 Reverb", 0.0f);
                 p.percent ("depth3", "3 Preset Depth", 60.0f);
                 p.percent ("eq80", "80 Hz", 70.0f);
                 p.percent ("eq240", "240 Hz", 55.0f);
                 p.percent ("eq750", "750 Hz", 25.0f);
                 p.percent ("eq2200", "2200 Hz", 55.0f);
                 p.percent ("eq6600", "6600 Hz", 70.0f);
                 p.choice ("channel", "Channel", { "1", "2", "3" }, 2);
                 p.choice ("mode1", "1 Mode", { "Clean", "Fat", "Tweed" }, 0);
                 p.choice ("mode2", "2 Mode", { "Edge", "Crunch", "Mark I" }, 1);
                 p.choice ("mode3", "3 Mode", { "IIC+", "Mark IV", "Extreme" }, 1);
                 p.onOff ("voice1", "1 Bold", false);
                 p.onOff ("voice2", "2 Mark I Thick", false);
                 p.onOff ("voice3", "3 Bright", false);
                 p.onOff ("half1", "1 45 W", false);
                 p.onOff ("half2", "2 45 W", false);
                 p.onOff ("half3", "3 45 W", false);
                 p.onOff ("eq1", "1 Equalizer", false);
                 p.onOff ("eq2", "2 Equalizer", false);
                 p.onOff ("eq3", "3 Equalizer", true);
                 p.onOff ("curve1", "1 Preset Curve", true);
                 p.onOff ("curve2", "2 Preset Curve", true);
                 p.onOff ("curve3", "3 Preset Curve", false);
                 p.onOff ("triode", "3 Triode", false);
             },
             []() -> PedalLayout
             {
                 namespace at = banco_v_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { Artwork (BancoVAssets::getNamedResource, "enclosure.png"),
                          { { "gain1", at::gain1 }, { "master1", at::master1 }, { "presence1", at::presence1 }, { "treble1", at::treble1 }, { "middle1", at::middle1 }, { "bass1", at::bass1 },
                            { "gain2", at::gain2 }, { "master2", at::master2 }, { "presence2", at::presence2 }, { "treble2", at::treble2 }, { "middle2", at::middle2 }, { "bass2", at::bass2 },
                            { "gain3", at::gain3 }, { "master3", at::master3 }, { "presence3", at::presence3 }, { "treble3", at::treble3 }, { "middle3", at::middle3 }, { "bass3", at::bass3 },
                            { "depth1", at::depth1, {}, {}, 0, at::depth1Size }, { "depth2", at::depth2, {}, {}, 0, at::depth2Size }, { "depth3", at::depth3, {}, {}, 0, at::depth3Size },
                            { "reverb1", at::reverb, {}, "channel", 0 }, { "reverb2", at::reverb, {}, "channel", 1 }, { "reverb3", at::reverb, {}, "channel", 2 } },
                          {},
                          {},
                          {},
                          at::body,
                          { { "eq80", at::eq80, at::faderTravel }, { "eq240", at::eq240, at::faderTravel }, { "eq750", at::eq750, at::faderTravel },
                            { "eq2200", at::eq2200, at::faderTravel }, { "eq6600", at::eq6600, at::faderTravel } },
                          PedalLayout::KnobStyle::jet,
                          Artwork (BancoVAssets::getNamedResource, "switches.png"),
                          { { "mode1", at::mode1Area, at::mode1Picture }, { "eq1", at::eq1Area, at::eq1Picture }, { "half1", at::half1Area, at::half1Picture },
                            { "voice1", at::voice1Area, at::voice1Picture }, { "channel", at::channel1Area, at::channel1Picture, Kind::button, { { "channel", 0 } } },
                            { "mode2", at::mode2Area, at::mode2Picture }, { "eq2", at::eq2Area, at::eq2Picture }, { "half2", at::half2Area, at::half2Picture },
                            { "voice2", at::voice2Area, at::voice2Picture }, { "channel", at::channel2Area, at::channel2Picture, Kind::button, { { "channel", 1 } } },
                            { "mode3", at::mode3Area, at::mode3Picture }, { "eq3", at::eq3Area, at::eq3Picture }, { "half3", at::half3Area, at::half3Picture },
                            { "voice3", at::voice3Area, at::voice3Picture }, { "channel", at::channel3Area, at::channel3Picture, Kind::button, { { "channel", 2 } } },
                            { "curve1", at::curve1Area, at::curve1Picture }, { "curve2", at::curve2Area, at::curve2Picture }, { "curve3", at::curve3Area, at::curve3Picture },
                            { "triode", at::triodeArea, at::triodePicture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<BancoV> (state, slotAndID); },
             "THREE CHANNELS, NINE MODES, GRAPHIC EQ, 90 W" };
}

dsp::BancoVCircuit::Controls BancoV::getControls() const
{
    const auto isOn = [] (const Three& switches, size_t i) { return switches[i]->load() > 0.5f; };
    const auto of = [&] (size_t i) -> dsp::BancoVCircuit::Channel
    {
        const auto first = 8 * i;
        return { knob (first), knob (first + 1), knob (first + 2), knob (first + 3), knob (first + 4), knob (first + 5), knob (first + 6),
                 juce::roundToInt (modes[i]->load()), isOn (voices, i), isOn (halves, i), isOn (equalizers, i), isOn (curves, i), knob (first + 7) };
    };

    return { { of (0), of (1), of (2) }, juce::roundToInt (channel.load()), { knob (24), knob (25), knob (26), knob (27), knob (28) }, triode > 0.5f, getSpeaker() };
}

int BancoV::getSwitches() const
{
    auto all = 3 * getSpeakerChanges() + juce::roundToInt (channel.load());
    for (const auto* mode : modes)
        all = 3 * all + juce::roundToInt (mode->load());

    for (const auto* kind : { &voices, &halves, &equalizers, &curves })
        for (const auto* one : *kind)
            all = 2 * all + (*one > 0.5f ? 1 : 0);

    return 2 * all + (triode > 0.5f ? 1 : 0);
}
}
