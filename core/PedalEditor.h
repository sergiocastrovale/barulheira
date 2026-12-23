#pragma once

#include "BaseProcessor.h"
#include "Controls.h"

namespace barulheira
{
/** The one editor used by every pedal. All differences live in PedalLayout. */
class PedalEditor final : public juce::AudioProcessorEditor,
                          private juce::Timer
{
public:
    explicit PedalEditor (BaseProcessor&);
    ~PedalEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using State = juce::AudioProcessorValueTreeState;

    struct KnobItem
    {
        std::unique_ptr<Knob> knob;
        std::unique_ptr<State::SliderAttachment> attachment;
        juce::Point<float> centre;
    };

    struct SwitchItem
    {
        std::unique_ptr<Footswitch> button;
        std::unique_ptr<Led> led;
        std::unique_ptr<State::ButtonAttachment> attachment;
        juce::Point<float> centre, ledCentre;
        std::function<float()> brightness;
    };

    struct ToggleItem
    {
        std::unique_ptr<Toggle> toggle;
        std::unique_ptr<State::ButtonAttachment> attachment;
        juce::Point<float> centre;
    };

    void timerCallback() override;

    struct Look final : juce::LookAndFeel_V4
    {
        Look();
        juce::Font getSliderPopupFont (juce::Slider&) override;
    };

    BaseProcessor& pedal;
    juce::SharedResourcePointer<SharedArtwork> art;
    Look look;
    MipImage enclosure;
    juce::Point<int> baseSize;
    std::vector<KnobItem> knobs;
    std::vector<SwitchItem> switches;
    std::vector<ToggleItem> toggles;
    bool ready = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PedalEditor)
};
}
