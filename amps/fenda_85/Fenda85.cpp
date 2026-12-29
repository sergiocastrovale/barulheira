#include "Fenda85.h"
#include "Fenda85Assets.h"
#include "Fenda85Layout.h"

namespace barulheira
{
Fenda85::Fenda85 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "middle", "bass", "reverb", "gain", "limiter", "presence", "drive_volume" }),
      overdrive (raw ("overdrive")), boost (raw ("boost")), input (raw ("input"))
{
}

AmpType Fenda85::type()
{
    return { "fenda_85", "Fenda 85", juce::Colour (0xffe5383b), "oxford_2x12",
             [] (ParameterList& p)
             {
                 p.onOff ("overdrive",    "Overdrive",    true);
                 p.percent ("volume",       "Volume",       50.0f);
                 p.percent ("treble",       "Treble",       50.0f);
                 p.percent ("middle",       "Mid",          50.0f);
                 p.percent ("bass",         "Bass",         50.0f);
                 p.percent ("reverb",       "Reverb",       0.0f);
                 p.percent ("gain",         "Gain",         50.0f);
                 p.onOff ("boost",        "Mid Boost",    false);
                 p.percent ("limiter",      "Limiter",      50.0f);
                 p.percent ("presence",     "Presence",     50.0f);
                 p.percent ("drive_volume", "Drive Volume", 50.0f);
                 p.choice  ("input",        "Input",        { "1", "2" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_85_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 PedalLayout layout { .enclosure = Artwork (Fenda85Assets::getNamedResource, "enclosure.png"),
                                      .knobs = { { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle }, { "bass", at::bass }, { "reverb", at::reverb },
                                                 { "gain", at::gain }, { "limiter", at::limiter }, { "presence", at::presence }, { "drive_volume", at::drive_volume } },
                                      .box = at::body,
                                      .knobStyle = PedalLayout::KnobStyle::ruby,
                                      .pictures = Artwork (Fenda85Assets::getNamedResource, "switches.png"),
                                      .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                                   { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                                   { "boost", at::boostArea, at::boostPicture },
                                                   { "overdrive", at::overdriveArea, at::overdrivePicture },
                                                   { "overdrive", at::overdrive_lampArea, at::overdrive_lampPicture, Kind::light } } };
                 layout.choices = { { "input", "Input" } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Fenda85> (state, slotAndID); },
             "TRANSISTOR COMBO, 65 W" };
}

dsp::Fenda85Circuit::Controls Fenda85::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), overdrive > 0.5f, boost > 0.5f, input > 0.5f, getSpeaker() };
}

int Fenda85::getSwitches() const
{
    return 8 * getSpeakerChanges() + (overdrive > 0.5f ? 4 : 0) + (boost > 0.5f ? 2 : 0) + (input > 0.5f ? 1 : 0);
}
}
