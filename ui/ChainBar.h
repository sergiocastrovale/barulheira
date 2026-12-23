#pragma once

#include "Plugin.h"
#include "SectionBar.h"

namespace barulheira
{
/** The signal path as a row of icons. Click switches a pedal, drag moves it, x removes it, + adds one. */
class ChainBar final : public juce::Component,
                       public juce::SettableTooltipClient
{
public:
    explicit ChainBar (Plugin&);

    void update();
    /** Shows the same as the board. Only pedals can be added so far. */
    void setSection (Section);
    /** Repaints if a pedal was switched. */
    void refresh();

    void paint (juce::Graphics&) override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;

    /** From the middle of one icon to the next. */
    float pitch() const;
    /** Of full size. Smaller when many pedals leave too little room. */
    float iconScale() const                                     { return juce::jmin (1.0f, pitch() / 84.0f); }
    juce::Rectangle<float> iconBounds (int index) const;        // index == number of pedals: the + button
    juce::Rectangle<float> removeBounds (int index) const;

private:
    struct Icon
    {
        juce::String id, name;
        juce::Colour colour;
        PedalLayout layout;
        bool on = false;
    };

    void paintIcon (juce::Graphics&, const Icon&, juce::Rectangle<float>, bool hovered) const;
    void showAddMenu();
    int iconAt (juce::Point<float>) const;

    Plugin& plugin;
    std::vector<Icon> icons;
    Section section = Section::pedals;
    int hovered = -1, pressed = -1;
    float dragX = 0.0f;
    bool moving = false, onRemove = false;
};
}
