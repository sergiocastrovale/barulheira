#include "AmparoB15.h"
#include "AmparoB15Assets.h"
#include "AmparoB15Layout.h"

namespace barulheira
{
AmparoB15::AmparoB15 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "treble1", "bass1", "volume2", "treble2", "bass2" }), input (raw ("input"))
{
}

AmpType AmparoB15::type()
{
    return { "amparo_b15", "Amparo B-15", juce::Colour (0xff3f5f8f), "b15_1x15",
             [] (ParameterList& p)
             {
                 p.percent ("volume1", "Volume 1", 40.0f);
                 p.percent ("treble1", "Treble 1", 50.0f);
                 p.percent ("bass1",   "Bass 1",   50.0f);
                 p.percent ("volume2", "Volume 2", 40.0f);
                 p.percent ("treble2", "Treble 2", 50.0f);
                 p.percent ("bass2",   "Bass 2",   50.0f);
                 p.choice  ("input",   "Input", { "Guitar", "Bass", "Instrument" }, 1);
             },
             []() -> PedalLayout
             {
                 namespace at = amparo_b15_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::AmparoB15Circuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (AmparoB15Assets::enclosure_png, AmparoB15Assets::enclosure_pngSize),
                                      { { "volume1", at::volume1 }, { "treble1", at::treble1 }, { "bass1", at::bass1 },
                                        { "volume2", at::volume2 }, { "treble2", at::treble2 }, { "bass2", at::bass2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::fin,
                                      juce::ImageCache::getFromMemory (AmparoB15Assets::switches_png, AmparoB15Assets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::guitarArea, at::guitarPicture, Kind::button, { { "input", Circuit::Input::guitar } }, at::guitarReach },
                                        { "input", at::bassArea, at::bassPicture, Kind::button, { { "input", Circuit::Input::bass } }, at::bassReach },
                                        { "input", at::instrumentArea, at::instrumentPicture, Kind::button, { { "input", Circuit::Input::instrument } }, at::instrumentReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<AmparoB15> (state, slotAndID); },
             "WARM ROUND STUDIO BASS, 25 W" };
}

dsp::AmparoB15Circuit::Controls AmparoB15::getControls() const
{
    return { { { { knob (0), knob (1), knob (2) }, { knob (3), knob (4), knob (5) } } }, juce::roundToInt (input.load()), getSpeaker() };
}

int AmparoB15::getSwitches() const
{
    return 4 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
