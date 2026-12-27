#include "IdaMP1.h"
#include "IdaMP1Assets.h"
#include "IdaMP1Layout.h"

namespace barulheira
{
namespace
{
double wideBand (float percent)             { return 0.32 * (percent - 50.0); }     // 16 dB up and down
double narrowBand (float percent)           { return 0.24 * (percent - 50.0); }     // 12 dB
double outOfTen (float percent)             { return 0.1 * percent; }
}

IdaMP1::IdaMP1 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "od1", "od2", "master", "bass", "mid", "treble", "presence", "output", "power_presence" }), voicing (raw ("voicing"))
{
}

AmpType IdaMP1::type()
{
    return { "ida_mp1", "Ida MP-1", juce::Colour (0xffd8483c), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percentAs ("od1", "Overdrive 1", 50.0f, "", outOfTen);
                 p.percentAs ("od2", "Overdrive 2", 50.0f, "", outOfTen);
                 p.percentAs ("master", "Master", 60.0f, "", outOfTen);
                 p.percentAs ("bass", "Bass", 68.75f, "dB", wideBand);
                 p.percentAs ("mid", "Mid", 66.7f, "dB", narrowBand);
                 p.percentAs ("treble", "Treble", 62.5f, "dB", wideBand);
                 p.percentAs ("presence", "Presence", 100.0f, "dB", narrowBand);
                 p.percent ("output", "Output", 35.0f);
                 p.percent ("power_presence", "Power Amp Presence", 50.0f);
                 p.choice ("voicing", "Voicing", { "Distortion", "Clean" }, 0);
             },
             []() -> PedalLayout
             {
                 namespace at = ida_mp1_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 return { juce::ImageCache::getFromMemory (IdaMP1Assets::enclosure_png, IdaMP1Assets::enclosure_pngSize),
                          { { "od1", at::od1 }, { "od2", at::od2 }, { "master", at::master }, { "bass", at::bass }, { "mid", at::mid }, { "treble", at::treble },
                            { "presence", at::presence }, { "output", at::output }, { "power_presence", at::power_presence } },
                          {},
                          {},
                          {},
                          at::body,
                          {},
                          PedalLayout::KnobStyle::dial,
                          juce::ImageCache::getFromMemory (IdaMP1Assets::switches_png, IdaMP1Assets::switches_pngSize),
                          { { "voicing", at::voicing1Area, at::voicing1Picture, Kind::button, { { "voicing", 0 } } },
                            { "voicing", at::voicing2Area, at::voicing2Picture, Kind::button, { { "voicing", 1 } } },
                            { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light } } };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<IdaMP1> (state, slotAndID); },
             "RACK PREAMP OF THE EIGHTIES, 90 W" };
}

dsp::IdaMP1Circuit::Controls IdaMP1::getControls() const
{
    const auto band = [this] (size_t i, double most) { return 2.0 * most * (knob (i) - 0.5); };
    return { knob (0), knob (1), knob (2), band (3, 16.0), band (4, 12.0), band (5, 16.0), band (6, 12.0), knob (7), voicing > 0.5f, knob (8), getSpeaker() };
}

int IdaMP1::getSwitches() const             { return 2 * getSpeakerChanges() + (voicing > 0.5f ? 1 : 0); }
}
