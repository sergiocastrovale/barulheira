#pragma once

#include "Controls.h"
#include "Parameters.h"
#include "PedalLayout.h"

namespace barulheira
{
/** Draws any pedal or amp and connects its controls. All differences live in PedalLayout. */
class PedalView final : public juce::Component
{
public:
    /** Artwork pixels to user interface pixels: 28 per centimetre instead of 36. */
    static constexpr float pedalScale = 28.0f / 36.0f;

    /** id: what the parameters of its controls start with. */
    PedalView (ParameterState&, const juce::String& id, const PedalLayout&, const juce::String& powerID, float scale = pedalScale);

    /** The box, without its shadow. */
    juce::Rectangle<float> body() const         { return box; }

    const juce::String& getPedalID() const      { return id; }

    /** Updates the lights. */
    void refresh();

    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;

private:
    using State = ParameterState;

    struct KnobItem
    {
        std::unique_ptr<juce::Slider> knob;
        std::unique_ptr<State::SliderAttachment> attachment;
    };

    struct SwitchItem
    {
        std::unique_ptr<juce::Button> button;
        std::unique_ptr<State::ButtonAttachment> attachment;
    };

    struct LedItem
    {
        std::unique_ptr<Led> led;
        std::function<float()> brightness;
    };

    juce::RangedAudioParameter& parameterOf (ParameterState&, const juce::String& control) const;
    void addLight (juce::Point<float> centre, std::function<float()> brightness);
    void add (ParameterState&, std::unique_ptr<juce::Slider>, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre);
    void add (ParameterState&, std::unique_ptr<juce::Button>, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre);
    void place (juce::Component&, juce::Point<int> frameSize, juce::Point<float> centre);

    const juce::String id, powerID;
    const float scale;
    const std::atomic<float>& on;
    juce::SharedResourcePointer<SharedArtwork> art;
    MipImage enclosure;
    juce::Rectangle<float> box;
    std::vector<KnobItem> knobs;
    std::vector<SwitchItem> switches;
    std::vector<LedItem> leds;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PedalView)
};
}
