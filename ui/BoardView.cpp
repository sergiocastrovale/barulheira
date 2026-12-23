#include "BoardView.h"
#include "Look.h"

namespace barulheira
{
void showPedalMenu (Plugin& plugin, const juce::String& id, juce::Component& target)
{
    auto order = plugin.getBoard().getOrder();
    const auto at = order.indexOf (id);
    auto* power = plugin.params.getParameter (id + "_on");

    if (at < 0 || power == nullptr)
        return;

    const auto move = [&plugin, order, at] (int direction)
    {
        auto changed = order;
        changed.move (at, at + direction);
        plugin.setBoard (changed);
    };

    juce::PopupMenu menu;
    menu.setLookAndFeel (&target.getLookAndFeel());
    menu.addItem (power->getValue() > 0.5f ? "Switch off" : "Switch on", [power]
    {
        power->beginChangeGesture();
        power->setValueNotifyingHost (power->getValue() > 0.5f ? 0.0f : 1.0f);
        power->endChangeGesture();
    });
    menu.addItem ("Move left",  at > 0,                false, [move] { move (-1); });
    menu.addItem ("Move right", at < order.size() - 1, false, [move] { move (1); });
    menu.addSeparator();
    menu.addItem ("Remove from board", [&plugin, order, id]
    {
        auto changed = order;
        changed.removeString (id);
        plugin.setBoard (changed);
    });
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (target).withMousePosition().withDeletionCheck (target));
}

//==============================================================================
namespace
{
/** A round button at the side of the board. */
class Arrow final : public juce::Button
{
public:
    Arrow (int d, const juce::String& name) : juce::Button (name), direction ((float) d)
    {
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
        setTooltip (name);
    }

    void paintButton (juce::Graphics& g, bool highlighted, bool down) override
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

    bool hitTest (int x, int y) override
    {
        return getLocalBounds().toFloat().getCentre().getDistanceFrom ({ (float) x, (float) y }) < 0.5f * (float) getWidth();
    }

private:
    const float direction;
};
}

BoardView::BoardView (Plugin& p)
    : plugin (p), left (std::make_unique<Arrow> (-1, "Show the pedal before")), right (std::make_unique<Arrow> (1, "Show the next pedal"))
{
    setTitle ("Pedalboard");
    left->onClick  = [this] { step (-1); };
    right->onClick = [this] { step (1); };

    for (auto* arrow : { left.get(), right.get() })
    {
        addChildComponent (arrow);
        arrow->setAlwaysOnTop (true);
    }
}

float BoardView::rowWidth() const
{
    auto width = gap * (float) (items.size() - 1);
    for (const auto& item : items)
        width += item.width();
    return width;
}

float BoardView::slotX (int index) const
{
    auto x = juce::jmax (margin, 0.5f * ((float) getWidth() - rowWidth()));
    for (int i = 0; i < index; ++i)
        x += items[(size_t) i].width() + gap;
    return x;
}

float BoardView::maximumScroll() const
{
    return items.empty() ? 0.0f : juce::jmax (0.0f, rowWidth() + 2.0f * margin - (float) getWidth());
}

void BoardView::step (int direction)
{
    // To the next place where a pedal starts at the left, also if the row stands between two.
    const auto count = (int) items.size();
    const auto start = [this] (int i) { return slotX (i) - margin; };
    auto i = direction > 0 ? 0 : count - 1;
    while (i >= 0 && i < count && (direction > 0 ? start (i) < scroll + 1.0f : start (i) > scroll - 1.0f))
        i += direction;

    scroll = i < 0 ? 0.0f : i == count ? maximumScroll() : juce::jmin (maximumScroll(), start (i));
    arrange (false);
}

/** Scrolls as little as needed to see a whole pedal. */
void BoardView::reveal (int index)
{
    const auto x = slotX (index), lowest = x + items[(size_t) index].width() + margin - (float) getWidth();
    scroll = juce::jlimit (0.0f, maximumScroll(), juce::jlimit (juce::jmin (lowest, x - margin), x - margin, scroll));
}

