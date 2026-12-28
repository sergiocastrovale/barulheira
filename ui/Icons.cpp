#include "Icons.h"

namespace barulheira
{
void drawIcon (juce::Graphics& g, Icon icon, juce::Rectangle<float> area)
{
    // Drawn on a square of 24 by 24.
    juce::Path lines, dots;
    const auto ring = [&lines] (float x, float y, float radius) { lines.addEllipse (x - radius, y - radius, 2.0f * radius, 2.0f * radius); };
    const auto dot = [&dots] (float x, float y, float radius) { dots.addEllipse (x - radius, y - radius, 2.0f * radius, 2.0f * radius); };
    const auto line = [&lines] (float x1, float y1, float x2, float y2) { lines.startNewSubPath (x1, y1); lines.lineTo (x2, y2); };

    switch (icon)
    {
        case Icon::pedals:
            lines.addRoundedRectangle (5.0f, 2.0f, 14.0f, 20.0f, 2.5f);
            dot (9.0f, 7.0f, 1.7f);
            dot (15.0f, 7.0f, 1.7f);
            ring (12.0f, 16.0f, 2.8f);
            break;

        case Icon::amps:
            lines.addRoundedRectangle (1.5f, 6.5f, 21.0f, 13.5f, 2.0f);
            lines.startNewSubPath (8.0f, 6.5f);
            lines.lineTo (8.0f, 3.5f);
            lines.lineTo (16.0f, 3.5f);
            lines.lineTo (16.0f, 6.5f);
            line (1.5f, 14.0f, 22.5f, 14.0f);
            for (const auto x : { 6.0f, 10.0f, 14.0f, 18.0f })
                dot (x, 17.0f, 1.2f);
            break;

        case Icon::cabs:
            lines.addRoundedRectangle (2.0f, 2.0f, 20.0f, 20.0f, 2.0f);
            for (const auto x : { 7.6f, 16.4f })
            {
                for (const auto y : { 7.6f, 16.4f })
                {
                    ring (x, y, 3.3f);
                    dot (x, y, 1.0f);
                }
            }
            break;

        case Icon::tuner:       // a tuning fork
            lines.startNewSubPath (7.5f, 2.0f);
            lines.lineTo (7.5f, 9.5f);
            lines.addArc (7.5f, 5.0f, 9.0f, 9.0f, 1.5f * juce::MathConstants<float>::pi, 0.5f * juce::MathConstants<float>::pi);
            lines.lineTo (16.5f, 2.0f);
            line (12.0f, 14.0f, 12.0f, 22.0f);
            break;

        case Icon::mono:
            ring (12.0f, 12.0f, 6.5f);
            break;

        case Icon::stereo:
            ring (8.0f, 12.0f, 6.5f);
            ring (16.0f, 12.0f, 6.5f);
            break;

        case Icon::eye:
            lines.startNewSubPath (1.5f, 12.0f);
            lines.quadraticTo (12.0f, -1.0f, 22.5f, 12.0f);
            lines.quadraticTo (12.0f, 25.0f, 1.5f, 12.0f);
            lines.closeSubPath();
            dot (12.0f, 12.0f, 3.6f);
            break;

        case Icon::undo:
        case Icon::redo:        // an arrow that turns back
            lines.startNewSubPath (8.5f, 3.5f);
            lines.lineTo (3.0f, 9.0f);
            lines.lineTo (8.5f, 14.5f);
            lines.startNewSubPath (3.0f, 9.0f);
            lines.lineTo (15.0f, 9.0f);
            lines.cubicTo (23.0f, 9.0f, 23.0f, 20.5f, 15.0f, 20.5f);
            lines.lineTo (10.0f, 20.5f);
            if (icon == Icon::redo)
                lines.applyTransform (juce::AffineTransform::scale (-1.0f, 1.0f, 12.0f, 12.0f));
            break;

        case Icon::star:
        case Icon::fullStar:
            (icon == Icon::star ? lines : dots).addStar ({ 12.0f, 12.8f }, 5, 4.9f, 11.0f);
            break;

        case Icon::studio:      // a wave
            for (const auto& [x, half] : { std::pair (2.5f, 2.0f), { 6.3f, 6.0f }, { 10.1f, 10.0f }, { 13.9f, 4.5f }, { 17.7f, 8.0f }, { 21.5f, 2.5f } })
                line (x, 12.0f - half, x, 12.0f + half);
            break;

        case Icon::metronome:
            lines.startNewSubPath (8.5f, 2.0f);
            lines.lineTo (15.5f, 2.0f);
            lines.lineTo (20.0f, 21.5f);
            lines.lineTo (4.0f, 21.5f);
            lines.closeSubPath();
            line (5.4f, 16.0f, 18.6f, 16.0f);
            line (12.0f, 16.0f, 18.5f, 5.0f);
            break;

        case Icon::record:
            dot (12.0f, 12.0f, 8.0f);
            break;

        case Icon::play:
            dots.addTriangle (6.0f, 3.0f, 6.0f, 21.0f, 21.0f, 12.0f);
            break;

        case Icon::stop:
            dots.addRoundedRectangle (5.0f, 5.0f, 14.0f, 14.0f, 1.5f);
            break;

        case Icon::toStart:
            dots.addTriangle (20.0f, 4.0f, 20.0f, 20.0f, 7.0f, 12.0f);
            line (4.5f, 4.5f, 4.5f, 19.5f);
            break;

        case Icon::resize:      // a window, and an arrow between two of its corners
            lines.addRoundedRectangle (2.5f, 2.5f, 19.0f, 19.0f, 2.5f);
            line (7.5f, 16.5f, 16.5f, 7.5f);
            lines.startNewSubPath (11.0f, 7.0f);
            lines.lineTo (17.0f, 7.0f);
            lines.lineTo (17.0f, 13.0f);
            lines.startNewSubPath (13.0f, 17.0f);
            lines.lineTo (7.0f, 17.0f);
            lines.lineTo (7.0f, 11.0f);
            break;

        case Icon::cog:
        {
            constexpr auto teeth = 8;
            for (int i = 0; i < 4 * teeth; ++i)
            {
                // Two corners outside, two inside
                const auto isOut = i % 4 < 2;
                const auto turn = juce::MathConstants<float>::twoPi * ((float) (i / 4) + (isOut ? (i % 4 == 0 ? -0.17f : 0.17f) : (i % 4 == 2 ? 0.29f : 0.71f))) / (float) teeth;
                const auto corner = juce::Point<float> (12.0f, 12.0f).getPointOnCircumference (isOut ? 10.8f : 8.0f, turn);
                i == 0 ? lines.startNewSubPath (corner) : lines.lineTo (corner);
            }
            lines.closeSubPath();
            ring (12.0f, 12.0f, 3.4f);
            break;
        }

        case Icon::github:      // a cat in a disc
            dot (12.0f, 12.0f, 11.0f);
            dots.startNewSubPath (6.2f, 5.2f);
            dots.quadraticTo (8.2f, 5.2f, 9.7f, 6.4f);
            dots.quadraticTo (12.0f, 5.8f, 14.3f, 6.4f);
            dots.quadraticTo (15.8f, 5.2f, 17.8f, 5.2f);
            dots.quadraticTo (18.4f, 6.9f, 17.9f, 8.3f);
            dots.cubicTo (20.4f, 11.6f, 18.6f, 16.0f, 14.3f, 16.4f);
            dots.quadraticTo (15.2f, 17.3f, 15.2f, 18.8f);
            dots.lineTo (15.2f, 22.6f);
            dots.lineTo (8.8f, 22.6f);
            dots.lineTo (8.8f, 20.4f);
            dots.cubicTo (6.6f, 20.8f, 6.4f, 18.6f, 4.8f, 18.0f);
            dots.cubicTo (6.8f, 17.4f, 7.2f, 19.2f, 8.9f, 18.8f);
            dots.quadraticTo (8.9f, 17.3f, 9.7f, 16.4f);
            dots.cubicTo (5.4f, 16.0f, 3.6f, 11.6f, 6.1f, 8.3f);
            dots.quadraticTo (5.6f, 6.9f, 6.2f, 5.2f);
            dots.closeSubPath();
            dots.setUsingNonZeroWinding (false);
            break;

        case Icon::letterA:
        case Icon::letterB:
            g.setFont (Look::label (area.getHeight()));
            g.drawText (icon == Icon::letterA ? "A" : "B", area, juce::Justification::centred, false);
            return;
    }

    const auto place = juce::AffineTransform::scale (area.getWidth() / 24.0f, area.getHeight() / 24.0f).translated (area.getX(), area.getY());
    g.strokePath (lines, juce::PathStrokeType (1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), place);
    g.fillPath (dots, place);
}

IconButton::IconButton (Icon i, const juce::String& name, const juce::String& tooltip) : WithMenu (name), icon (i)
{
    setTooltip (tooltip);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void IconButton::setIcon (Icon wanted)
{
    if (std::exchange (icon, wanted) != wanted)
        repaint();
}

void IconButton::setAlert (bool wanted)
{
    if (std::exchange (alert, wanted) != wanted)
        repaint();
}

void IconButton::setBare (bool wanted)
{
    if (std::exchange (bare, wanted) != wanted)
        repaint();
}

void IconButton::mouseDown (const juce::MouseEvent& e)
{
    if (onMenu != nullptr && e.mods.isPopupMenu())
        onMenu();
    else
        WithMenu::mouseDown (e);
}

void IconButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto area = getLocalBounds().toFloat();

    if (! bare && (getToggleState() || highlighted || down))
    {
        g.setColour (colour::raised.brighter (down ? 0.15f : 0.0f));
        g.fillRoundedRectangle (area.reduced (2.0f), 5.0f);
    }

    g.setColour ((alert ? colour::bad : getToggleState() ? colour::accent : highlighted ? colour::text : colour::dim).withMultipliedAlpha (isEnabled() ? 1.0f : 0.35f));
    const auto side = juce::jmin (area.getWidth(), area.getHeight()), size = side - (side < 30.0f ? 10.0f : 12.0f);
    drawIcon (g, icon == Icon::star && getToggleState() ? Icon::fullStar : icon, area.withSizeKeepingCentre (size, size));
}

ArrowButton::ArrowButton (int d, const juce::String& name) : juce::Button (name), direction ((float) d)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    setTooltip (name);
}

void ArrowButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto circle = getLocalBounds().toFloat().reduced (2.0f);
    const auto centre = circle.getCentre();
    g.setColour ((down ? colour::line : colour::raised).withAlpha (0.94f));
    g.fillEllipse (circle);
    g.setColour (highlighted ? colour::accent : colour::line.brighter (0.25f));
    g.drawEllipse (circle, 1.4f);

    juce::Path chevron;
    chevron.startNewSubPath (centre.translated (-3.0f * direction, -7.0f));
    chevron.lineTo (centre.translated (4.0f * direction, 0.0f));
    chevron.lineTo (centre.translated (-3.0f * direction, 7.0f));
    g.setColour (highlighted ? colour::accent : colour::text);
    g.strokePath (chevron, juce::PathStrokeType (2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

bool ArrowButton::hitTest (int x, int y)
{
    return getLocalBounds().toFloat().getCentre().getDistanceFrom ({ (float) x, (float) y }) < 0.5f * (float) getWidth();
}
}
