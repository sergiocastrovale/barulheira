#include "Feiticeiro002.h"
#include "Feiticeiro002Assets.h"
#include "Feiticeiro002Layout.h"

namespace barulheira
{
Feiticeiro002::Feiticeiro002 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "middle", "bass", "reverb_send", "reverb_return", "level" }),
      high (raw ("high")), low (raw ("low")), bright (raw ("bright")), deep (raw ("deep")), microphone (raw ("microphone")), mid (raw ("mid"))
{
}

AmpType Feiticeiro002::type()
{
    return { "feiticeiro_002", "Feiticeiro 002", juce::Colour (0xffcdb490), "evm12l_1x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",        "Volume",        65.0f);
                 p.percent ("treble",        "Treble",        45.0f);
                 p.percent ("middle",        "Middle",        60.0f);
                 p.percent ("bass",          "Bass",          70.0f);
                 p.percent ("reverb_send",   "Reverb Send",   45.0f);
                 p.percent ("reverb_return", "Reverb Return", 25.0f);
                 p.percent ("level",         "Level",         90.0f);
                 p.choice ("high", "High Filter", { "1", "2", "3", "4", "5", "6", "7" }, 2);
                 p.choice ("low", "Low Filter", { "1", "2", "3", "4", "5", "6", "7" }, 6);
                 p.onOff ("bright", "Bright", false);
                 p.onOff ("deep", "Deep", false);
                 p.onOff ("microphone", "Microphone", false);
                 p.onOff ("mid", "Mid", false);
             },
             []() -> PedalLayout
             {
                 namespace at = feiticeiro_002_layout;

                 return { juce::ImageCache::getFromMemory (Feiticeiro002Assets::enclosure_png, Feiticeiro002Assets::enclosure_pngSize),
                          { { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle }, { "bass", at::bass }, { "high", at::high },
                            { "low", at::low }, { "reverb_send", at::reverb_send }, { "reverb_return", at::reverb_return }, { "level", at::level } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::metal,
                          juce::ImageCache::getFromMemory (Feiticeiro002Assets::switches_png, Feiticeiro002Assets::switches_pngSize),
                          { { "bright", at::brightArea, at::brightPicture }, { "deep", at::deepArea, at::deepPicture },
                            { "microphone", at::microphoneArea, at::microphonePicture }, { "mid", at::midArea, at::midPicture },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Feiticeiro002> (state, slotAndID); },
             "BIG TOUCH-SENSITIVE CLEAN, 100 W" };
}

dsp::Feiticeiro002Circuit::Controls Feiticeiro002::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), juce::roundToInt (high.load()), juce::roundToInt (low.load()),
             bright > 0.5f, deep > 0.5f, microphone > 0.5f, mid > 0.5f, getSpeaker() };
}

int Feiticeiro002::getSwitches() const
{
    return 1024 * getSpeakerChanges() + 128 * juce::roundToInt (high.load()) + 16 * juce::roundToInt (low.load())
             + (bright > 0.5f ? 8 : 0) + (deep > 0.5f ? 4 : 0) + (microphone > 0.5f ? 2 : 0) + (mid > 0.5f ? 1 : 0);
}
}