void BoardView::update()
{
    const auto order = plugin.getBoard().getOrder();
    std::vector<Item> next;
    const auto hadItems = ! items.empty();
    std::vector<int> added;

    for (const auto& id : order)
    {
        const auto existing = std::find_if (items.begin(), items.end(), [&] (const Item& item) { return item.view != nullptr && item.view->getPedalID() == id; });

        if (existing != items.end())
        {
            next.push_back (std::move (*existing));
            continue;
        }

        Item item;
        item.view = std::make_unique<PedalView> (plugin.params, *plugin.getBoard().find (id));
        item.view->addMouseListener (this, false);
        item.view->setMouseCursor (juce::MouseCursor::DraggingHandCursor);
        addAndMakeVisible (*item.view);
        added.push_back ((int) next.size());
        next.push_back (std::move (item));
    }

    dragged = nullptr;
    items = std::move (next);
    for (const auto i : added)
        items[(size_t) i].x = slotX (i) - scroll;

    scroll = juce::jlimit (0.0f, maximumScroll(), added.size() > 1 ? 0.0f : scroll);

    if (hadItems && added.size() == 1)
        reveal (added.front());

    arrange (! hadItems);
    repaint();
}

void BoardView::setSection (Section wanted)
{
    section = wanted;
    dragged = nullptr;
    moving = false;
    arrange (true);
    repaint();
}

void BoardView::refresh()
{
    for (auto& item : items)
        item.view->refresh();
}

/** Moves every pedal towards its slot. */
void BoardView::arrange (bool atOnce)
{
    const auto shown = section == Section::pedals;
    auto settled = true;

    for (size_t i = 0; i < items.size(); ++i)
    {
        auto& item = items[i];
        const auto box = item.view->body();
        item.view->setVisible (shown);

        if (item.view.get() != dragged)
        {
            const auto wanted = slotX ((int) i) - scroll;
            const auto distance = wanted - item.x;
            const auto there = atOnce || std::abs (distance) < 0.5f;
            item.x = there ? wanted : item.x + 0.24f * distance;
            settled = settled && there;
        }

        item.view->setTopLeftPosition (juce::roundToInt (item.x - box.getX()), juce::roundToInt (0.5f * ((float) getHeight() - box.getHeight()) - box.getY()));
    }

    left->setVisible (shown && scroll > 0.5f);
    right->setVisible (shown && scroll < maximumScroll() - 0.5f);

    if (settled && ! moving)
        stopTimer();
    else if (! isTimerRunning())
        startTimerHz (60);
}

void BoardView::moveOn()
{
    // A pedal held against one side pulls the row along, faster the further out it is.
    if (moving && dragged != nullptr)
    {
        const auto reach = 90.0f, width = (float) getWidth();
        const auto pull = juce::jlimit (0.0f, 1.0f, (dragX - (width - reach)) / reach) - juce::jlimit (0.0f, 1.0f, (reach - dragX) / reach);
        const auto before = std::exchange (scroll, juce::jlimit (0.0f, maximumScroll(), scroll + 14.0f * pull));

        if (! juce::approximatelyEqual (before, scroll))
            moveDragged();
    }

    arrange (false);
}

