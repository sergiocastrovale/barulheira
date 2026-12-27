#include "Medida3.h"
#include "Medida3Assets.h"
#include "Medida3Layout.h"

namespace barulheira
{
Medida3::Medida3 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "gain", "bass", "middle", "treble", "master", "power_presence" }),
      bright (raw ("bright"))
{
}

AmpType Medida3::type()
{
    return { "medida_3", juce::String::fromUTF8 ("Medida 3+"), juce::Colour (0xffd9b45a), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("gain", "Gain", 50.0f);
                 p.percent ("bass", "Bass", 50.0f);
                 p.percent ("middle", "Middle", 60.0f);
                 p.percent ("treble", "Treble", 50.0f);
                 p.percent ("master", "Master", 30.0f);
                 p.percent ("power_presence", "Power Amp Presence", 50.0f);
                 p.onOff ("bright", "Bright", false);
             },
             []() -> PedalLayout
             {
                 namespace at = medida_3_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (Medida3Assets::enclosure_png, Medida3Assets::enclosure_pngSize),
                          { { "gain", at::gain }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "master", at::master }, { "power_presence", at::power_presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::dial,
                          juce::ImageCache::getFromMemory (Medida3Assets::switches_png, Medida3Assets::switches_pngSize),
                          { { "bright", at::brightArea, at::brightPicture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Medida3> (state, slotAndID); },
             "SMOOTH LEAD IN A RACK, 90 W" };
}

dsp::Medida3Circuit::Controls Medida3::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), bright > 0.5f, getSpeaker() };
}

int Medida3::getSwitches() const          { return 2 * getSpeakerChanges() + (bright > 0.5f ? 1 : 0); }
}
