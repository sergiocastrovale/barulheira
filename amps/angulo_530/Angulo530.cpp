#include "Angulo530.h"
#include "Angulo530Assets.h"
#include "Angulo530Layout.h"

namespace barulheira
{
Angulo530::Angulo530 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "clean_gain", "clean_bass", "clean_middle", "clean_treble", "clean_volume", "lead_gain", "lead_bass", "lead_middle", "lead_treble", "lead_volume",
                                        "post_treble", "output", "power_presence" }),
      bright (raw ("bright")), sound (raw ("sound"))
{
}

AmpType Angulo530::type()
{
    return { "angulo_530", juce::String::fromUTF8 ("\xc3\x82ngulo 530"), juce::Colour (0xffd9b45a), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("clean_gain", "Clean Gain", 45.0f);
                 p.percent ("clean_bass", "Clean Bass", 50.0f);
                 p.percent ("clean_middle", "Clean Middle", 50.0f);
                 p.percent ("clean_treble", "Clean Treble", 55.0f);
                 p.percent ("clean_volume", "Clean Volume", 50.0f);
                 p.percent ("lead_gain", "Lead Gain", 50.0f);
                 p.percent ("lead_bass", "Lead Bass", 45.0f);
                 p.percent ("lead_middle", "Lead Middle", 50.0f);
                 p.percent ("lead_treble", "Lead Treble", 55.0f);
                 p.percent ("post_treble", "Post Treble", 60.0f);
                 p.percent ("lead_volume", "Lead Volume", 40.0f);
                 p.percent ("output", "Output", 20.0f);
                 p.percent ("power_presence", "Power Amp Presence", 50.0f);
                 p.onOff ("bright", "Bright", false);
                 p.choice ("sound", "Sound", { "Clean", "Crunch", "Low Lead", "High Lead" }, 3);
             },
             []() -> PedalLayout
             {
                 namespace at = angulo_530_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (Angulo530Assets::enclosure_png, Angulo530Assets::enclosure_pngSize),
                          { { "clean_gain", at::clean_gain }, { "clean_bass", at::clean_bass }, { "clean_middle", at::clean_middle }, { "clean_treble", at::clean_treble }, { "clean_volume", at::clean_volume },
                            { "lead_gain", at::lead_gain }, { "lead_bass", at::lead_bass }, { "lead_middle", at::lead_middle }, { "lead_treble", at::lead_treble }, { "post_treble", at::post_treble },
                            { "lead_volume", at::lead_volume }, { "output", at::output }, { "power_presence", at::power_presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::dial,
                          juce::ImageCache::getFromMemory (Angulo530Assets::switches_png, Angulo530Assets::switches_pngSize),
                          { { "bright", at::brightArea, at::brightPicture },
                            { "sound", at::sound1Area, at::sound1Picture, Kind::button, { { "sound", 0 } } },
                            { "sound", at::sound2Area, at::sound2Picture, Kind::button, { { "sound", 1 } } },
                            { "sound", at::sound3Area, at::sound3Picture, Kind::button, { { "sound", 2 } } },
                            { "sound", at::sound4Area, at::sound4Picture, Kind::button, { { "sound", 3 } } },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Angulo530> (state, slotAndID); },
             "GERMAN HIGH GAIN IN A RACK, 90 W" };
}

dsp::Angulo530Circuit::Controls Angulo530::getControls() const
{
    const auto channel = [this] (size_t i) -> dsp::Angulo530Circuit::Controls::Channel { return { knob (i), knob (i + 1), knob (i + 2), knob (i + 3), knob (i + 4) }; };
    return { channel (0), channel (5), knob (10), knob (11), knob (12), juce::roundToInt (sound.load()), bright > 0.5f, getSpeaker() };
}

int Angulo530::getSwitches() const          { return 8 * getSpeakerChanges() + 2 * juce::roundToInt (sound.load()) + (bright > 0.5f ? 1 : 0); }
}
