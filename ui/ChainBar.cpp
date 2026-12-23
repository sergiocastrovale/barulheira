#include "ChainBar.h"
#include "BoardView.h"
#include "Look.h"

namespace barulheira
{
namespace
{
constexpr float iconHeight = 54.0f, plusSize = 34.0f;
constexpr float margin = 24.0f, labels = 38.0f;         // labels: IN and OUT
constexpr float firstCable = margin + labels;           // where it starts, and how far from the right side it ends
}

ChainBar::ChainBar (Plugin& p) : plugin (p)
{
    setTitle ("Signal chain");
}

void ChainBar::update()
{
    icons.clear();
    pressed = hovered = -1;
    moving = false;

    const auto shown = section == Section::pedals ? plugin.getBoard().getOrder() : juce::StringArray();

    for (const auto& id : shown)
        for (const auto& type : pedalTypes())
            if (type.id == id)
                icons.push_back ({ id, type.name, type.colour, plugin.getBoard().find (id)->createLayout(),
                                   *plugin.params.getRawParameterValue (id + "_on") > 0.5f });

    repaint();
}

void ChainBar::setSection (Section wanted)
{
    section = wanted;
    update();
}

void ChainBar::refresh()
{
    for (auto& icon : icons)
    {
        const auto on = *plugin.params.getRawParameterValue (icon.id + "_on") > 0.5f;

        if (std::exchange (icon.on, on) != on)
            repaint();
    }
}

/** The icons move closer together when there are many. The last one is the "+". */
float ChainBar::pitch() const
{
    // The icons and the + share the cable evenly.
    return juce::jmin (110.0f, ((float) getWidth() - 2.0f * firstCable) / (float) (icons.size() + 1));
}

juce::Rectangle<float> ChainBar::iconBounds (int index) const
{
    const auto x = 0.5f * (float) getWidth() + pitch() * ((float) index - 0.5f * (float) icons.size());
    auto size = juce::Rectangle<float> (plusSize, plusSize);

    // As narrow or wide as the pedal.
    if (index < (int) icons.size())
    {
        const auto box = icons[(size_t) index].layout.body();
        size = juce::Rectangle<float> (iconHeight * box.getWidth() / box.getHeight(), iconHeight) * iconScale();
    }

    return size.withCentre ({ x, 0.5f * (float) getHeight() - 8.0f });
}

juce::Rectangle<float> ChainBar::removeBounds (int index) const
{
    return juce::Rectangle<float> (18.0f, 18.0f).withCentre (iconBounds (index).getTopRight().translated (1.0f, 1.0f));
}

int ChainBar::iconAt (juce::Point<float> position) const
{
    if (section != Section::pedals)
        return -1;

    for (int i = 0; i <= (int) icons.size(); ++i)
        if (iconBounds (i).expanded (6.0f).contains (position) || (i < (int) icons.size() && removeBounds (i).contains (position)))
            return i;

    return -1;
}

//==============================================================================
void ChainBar::paintIcon (juce::Graphics& g, const Icon& icon, juce::Rectangle<float> area, bool isHovered) const
{
    const auto paintColour = icon.on ? icon.colour : icon.colour.withMultipliedSaturation (0.35f).darker (0.55f);
    g.setGradientFill ({ paintColour.brighter (0.25f), area.getX(), area.getY(), paintColour.darker (0.25f), area.getRight(), area.getBottom(), false });
    g.fillRoundedRectangle (area, 5.0f);
    g.setColour (isHovered ? colour::text : paintColour.brighter (0.7f).withAlpha (0.6f));
    g.drawRoundedRectangle (area.reduced (0.5f), 5.0f, isHovered ? 1.4f : 1.0f);

    // The pedal's own controls, reduced to dots.
    const auto at = [&area, box = icon.layout.body()] (juce::Point<float> p)
    {
        return juce::Point<float> (area.getX() + (p.x - box.getX()) / box.getWidth() * area.getWidth(),
                                   area.getY() + (p.y - box.getY()) / box.getHeight() * area.getHeight());
    };
    const auto dot = [&g] (juce::Point<float> centre, float size) { g.fillEllipse (juce::Rectangle<float> (size, size).withCentre (centre)); };

    g.setColour (juce::Colours::black.withAlpha (0.75f));
    for (const auto& knob : icon.layout.knobs)
        dot (at (knob.centre), 7.5f * iconScale());

    g.setColour (juce::Colours::lightgrey.withAlpha (icon.on ? 0.95f : 0.5f));
    for (const auto& footswitch : icon.layout.footswitches)
        dot (at (footswitch.centre), 7.0f * iconScale());

    g.setColour (icon.on ? colour::text : colour::dim);
    g.setFont (Look::label (juce::jmax (12.0f, 14.0f * iconScale())));
    g.drawText (icon.name, area.withY (area.getBottom() + 3.0f).withHeight (17.0f).withSizeKeepingCentre (pitch(), 17.0f), juce::Justification::centred);

    const auto led = juce::Rectangle<float> (5.0f, 5.0f).withCentre ({ area.getCentreX(), area.getBottom() - 10.0f });
    g.setColour (icon.on ? colour::accent : juce::Colours::black.withAlpha (0.6f));
    g.fillEllipse (led);
}

void ChainBar::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, 0, getWidth(), 1);

    const auto count = (int) icons.size();
    const auto middle = iconBounds (0).getCentreY();

    // The cable, from input to output.
    const auto start = firstCable, end = (float) getWidth() - firstCable;
    g.setColour (colour::line.brighter (0.15f));
    g.fillRect (start, middle - 1.0f, end - start, 2.0f);
    g.setColour (colour::dim);
    g.setFont (Look::label (15.0f));
    g.drawText ("IN",  juce::Rectangle<float> (start - 38.0f, middle - 10.0f, 30.0f, 20.0f), juce::Justification::centredRight);
    g.drawText ("OUT", juce::Rectangle<float> (end + 8.0f, middle - 10.0f, 40.0f, 20.0f), juce::Justification::centredLeft);

    for (int i = 0; i < count; ++i)
    {
        if (moving && i == pressed)
            continue;

        paintIcon (g, icons[(size_t) i], iconBounds (i), i == hovered);

        if (i == hovered && ! moving)
        {
            const auto cross = removeBounds (i);
            g.setColour (onRemove ? colour::bad : colour::raised.brighter (0.2f));
            g.fillEllipse (cross);
            g.setColour (colour::text);
            const auto arm = cross.reduced (5.5f);
            g.drawLine ({ arm.getTopLeft(), arm.getBottomRight() }, 1.6f);
            g.drawLine ({ arm.getTopRight(), arm.getBottomLeft() }, 1.6f);
        }
    }

    if (section != Section::pedals)
        return;

    const auto plus = iconBounds (count);
    g.setColour (colour::strip);
    g.fillEllipse (plus);
    g.setColour (hovered == count ? colour::accent : colour::dim);
    g.drawEllipse (plus.reduced (1.0f), 1.6f);
    g.fillRect (juce::Rectangle<float> (14.0f, 2.0f).withCentre (plus.getCentre()));
    g.fillRect (juce::Rectangle<float> (2.0f, 14.0f).withCentre (plus.getCentre()));

    if (moving)
        paintIcon (g, icons[(size_t) pressed], iconBounds (pressed).withCentre ({ dragX, middle }), true);
}

