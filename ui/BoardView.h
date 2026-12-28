#pragma once

#include "PedalView.h"
#include "Plugin.h"

namespace barulheira
{
/** The pedals on the board side by side, also those that are switched off. Dragging scrolls. Their order is changed in the
    chain bar. */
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

    /** Moves the row by one pedal: -1 shows the one before, 1 the one after. */
    void step (int direction);
    /** Scrolls to a pedal, in the middle if possible. One that is not there yet: as soon as it is. */
    void show (const juce::String& pedalID);

    /** The arrows at the sides. Each is visible while there are more pedals on its side. */
    juce::Button& getArrow (int direction)                      { return direction < 0 ? *left : *right; }

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    static constexpr float gap = 44.0f;         // between the boxes. Jacks stick out of them
    static constexpr float margin = 52.0f;      // room for the arrows

    struct Item
    {
        float width() const                 { return view->body().getWidth(); }

        std::unique_ptr<PedalView> view;
        float x = 0.0f;                     // left edge of the box
    };

    void timerCallback() override                               { arrange (false); }
    /** IDs of the pedals to be seen. */
    juce::StringArray findShown() const;
    void arrange (bool atOnce);
    void reveal (int index);
    float rowWidth() const;
    /** Left edge of a box before scrolling. */
    float slotX (int index) const;
    float maximumScroll() const;

    Plugin& plugin;
    juce::Image backdrop;
    std::vector<Item> items;                // in board order
    std::unique_ptr<juce::Button> left, right;
    juce::String awaited;                       // a pedal to scroll to when it comes
    float scroll = 0.0f, grabbed = 0.0f;        // grabbed: where the row stood when the mouse took it
};
}
