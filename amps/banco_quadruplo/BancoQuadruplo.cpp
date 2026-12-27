#include "BancoQuadruplo.h"
#include "BancoQuadruploAssets.h"
#include "BancoQuadruploLayout.h"

namespace barulheira
{
BancoQuadruplo::BancoQuadruplo (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "treble1", "bass1", "middle1", "master1", "lead_drive1", "lead_master1", "eq80_1", "eq240_1", "eq750_1", "eq2200_1", "eq6600_1",
                                        "volume2", "treble2", "bass2", "middle2", "master2", "lead_drive2", "lead_master2", "eq80_2", "eq240_2", "eq750_2", "eq2200_2", "eq6600_2",
                                        "reverb", "output", "presence" }),
      switches { switchesOf ("1"), switchesOf ("2") }, mode (raw ("mode"))
{
}

BancoQuadruplo::Switches BancoQuadruplo::switchesOf (const juce::String& channel)
{
    const auto of = [&] (const char* control) -> const std::atomic<float>& { return raw ((control + channel).toRawUTF8()); };
    return { of ("bright"), of ("treble_shift"), of ("bass_shift"), of ("deep"), of ("lead_bright"), of ("equalizer") };
}

AmpType BancoQuadruplo::type()
{
    return { "banco_quadruplo", juce::String::fromUTF8 ("Banco Qu\xc3\xa1" "druplo"), juce::Colour (0xffc9b36a), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume1", "Volume 1", 67.0f);
                 p.percent ("treble1", "Treble 1", 60.0f);
                 p.percent ("bass1", "Bass 1", 30.0f);
                 p.percent ("middle1", "Middle 1", 50.0f);
                 p.percent ("master1", "Master 1", 50.0f);
                 p.percent ("lead_drive1", "Lead Drive 1", 60.0f);
                 p.percent ("lead_master1", "Lead Master 1", 30.0f);
                 p.percent ("eq80_1", "80 Hz 1", 75.0f);
                 p.percent ("eq240_1", "240 Hz 1", 60.0f);
                 p.percent ("eq750_1", "750 Hz 1", 25.0f);
                 p.percent ("eq2200_1", "2200 Hz 1", 60.0f);
                 p.percent ("eq6600_1", "6600 Hz 1", 75.0f);
                 p.percent ("volume2", "Volume 2", 80.0f);
                 p.percent ("treble2", "Treble 2", 75.0f);
                 p.percent ("bass2", "Bass 2", 45.0f);
                 p.percent ("middle2", "Middle 2", 40.0f);
                 p.percent ("master2", "Master 2", 40.0f);
                 p.percent ("lead_drive2", "Lead Drive 2", 45.0f);
                 p.percent ("lead_master2", "Lead Master 2", 30.0f);
                 p.percent ("eq80_2", "80 Hz 2", 75.0f);
                 p.percent ("eq240_2", "240 Hz 2", 60.0f);
                 p.percent ("eq750_2", "750 Hz 2", 25.0f);
                 p.percent ("eq2200_2", "2200 Hz 2", 60.0f);
                 p.percent ("eq6600_2", "6600 Hz 2", 75.0f);
                 p.percent ("reverb", "Reverb", 20.0f);
                 p.percent ("output", "Output", 30.0f);
                 p.percent ("presence", "Presence", 45.0f);
                 p.choice ("mode", "Mode", { "Rhythm 1", "Rhythm 2", "Lead 1", "Lead 2" }, 1);
                 p.onOff ("bright1", "Bright 1", true);
                 p.onOff ("treble_shift1", "Treble Shift 1", false);
                 p.onOff ("bass_shift1", "Bass Shift 1", false);
                 p.onOff ("deep1", "Deep 1", true);
                 p.onOff ("lead_bright1", "Lead Bright 1", false);
                 p.choice ("equalizer1", "Equalizer 1", { "Rhythm", "Off", "Lead" }, 2);
                 p.onOff ("bright2", "Bright 2", false);
                 p.onOff ("treble_shift2", "Treble Shift 2", false);
                 p.onOff ("bass_shift2", "Bass Shift 2", false);
                 p.onOff ("deep2", "Deep 2", true);
                 p.onOff ("lead_bright2", "Lead Bright 2", false);
                 p.choice ("equalizer2", "Equalizer 2", { "Rhythm", "Off", "Lead" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = banco_quadruplo_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (BancoQuadruploAssets::enclosure_png, BancoQuadruploAssets::enclosure_pngSize),
                          { { "volume1", at::volume1 }, { "treble1", at::treble1 }, { "bass1", at::bass1 }, { "middle1", at::middle1 }, { "master1", at::master1 },
                            { "lead_drive1", at::lead_drive1 }, { "lead_master1", at::lead_master1 }, { "volume2", at::volume2 }, { "treble2", at::treble2 }, { "bass2", at::bass2 },
                            { "middle2", at::middle2 }, { "master2", at::master2 }, { "lead_drive2", at::lead_drive2 }, { "lead_master2", at::lead_master2 }, { "reverb", at::reverb, {}, {}, 0, at::reverbSize },
                            { "output", at::output, {}, {}, 0, at::outputSize }, { "presence", at::presence, {}, {}, 0, at::presenceSize } },
                          {},
                          {},
                          {},
                          at::body,
                          { { "eq80_1", at::eq80_1, at::faderTravel }, { "eq240_1", at::eq240_1, at::faderTravel }, { "eq750_1", at::eq750_1, at::faderTravel }, { "eq2200_1", at::eq2200_1, at::faderTravel },
                            { "eq6600_1", at::eq6600_1, at::faderTravel }, { "eq80_2", at::eq80_2, at::faderTravel }, { "eq240_2", at::eq240_2, at::faderTravel }, { "eq750_2", at::eq750_2, at::faderTravel },
                            { "eq2200_2", at::eq2200_2, at::faderTravel }, { "eq6600_2", at::eq6600_2, at::faderTravel } },
                          PedalLayout::KnobStyle::dial,
                          juce::ImageCache::getFromMemory (BancoQuadruploAssets::switches_png, BancoQuadruploAssets::switches_pngSize),
                          { { "bright1", at::bright1Area, at::bright1Picture }, { "treble_shift1", at::treble_shift1Area, at::treble_shift1Picture }, { "bass_shift1", at::bass_shift1Area, at::bass_shift1Picture },
                            { "deep1", at::deep1Area, at::deep1Picture }, { "lead_bright1", at::lead_bright1Area, at::lead_bright1Picture }, { "equalizer1", at::equalizer1Area, at::equalizer1Picture },
                            { "bright2", at::bright2Area, at::bright2Picture }, { "treble_shift2", at::treble_shift2Area, at::treble_shift2Picture }, { "bass_shift2", at::bass_shift2Area, at::bass_shift2Picture },
                            { "deep2", at::deep2Area, at::deep2Picture }, { "lead_bright2", at::lead_bright2Area, at::lead_bright2Picture }, { "equalizer2", at::equalizer2Area, at::equalizer2Picture },
                            { "mode", at::mode1Area, at::mode1Picture, Kind::button, { { "mode", 0 } } },
                            { "mode", at::mode2Area, at::mode2Picture, Kind::button, { { "mode", 1 } } },
                            { "mode", at::mode3Area, at::mode3Picture, Kind::button, { { "mode", 2 } } },
                            { "mode", at::mode4Area, at::mode4Picture, Kind::button, { { "mode", 3 } } },
                            { "equalizer1", at::eq_lamp1Area, at::eq_lamp1Picture, Kind::light, { { "equalizer1", 0 }, { "mode", 0 } } },
                            { "equalizer1", at::eq_lamp1Area, at::eq_lamp1Picture, Kind::light, { { "equalizer1", 2 }, { "mode", 2 } } },
                            { "equalizer2", at::eq_lamp2Area, at::eq_lamp2Picture, Kind::light, { { "equalizer2", 0 }, { "mode", 1 } } },
                            { "equalizer2", at::eq_lamp2Area, at::eq_lamp2Picture, Kind::light, { { "equalizer2", 2 }, { "mode", 3 } } },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<BancoQuadruplo> (state, slotAndID); },
             "FOUR SOUNDS IN A RACK, 90 W" };
}

dsp::BancoQuadruploCircuit::Controls BancoQuadruplo::getControls() const
{
    const auto channel = [this] (size_t i) -> dsp::BancoQuadruploCircuit::Channel
    {
        const auto k = 12 * i;
        const auto& s = switches[i];
        return { knob (k), knob (k + 1), knob (k + 2), knob (k + 3), knob (k + 4), knob (k + 5), knob (k + 6), { knob (k + 7), knob (k + 8), knob (k + 9), knob (k + 10), knob (k + 11) },
                 s.bright > 0.5f, s.trebleShift > 0.5f, s.bassShift > 0.5f, s.deep > 0.5f, s.leadBright > 0.5f, juce::roundToInt (s.equalizer.load()) };
    };

    return { { channel (0), channel (1) }, juce::roundToInt (mode.load()), knob (24), knob (25), knob (26), getSpeaker() };
}

int BancoQuadruplo::getSwitches() const
{
    auto bits = 4 * getSpeakerChanges() + juce::roundToInt (mode.load());
    for (const auto& s : switches)
    {
        for (const auto* one : { &s.bright, &s.trebleShift, &s.bassShift, &s.deep, &s.leadBright })
            bits = 2 * bits + (*one > 0.5f ? 1 : 0);

        bits = 3 * bits + juce::roundToInt (s.equalizer.load());
    }

    return bits;
}
}
