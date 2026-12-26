#pragma once

#include "Plugin.h"

namespace barulheira
{
/** The actions of a right-click on a pedal: its picture on the board, or its icon in the row, which also offers to move it.
    For an amp the ID is that of its slot. */
juce::PopupMenu createPedalMenu (Plugin&, const juce::String& id, bool inTheRow);
void showPedalMenu (Plugin&, const juce::String& id, juce::Component& target, bool inTheRow);

/** The whole signal path as a row of icons, the same on every page, and the only place to change the order.

    A click on an icon switches it, dragging moves it, + adds something. The icon under the mouse also has
    an x, which removes it, and an eye, which goes to the real thing. A pedal that is off has no eye, because it
    is nowhere else. The amps stand together in a frame and
    move as one, because their place in the signal path is the same.
    With more icons than fit, the row scrolls: with the mouse wheel, the arrows at its ends, or an icon held at the edge.
*/
class ChainBar final : public juce::Component,
                       public juce::SettableTooltipClient
{
public:
    explicit ChainBar (Plugin&);

    /** Told what the eye of an icon was clicked for. */
    std::function<void (const juce::String& id)> onShow;

    /** Puts a pedal where it usually stands, switched on. */
    void addPedal (const juce::String& id);

    void update();
    /** Repaints if something was switched. */
    void refresh();

    void paint (juce::Graphics&) override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    /** From the middle of one icon to the next. */
    float pitch() const;
    /** How much of the row is out of sight. */
    float overflow() const;
    /** Scrolls until this icon can be seen. index == number of icons: the + button. */
    void reveal (int index);
    /** Of full size. Smaller when many icons leave too little room. */
    float iconScale() const                                     { return juce::jmin (1.0f, pitch() / 84.0f); }
    juce::Rectangle<float> iconBounds (int index) const;        // index == number of icons: the + button
    juce::Rectangle<float> removeBounds (int index) const;
    juce::Rectangle<float> showBounds (int index) const;
    /** Around all icons of the amps. Empty without any. */
    juce::Rectangle<float> frameBounds() const;

private:
    struct Icon
    {
        juce::String id, name;              // the ID of a pedal, or of the slot of an amp
        juce::String place;                 // in the order of the board. Icons that share one move together
        juce::Colour colour;
        PedalLayout layout;
        bool on = false;

        bool isAmp() const                  { return place == AmpRig::id; }
    };

    enum class Spot { nothing, icon, remove, show, frame };

    struct Hit
    {
        int index = -1;
        Spot spot = Spot::nothing;
        bool operator== (const Hit&) const = default;
    };

    void paintIcon (juce::Graphics&, const Icon&, juce::Rectangle<float>, bool hovered) const;
    void paintAmp (juce::Graphics&, const Icon&, juce::Rectangle<float>, juce::Colour paint) const;
    void paintButtons (juce::Graphics&, int index) const;
    bool hasEye (int index) const       { return icons[(size_t) index].on || icons[(size_t) index].isAmp(); }
    void showAddMenu();
    void moveTo (float centre);
    void scrollTo (float);
    juce::Rectangle<float> arrowBounds (int direction) const;   // empty if nothing is hidden there
    void setOrder();
    float centreOf (float index) const;
    Hit hitAt (juce::Point<float>) const;

    Plugin& plugin;
    std::vector<Icon> icons;
    std::array<int, AmpRig::slots + 1> shownSides {};       // where the amps play, and how they are connected
    Hit hovered, pressed;
    juce::String moving;                    // the place that is being dragged
    juce::String added;                     // a new pedal, which update() scrolls to
    float grip = 0.0f, shift = 0.0f;        // from the mouse to the middle of what is dragged, and from there to its place
    float scroll = 0.0f;                    // how much is hidden at the left
};
}