void BoardView::resized()
{
    // A pool of light in the middle, so the pedals stand on something. A little noise hides the
    // steps between so few shades of dark grey.
    backdrop = juce::Image (juce::Image::RGB, juce::jmax (1, getWidth()), juce::jmax (1, getHeight()), false);
    juce::Image::BitmapData pixels (backdrop, juce::Image::BitmapData::writeOnly);
    juce::Random random (1);

    for (int y = 0; y < pixels.height; ++y)
    {
        for (int x = 0; x < pixels.width; ++x)
        {
            const auto dx = ((float) x / (float) pixels.width - 0.5f) / 0.55f, dy = ((float) y / (float) pixels.height - 0.35f) / 1.25f;
            const auto light = 11.0f * juce::jmax (0.0f, 1.0f - std::sqrt (dx * dx + dy * dy)) + random.nextFloat();
            const auto shade = [light] (juce::uint8 base) { return (juce::uint8) ((float) base + light); };
            pixels.setPixelColour (x, y, { shade (colour::floor.getRed()), shade (colour::floor.getGreen()), shade (colour::floor.getBlue()) });
        }
    }

    const auto size = 40;
    left->setBounds  (6, getHeight() / 2 - size / 2, size, size);
    right->setBounds (getWidth() - 6 - size, getHeight() / 2 - size / 2, size, size);

    scroll = juce::jlimit (0.0f, maximumScroll(), scroll);
    arrange (true);
}

void BoardView::paint (juce::Graphics& g)
{
    g.drawImage (backdrop, getLocalBounds().toFloat());

    if (items.empty() || section != Section::pedals)
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (22.0f));
        g.drawText (section == Section::amps ? "No amps yet" : section == Section::cabs ? "No cabinets yet" : "The board is empty. Add a pedal with + below.",
                    getLocalBounds(), juce::Justification::centred);
    }
}

//==============================================================================
void BoardView::mouseDown (const juce::MouseEvent& e)
{
    dragged = nullptr;
    moving = false;

    if (auto* view = dynamic_cast<PedalView*> (e.eventComponent))
    {
        if (e.mods.isPopupMenu())
            return showPedalMenu (plugin, view->getPedalID(), *view);

        for (auto& item : items)
        {
            if (item.view.get() == view)
            {
                dragged = view;
                grabX = e.getEventRelativeTo (this).position.x - item.x;
            }
        }
    }
}

void BoardView::mouseDrag (const juce::MouseEvent& e)
{
    if (dragged == nullptr || (! moving && std::abs (e.getDistanceFromDragStartX()) < 6))
        return;

    if (! std::exchange (moving, true))
        dragged->toFront (false);

    dragX = e.getEventRelativeTo (this).position.x;
    moveDragged();
    arrange (false);
}

/** Puts the held pedal under the mouse and the others around it. */
void BoardView::moveDragged()
{
    const auto at = std::find_if (items.begin(), items.end(), [this] (const Item& item) { return item.view.get() == dragged; });
    at->x = dragX - grabX;

    // The place nearest to where the pedal is held now, with the others closed up around it.
    auto place = slotX (0) - scroll, closest = std::abs (place - at->x);
    auto nearest = 0, index = 0;
    for (const auto& other : items)
    {
        if (&other == &*at)
            continue;

        place += other.width() + gap;
        ++index;

        if (const auto distance = std::abs (place - at->x); distance < closest)
        {
            closest = distance;
            nearest = index;
        }
    }

    const auto from = (int) (at - items.begin());

    if (nearest < from)
        std::rotate (items.begin() + nearest, items.begin() + from, items.begin() + from + 1);
    else if (nearest > from)
        std::rotate (items.begin() + from, items.begin() + from + 1, items.begin() + nearest + 1);
}

void BoardView::mouseUp (const juce::MouseEvent&)
{
    if (dragged == nullptr)
        return;

    const auto moved = std::exchange (moving, false);
    dragged = nullptr;
    arrange (false);

    if (moved)
    {
        juce::StringArray order;
        for (const auto& item : items)
            order.add (item.view->getPedalID());

        if (order != plugin.getBoard().getOrder())
            plugin.setBoard (order);
    }
}

void BoardView::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    if (maximumScroll() <= 0.0f || section != Section::pedals)
        return juce::Component::mouseWheelMove (e, wheel);

    const auto amount = std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY;
    scroll = juce::jlimit (0.0f, maximumScroll(), scroll - amount * 400.0f);
    arrange (true);
}
}
