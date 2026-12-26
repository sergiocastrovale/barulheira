#include "AmparoSVT.h"
#include "AmparoSVTAssets.h"
#include "AmparoSVTLayout.h"

namespace barulheira
{
AmparoSVT::AmparoSVT (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume1", "treble1", "middle", "bass1", "volume2", "treble2", "bass2" }),
      input (raw ("input")), ultraHigh1 (raw ("ultra_high1")), ultraLow1 (raw ("ultra_low1")), frequency (raw ("frequency")),
      ultraHigh2 (raw ("ultra_high2")), ultraLow2 (raw ("ultra_low2"))
{
}

AmpType AmparoSVT::type()
{
    return { "amparo_svt", "Amparo SVT", juce::Colour (0xff9a9c9e), "b15_1x15",
             [] (ParameterList& p)
             {
                 p.percent ("volume1", "Volume 1",  10.0f);
                 p.percent ("treble1", "Treble 1",  50.0f);
                 p.percent ("middle",  "Midrange",  50.0f);
                 p.percent ("bass1",   "Bass 1",    50.0f);
                 p.percent ("volume2", "Volume 2",  10.0f);
                 p.percent ("treble2", "Treble 2",  50.0f);
                 p.percent ("bass2",   "Bass 2",    50.0f);
                 p.choice  ("input",   "Input", { "1 Bright", "1 Normal", "2 Bright", "2 Normal", "1 and 2" }, 1);
                 p.onOff   ("ultra_high1", "Ultra Hi 1", false);
                 p.choice  ("frequency",   "Midrange Frequency", { "220 Hz", "800 Hz", "3000 Hz" }, 1);
                 p.choice  ("ultra_low1",  "Ultra Lo 1", { "-", "0", "+" }, 1);
                 p.onOff   ("ultra_high2", "Ultra Hi 2", false);
                 p.onOff   ("ultra_low2",  "Ultra Lo 2", false);
             },
             []() -> PedalLayout
             {
                 namespace at = amparo_svt_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::AmparoSVTCircuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (AmparoSVTAssets::enclosure_png, AmparoSVTAssets::enclosure_pngSize),
                                      { { "volume1", at::volume1 }, { "treble1", at::treble1 }, { "middle", at::middle }, { "bass1", at::bass1 },
                                        { "volume2", at::volume2 }, { "treble2", at::treble2 }, { "bass2", at::bass2 } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::ridge,
                                      juce::ImageCache::getFromMemory (AmparoSVTAssets::switches_png, AmparoSVTAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "ultra_high1", at::ultra_high1Area, at::ultra_high1Picture, Kind::button, {}, at::ultra_high1Reach },
                                        { "frequency", at::frequencyArea, at::frequencyPicture, Kind::button, {}, at::frequencyReach },
                                        { "ultra_low1", at::ultra_low1Area, at::ultra_low1Picture, Kind::button, {}, at::ultra_low1Reach },
                                        { "ultra_high2", at::ultra_high2Area, at::ultra_high2Picture, Kind::button, {}, at::ultra_high2Reach },
                                        { "ultra_low2", at::ultra_low2Area, at::ultra_low2Picture, Kind::button, {}, at::ultra_low2Reach },
                                        { "input", at::bright1Area, at::bright1Picture, Kind::button, { { "input", Circuit::Input::bright1 } }, at::bright1Reach },
                                        { "input", at::bright2Area, at::bright2Picture, Kind::button, { { "input", Circuit::Input::bright2 } }, at::bright2Reach },
                                        { "input", at::normal1Area, at::normal1Picture, Kind::button, { { "input", Circuit::Input::normal1 } }, at::normal1Reach },
                                        { "input", at::normal2Area, at::normal2Picture, Kind::button, { { "input", Circuit::Input::normal2 } }, at::normal2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<AmparoSVT> (state, slotAndID); },
             "HUGE CLEAN BASS WITH BITE, 300 W" };
}

dsp::AmparoSVTCircuit::Controls AmparoSVT::getControls() const
{
    const auto isOn = [] (const std::atomic<float>& x) { return x.load() > 0.5f; };
    const auto step = [] (const std::atomic<float>& x) { return juce::roundToInt (x.load()); };
    return { { knob (0), knob (1), knob (3), isOn (ultraHigh1), step (ultraLow1) - 1 },
             { knob (4), knob (5), knob (6), isOn (ultraHigh2), step (ultraLow2) },
             knob (2), step (frequency), step (input), getSpeaker() };
}

int AmparoSVT::getSwitches() const
{
    auto all = getSpeakerChanges();
    for (const auto* control : { &input, &ultraHigh1, &ultraLow1, &frequency, &ultraHigh2, &ultraLow2 })
        all = 5 * all + juce::roundToInt (control->load());

    return all;
}
}
