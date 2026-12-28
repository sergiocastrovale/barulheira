#pragma once

#include "Look.h"

namespace barulheira
{
/** A tab above what it shows. The one in front is toggled on. */
class TabButton : public juce::Button
{
public:
    TabButton (const juce::String& name = {}) : juce::Button (name)  { setMouseCursor (juce::MouseCursor::PointingHandCursor); }

    void paintButton (juce::Graphics& g, bool highlighted, bool down) override
    {
        const auto area = getLocalBounds().toFloat();
        const auto front = getToggleState();

        if (front || highlighted || down)
        {
            juce::Path shape;
            shape.addRoundedRectangle (area.getX(), area.getY(), area.getWidth(), area.getHeight(), 7.0f, 7.0f, true, true, false, false);
            g.setColour (colour::raised.withAlpha (front ? 1.0f : 0.55f));
            g.fillPath (shape);
        }
        if (front)
        {
            g.setColour (colour::accent);
            g.fillRect (area.withTop (area.getBottom() - 2.0f));
        }

        g.setColour (front || highlighted ? colour::text : colour::dim);
        g.setFont (Look::label (18.0f));
        g.drawFittedText (getButtonText(), getLocalBounds().reduced (12, 0), juce::Justification::centred, 1, 0.8f);
    }
};

/** An x that closes what it is in. */
class CrossButton final : public juce::Button
{
public:
    CrossButton() : juce::Button ("Close")                      { setMouseCursor (juce::MouseCursor::PointingHandCursor); }

    void paintButton (juce::Graphics& g, bool highlighted, bool down) override
    {
        if (highlighted || down)
        {
            g.setColour (colour::line.brighter (down ? 0.15f : 0.0f));
            g.fillRoundedRectangle (getLocalBounds().toFloat(), 6.0f);
        }

        const auto arm = getLocalBounds().toFloat().withSizeKeepingCentre (12.0f, 12.0f);
        g.setColour (highlighted ? colour::accent : colour::text);
        g.drawLine ({ arm.getTopLeft(), arm.getBottomRight() }, 2.0f);
        g.drawLine ({ arm.getTopRight(), arm.getBottomLeft() }, 2.0f);
    }
};
}
