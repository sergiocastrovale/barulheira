#pragma once

#include "PedalView.h"
#include "Plugin.h"

namespace barulheira
{
/** Remove, move and switch actions offered for a pedal by right-click, on the board and in the chain bar. */
void showPedalMenu (Plugin&, const juce::String& pedalID, juce::Component& target);

/** The pedals side by side. Drag one by its box to change the order. */
class BoardView final : public juce::Component,
                        private juce::Timer
{
public:
    explicit BoardView (Plugin&);

    /** Shows the pedals that are on the board now. */
    void update();
    /** Updates the lights. */
    void refresh();

    /** Ends any movement at once. */
    void finishMoving()                                         { arrange (true); }

    /** Left edge of a box in a row of "count", before scrolling. */
    static float slotX (int index, int count, float viewWidth);

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    static constexpr float gap = 34.0f;

    struct Item
    {
        std::unique_ptr<PedalView> view;
        float x = 0.0f;                     // left edge of the box
    };

    void timerCallback() override;
    void arrange (bool atOnce);
    float maximumScroll() const;

    Plugin& plugin;
    juce::Image backdrop;
    std::vector<Item> items;                // in board order
    PedalView* dragged = nullptr;
    float grabX = 0.0f, scroll = 0.0f;
    bool moving = false;
};
}