//==============================================================================
void ChainBar::mouseMove (const juce::MouseEvent& e)
{
    const auto count = (int) icons.size();
    const auto now = iconAt (e.position);
    const auto cross = now >= 0 && now < count && removeBounds (now).contains (e.position);

    if (now == hovered && cross == onRemove)
        return;

    hovered = now;
    onRemove = cross;
    setMouseCursor (now >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
    setTooltip (now < 0 ? juce::String()
                : now == count ? "Add a pedal"
                : cross ? "Remove " + icons[(size_t) now].name + " from the board"
                        : "Click to switch " + icons[(size_t) now].name + (icons[(size_t) now].on ? " off" : " on") + ", drag to move it");
    repaint();
}

void ChainBar::mouseExit (const juce::MouseEvent&)
{
    if (! moving && std::exchange (hovered, -1) != -1)
        repaint();
}

void ChainBar::mouseDown (const juce::MouseEvent& e)
{
    mouseMove (e);
    pressed = iconAt (e.position);
    moving = false;

    if (pressed >= 0 && pressed < (int) icons.size() && e.mods.isPopupMenu())
    {
        showPedalMenu (plugin, icons[(size_t) pressed].id, *this);
        pressed = -1;
    }
}

void ChainBar::mouseDrag (const juce::MouseEvent& e)
{
    const auto count = (int) icons.size();

    if (pressed < 0 || pressed >= count || onRemove || (! moving && std::abs (e.getDistanceFromDragStartX()) < 6))
        return;

    moving = true;
    dragX = e.position.x;

    const auto nearest = juce::jlimit (0, count - 1, juce::roundToInt ((dragX - iconBounds (0).getCentreX()) / pitch()));

    if (nearest != pressed)
    {
        std::swap (icons[(size_t) pressed], icons[(size_t) (pressed + (nearest > pressed ? 1 : -1))]);
        pressed += nearest > pressed ? 1 : -1;
    }

    repaint();
}

void ChainBar::mouseUp (const juce::MouseEvent& e)
{
    const auto count = (int) icons.size(), was = std::exchange (pressed, -1);

    if (std::exchange (moving, false))
    {
        juce::StringArray order;
        for (const auto& icon : icons)
            order.add (icon.id);

        repaint();
        return plugin.setBoard (order);
    }

    if (was < 0 || was != iconAt (e.position))
        return;

    if (was == count)
        return showAddMenu();

    const auto id = icons[(size_t) was].id;

    if (removeBounds (was).contains (e.position))
    {
        auto order = plugin.getBoard().getOrder();
        order.removeString (id);
        return plugin.setBoard (order);
    }

    auto* power = plugin.params.getParameter (id + "_on");
    power->beginChangeGesture();
    power->setValueNotifyingHost (power->getValue() > 0.5f ? 0.0f : 1.0f);
    power->endChangeGesture();
}

void ChainBar::showAddMenu()
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
    const auto order = plugin.getBoard().getOrder();

    for (const auto& type : pedalTypes())
    {
        if (order.contains (type.id))
            continue;

        menu.addItem (type.name, [this, order, id = type.id]
        {
            auto changed = order;
            changed.add (id);
            plugin.setBoard (changed);
        });
    }

    if (menu.getNumItems() == 0)
        menu.addItem ("Every pedal is already on the board", false, false, nullptr);

    const auto spot = localAreaToGlobal (iconBounds ((int) icons.size()).toNearestInt());
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withTargetScreenArea (spot).withDeletionCheck (*this));
}
}
