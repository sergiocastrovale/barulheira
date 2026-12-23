#pragma once

#include "Board.h"
#include "Controls.h"

namespace barulheira
{
/** Draws any pedal and connects its controls. All differences live in PedalLayout. */
class PedalView final : public juce::Component
{
public:
    PedalView (ParameterState&, Pedal&);

    /** Artwork pixels to user interface pixels: 28 per centimetre instead of 36. */
    static constexpr float scale = 28.0f / 36.0f;
    /** The box, without its shadow. */
    juce::Rectangle<float> body() const         { return box; }

    const juce::String& getPedalID() const      { return pedal.getID(); }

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

    void addLight (juce::Point<float> centre, std::function<float()> brightness);
    void add (ParameterState&, std::unique_ptr<juce::Slider>, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre);
    void add (ParameterState&, std::unique_ptr<juce::Button>, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre);
    void place (juce::Component&, juce::Point<int> frameSize, juce::Point<float> centre);

    Pedal& pedal;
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
