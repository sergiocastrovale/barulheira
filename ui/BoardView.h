#pragma once

#include "PedalView.h"
#include "Plugin.h"
#include "SectionBar.h"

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
    /** Amps and cabinets have nothing to show yet. The pedals keep their places meanwhile. */
    void setSection (Section);
    /** Updates the lights. */
    void refresh();

    /** Ends any movement at once. */
    void finishMoving()                                         { arrange (true); }

    /** One round of what the timer does while something moves. */
    void moveOn();

    /** Moves the row by one pedal: -1 shows the one before, 1 the one after. */
    void step (int direction);

    /** The arrows at the sides. Each is visible while there are more pedals on its side. */
    juce::Button& getArrow (int direction)                      { return direction < 0 ? *left : *right; }

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    static constexpr float gap = 22.0f;
    static constexpr float margin = 52.0f;      // room for the arrows

    struct Item
    {
        float width() const                 { return view->body().getWidth(); }

        std::unique_ptr<PedalView> view;
        float x = 0.0f;                     // left edge of the box
    };

    void timerCallback() override                               { moveOn(); }
    void arrange (bool atOnce);
    void reveal (int index);
    void moveDragged();
    float rowWidth() const;
    /** Left edge of a box before scrolling. */
    float slotX (int index) const;
    float maximumScroll() const;

    Plugin& plugin;
    juce::Image backdrop;
    std::vector<Item> items;                // in board order
    PedalView* dragged = nullptr;
    Section section = Section::pedals;
    std::unique_ptr<juce::Button> left, right;
    float grabX = 0.0f, dragX = 0.0f, scroll = 0.0f;
    bool moving = false;
};
}
