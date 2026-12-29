#include "Supremo6424.h"
#include "Supremo6424Assets.h"
#include "Supremo6424Layout.h"

namespace barulheira
{
Supremo6424::Supremo6424 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "tone1", "volume2", "tone2", "speed", "intensity" }), input (raw ("input"))
{
}

AmpType Supremo6424::type()
{
    return { "supremo_6424", "Supremo 6424", juce::Colour (0xff6f8fb4), "p12r_1x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume1",   "Volume 1",  60.0f);
                 p.percent ("tone1",     "Tone 1",    70.0f);
                 p.percent ("volume2",   "Volume 2",  60.0f);
                 p.percent ("tone2",     "Tone 2",    70.0f);
                 p.percent ("speed",     "Speed",     50.0f);
                 p.percent ("intensity", "Intensity", 0.0f);
                 p.choice  ("input",     "Input", { "Channel 1 Treble", "Channel 1 Bass", "Channel 2 Treble", "Channel 2 Bass" }, 3);
             },
             []() -> PedalLayout
             {
                 namespace at = supremo_6424_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { .enclosure = Artwork (Supremo6424Assets::getNamedResource, "enclosure.png"),
                          .knobs = { { "volume1", at::volume1 }, { "tone1", at::tone1 }, { "volume2", at::volume2 }, { "tone2", at::tone2 },
                                     { "speed", at::speed }, { "intensity", at::intensity } },
                          .box = at::body,
                          .knobStyle = PedalLayout::KnobStyle::ribbed,
                          .pictures = Artwork (Supremo6424Assets::getNamedResource, "switches.png"),
                          .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                       { PedalLayout::powerControl, at::pilotArea, at::pilotPicture, Kind::light },
                                       { "input", at::treble1Area, at::treble1Picture, Kind::button, { { "input", 0 } }, at::treble1Reach },
                                       { "input", at::bass1Area, at::bass1Picture, Kind::button, { { "input", 1 } }, at::bass1Reach },
                                       { "input", at::treble2Area, at::treble2Picture, Kind::button, { { "input", 2 } }, at::treble2Reach },
                                       { "input", at::bass2Area, at::bass2Picture, Kind::button, { { "input", 3 } }, at::bass2Reach } },
                          .knobSize = at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Supremo6424> (state, slotAndID); },
             "TUBE COMBO WITH TREMOLO" };
}

dsp::Supremo6424Circuit::Controls Supremo6424::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), juce::roundToInt (input.load()), getSpeaker() };
}

int Supremo6424::getSwitches() const
{
    return 4 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
