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

    /** How much larger than this view its artwork is. Drawn at this scale, no detail is lost. */
    float artworkScale() const                  { return 2.0f / scale; }

    /** Updates the lights, and the switches that show more than one parameter. */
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

    /** A switch or a light that is on while some parameters have certain values. */
    struct Values
    {
        struct Item
        {
            juce::RangedAudioParameter* parameter;
            const std::atomic<float>* now;
            float value;
        };

        std::vector<Item> items;

        bool areSet() const;
        juce::String toString() const;
        void set() const;
    };

    /** A knob that is only there while another control has a certain value. */
    struct JobItem
    {
        juce::Slider* knob;
        Values values;
    };

    struct ChoiceItem
    {
        std::unique_ptr<juce::Button> button;
        Values values;
    };

    struct LedItem
    {
        std::unique_ptr<Led> led;
        std::function<float()> brightness;
    };

    struct NeedleItem
    {
        std::unique_ptr<Needle> needle;
        std::function<float()> position;
    };

    struct ReadoutItem
    {
        std::unique_ptr<Readout> readout;
        std::function<int()> number;
    };

    juce::RangedAudioParameter& parameterOf (ParameterState&, const juce::String& control) const;
    void addLight (juce::Point<float> centre, std::function<float()> brightness);
    void add (ParameterState&, std::unique_ptr<juce::Slider>, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre);
    void add (ParameterState&, std::unique_ptr<juce::Slider>, const juce::String& control);
    void add (ParameterState&, std::unique_ptr<juce::Button>, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre);
    void add (ParameterState&, std::unique_ptr<juce::Button>, const juce::String& control);
    void addChoice (std::unique_ptr<juce::Button>, Values);
    void addNext (ParameterState&, std::unique_ptr<juce::Button>, const juce::String& control, Values first);
    Values valuesOf (ParameterState&, const PedalLayout::Painted&) const;
    void addPainted (ParameterState&, const PedalLayout::Painted&);
    void addTreadle (ParameterState&, const PedalLayout::Treadle&);
    void place (juce::Component&, juce::Point<int> frameSize, juce::Point<float> centre);

    const juce::String id, powerID;
    const float scale;
    const std::atomic<float>& on;
    juce::SharedResourcePointer<SharedArtwork> art;
    const Artwork enclosure;
    const Artwork pictures;                           // of the switches of an amp
    juce::Rectangle<float> box;
    std::vector<KnobItem> knobs;                // and faders
    std::vector<JobItem> jobs;
    std::vector<Fader*> faders;
    std::optional<TreadleArt> treadle;
    std::vector<SwitchItem> switches;
    std::vector<ChoiceItem> choices;
    std::vector<LedItem> leds;
    std::vector<NeedleItem> needles;
    std::vector<ReadoutItem> readouts;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PedalView)
};
}
