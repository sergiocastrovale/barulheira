#include "BancoDuplo.h"
#include "BancoDuploAssets.h"
#include "BancoDuploLayout.h"

namespace barulheira
{
BancoDuplo::BancoDuplo (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "orange_gain", "orange_treble", "orange_mid", "orange_bass", "orange_presence", "orange_master",
                                        "red_gain", "red_treble", "red_mid", "red_bass", "red_presence", "red_master" }),
      red (raw ("red")), clean (raw ("clean")), style (raw ("style")), rectifier (raw ("rectifier"))
{
}

AmpType BancoDuplo::type()
{
    return { "banco_duplo", "Banco Duplo", juce::Colour (0xffb9c0ca), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("orange_gain",     "Orange Gain",     55.0f);
                 p.percent ("orange_treble",   "Orange Treble",   50.0f);
                 p.percent ("orange_mid",      "Orange Mid",      55.0f);
                 p.percent ("orange_bass",     "Orange Bass",     45.0f);
                 p.percent ("orange_presence", "Orange Presence", 50.0f);
                 p.percent ("orange_master",   "Orange Master",   40.0f);
                 p.percent ("red_gain",        "Red Gain",        60.0f);
                 p.percent ("red_treble",      "Red Treble",      55.0f);
                 p.percent ("red_mid",         "Red Mid",         50.0f);
                 p.percent ("red_bass",        "Red Bass",        40.0f);
                 p.percent ("red_presence",    "Red Presence",    50.0f);
                 p.percent ("red_master",      "Red Master",      35.0f);
                 p.onOff ("red", "Red Channel", true);
                 p.onOff ("clean", "Clean", false);
                 p.choice ("style", "Channel Style", { "Normal", "Orange to Modern", "Red to Vintage" }, 0);
                 p.choice ("rectifier", "Rectifier", { "Vacuum Tubes", "Silicon Diodes" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = banco_duplo_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 PedalLayout layout { juce::ImageCache::getFromMemory (BancoDuploAssets::enclosure_png, BancoDuploAssets::enclosure_pngSize),
                                      { { "orange_master", at::orange_master }, { "orange_presence", at::orange_presence }, { "orange_bass", at::orange_bass },
                                        { "orange_mid", at::orange_mid }, { "orange_treble", at::orange_treble }, { "orange_gain", at::orange_gain },
                                        { "red_master", at::red_master }, { "red_presence", at::red_presence }, { "red_bass", at::red_bass },
                                        { "red_mid", at::red_mid }, { "red_treble", at::red_treble }, { "red_gain", at::red_gain } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::knurled,
                                      juce::ImageCache::getFromMemory (BancoDuploAssets::switches_png, BancoDuploAssets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "clean", at::cleanArea, at::cleanPicture, Kind::button, {}, at::cleanReach },
                                        { "red", at::orangeArea, at::orangePicture, Kind::button, { { "red", 0 } }, at::orangeReach },
                                        { "red", at::redArea, at::redPicture, Kind::button, { { "red", 1 } }, at::redReach } } };
                 layout.choices = { { "style", "Channel style" }, { "rectifier", "Rectifier" } };
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<BancoDuplo> (state, slotAndID); },
             "TIGHT MODERN HIGH GAIN, 100 W" };
}

dsp::BancoDuploCircuit::Controls BancoDuplo::getControls() const
{
    using Circuit = dsp::BancoDuploCircuit;
    return { { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5) }, { knob (6), knob (7), knob (8), knob (9), knob (10), knob (11) },
             red > 0.5f, clean > 0.5f, (Circuit::Style) juce::roundToInt (style.load()), rectifier > 0.5f, getSpeaker() };
}

int BancoDuplo::getSwitches() const
{
    return 24 * getSpeakerChanges() + 8 * juce::roundToInt (style.load()) + (rectifier > 0.5f ? 4 : 0) + (clean > 0.5f ? 2 : 0) + (red > 0.5f ? 1 : 0);
}
}
