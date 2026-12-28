#include "Lesma147.h"
#include "Lesma147Assets.h"
#include "Lesma147Layout.h"

namespace barulheira
{
Lesma147::Lesma147 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume" }), fast (raw ("fast")), stereo (raw ("stereo"))
{
}

/** It is its own cabinet, so none comes with it. */
AmpType Lesma147::type()
{
    return { "lesma_147", "Lesma 147", juce::Colour (0xff8a4a2c), "",
             [] (ParameterList& p)
             {
                 p.percent ("volume", "Volume",          50.0f);
                 p.onOff   ("fast",   "Fast",            false);
                 p.onOff   ("stereo", "Two Microphones", true);
             },
             []() -> PedalLayout
             {
                 namespace at = lesma_147_layout;
                 using Kind = PedalLayout::Painted::Kind;

                 PedalLayout layout { juce::ImageCache::getFromMemory (Lesma147Assets::enclosure_png, Lesma147Assets::enclosure_pngSize),
                                      { { "volume", at::volume } },
                                      {},
                                      {},
                                      {},
                                      at::body,
                                      {},
                                      PedalLayout::KnobStyle::round,
                                      juce::ImageCache::getFromMemory (Lesma147Assets::switches_png, Lesma147Assets::switches_pngSize),
                                      { { PedalLayout::powerControl, at::powerArea, at::powerPicture }, { PedalLayout::powerControl, at::lampArea, at::lampPicture, Kind::light },
                                        { "fast", at::fastArea, at::fastPicture }, { "stereo", at::stereoArea, at::stereoPicture } } };
                 layout.knobSize = at::knobSize;
                 return layout;
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Lesma147> (state, slotAndID); },
             "SPEAKER WITH A HORN AND A DRUM THAT TURN" };
}

dsp::Lesma147Circuit::Controls Lesma147::getControls() const
{
    return { knob (0), fast > 0.5f, stereo < 0.5f };
}

int Lesma147::getSwitches() const           { return (fast > 0.5f ? 2 : 0) + (stereo > 0.5f ? 1 : 0); }
}
