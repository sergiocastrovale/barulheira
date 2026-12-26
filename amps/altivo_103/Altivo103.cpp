#include "Altivo103.h"
#include "Altivo103Assets.h"
#include "Altivo103Layout.h"

namespace barulheira
{
Altivo103::Altivo103 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "normal", "brill", "bass", "treble", "middle", "presence", "master" }), input (raw ("input"))
{
}

AmpType Altivo103::type()
{
    return { "altivo_103", "Altivo 103", juce::Colour (0xffd9d2bd), "f70_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("normal",   "Normal Vol", 60.0f);
                 p.percent ("brill",    "Brill Vol",  60.0f);
                 p.percent ("bass",     "Bass",       45.0f);
                 p.percent ("treble",   "Treble",     55.0f);
                 p.percent ("middle",   "Middle",     60.0f);
                 p.percent ("presence", "Presence",   40.0f);
                 p.percent ("master",   "Master Vol", 80.0f);
                 p.choice  ("input",    "Input", { "Normal High", "Normal Low", "Brill High", "Brill Low", "Normal and Brill" }, 4);
             },
             []() -> PedalLayout
             {
                 namespace at = altivo_103_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::Altivo103Circuit;

                 PedalLayout layout { juce::ImageCache::getFromMemory (Altivo103Assets::enclosure_png, Altivo103Assets::enclosure_pngSize),
                                      { { "normal", at::normal }, { "brill", at::brill }, { "bass", at::bass }, { "treble", at::treble }, { "middle", at::middle }, { "presence", at::presence }, { "master", at::master } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::chicken,
                                      juce::ImageCache::getFromMemory (Altivo103Assets::switches_png, Altivo103Assets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "input", at::high1Area, at::high1Picture, Kind::button, { { "input", Circuit::Input::high1 } }, at::high1Reach },
                                        { "input", at::low1Area, at::low1Picture, Kind::button, { { "input", Circuit::Input::low1 } }, at::low1Reach },
                                        { "input", at::high2Area, at::high2Picture, Kind::button, { { "input", Circuit::Input::high2 } }, at::high2Reach },
                                        { "input", at::low2Area, at::low2Picture, Kind::button, { { "input", Circuit::Input::low2 } }, at::low2Reach },
                                        { "input", at::bothArea, at::bothPicture, Kind::button, { { "input", Circuit::Input::both } }, at::bothReach } } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Altivo103> (state, slotAndID); },
             "LOUD, FIRM AND CLEAN, 100 W" };
}

dsp::Altivo103Circuit::Controls Altivo103::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), juce::roundToInt (input.load()), getSpeaker() };
}

int Altivo103::getSwitches() const
{
    return 8 * getSpeakerChanges() + juce::roundToInt (input.load());
}
}
