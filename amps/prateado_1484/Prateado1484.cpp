#include "Prateado1484.h"
#include "Prateado1484Assets.h"
#include "Prateado1484Layout.h"

namespace barulheira
{
Prateado1484::Prateado1484 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "bass1", "treble1", "volume2", "bass2", "treble2", "reverb", "speed", "strength" }), input (raw ("input"))
{
}

AmpType Prateado1484::type()
{
    return { "prateado_1484", "Prateado 1484", juce::Colour (0xffb9bcc0), "oxford_2x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume1",  "Volume 1", 40.0f);
                 p.percent ("bass1",    "Bass 1",   40.0f);
                 p.percent ("treble1",  "Treble 1", 60.0f);
                 p.percent ("volume2",  "Volume 2", 40.0f);
                 p.percent ("bass2",    "Bass 2",   40.0f);
                 p.percent ("treble2",  "Treble 2", 60.0f);
                 p.percent ("reverb",   "Reverb",   20.0f);
                 p.percent ("strength", "Strength", 0.0f);
                 p.percent ("speed",    "Speed",    50.0f);
                 p.choice  ("input",    "Input", { "Channel 1", "Channel 2" }, 1);
             },
             []() -> PedalLayout
             {
                 namespace at = prateado_1484_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { .enclosure = Artwork (Prateado1484Assets::getNamedResource, "enclosure.png"),
                          .knobs = { { "volume1", at::volume1 }, { "bass1", at::bass1 }, { "treble1", at::treble1 },
                                     { "volume2", at::volume2 }, { "bass2", at::bass2 }, { "treble2", at::treble2 },
                                     { "reverb", at::reverb }, { "strength", at::strength }, { "speed", at::speed } },
                          .box = at::body,
                          .knobStyle = PedalLayout::KnobStyle::silver,
                          .pictures = Artwork (Prateado1484Assets::getNamedResource, "switches.png"),
                          .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                       { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                       { "input", at::oneArea, at::onePicture, Kind::button, { { "input", 0 } }, at::oneReach },
                                       { "input", at::twoArea, at::twoPicture, Kind::button, { { "input", 1 } }, at::twoReach } },
                          .knobSize = at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Prateado1484> (state, slotAndID); },
             "TUBE HEAD WITH REVERB AND TREMOLO" };
}

dsp::Prateado1484Circuit::Controls Prateado1484::getControls() const
{
    return { { knob (0), knob (1), knob (2) }, { knob (3), knob (4), knob (5) }, knob (6), knob (7), knob (8), input > 0.5f, getSpeaker() };
}

int Prateado1484::getSwitches() const
{
    return 2 * getSpeakerChanges() + (input > 0.5f ? 1 : 0);
}
}
