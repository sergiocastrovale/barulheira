#include "BoardView.h"
#include "ChainBar.h"
#include "Look.h"

namespace barulheira
{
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

void BoardView::show (const juce::String& pedalID)
{
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].view->getPedalID() == pedalID)
            scroll = juce::jlimit (0.0f, maximumScroll(), slotX ((int) i) + 0.5f * (items[i].width() - (float) getWidth()));

    arrange (false);
}

void BoardView::update()
{
    const auto order = plugin.getBoard().getOrder();
    std::vector<Item> next;
    const auto hadItems = ! items.empty();
    std::vector<int> added;

    for (const auto& id : order)
    {
        auto* pedal = plugin.getBoard().find (id);

        if (pedal == nullptr)       // the amps, which have their own page
            continue;

        const auto existing = std::find_if (items.begin(), items.end(), [&] (const Item& item) { return item.view != nullptr && item.view->getPedalID() == id; });

        if (existing != items.end())
        {
            next.push_back (std::move (*existing));
            continue;
        }

        Item item;
        item.view = std::make_unique<PedalView> (plugin.params, id, pedal->createLayout(), pedal->parameterID ("on"));
        item.view->addMouseListener (this, false);
        addAndMakeVisible (*item.view);
        added.push_back ((int) next.size());
        next.push_back (std::move (item));
    }

    items = std::move (next);
    for (const auto i : added)
        items[(size_t) i].x = slotX (i) - scroll;

    scroll = juce::jlimit (0.0f, maximumScroll(), added.size() > 1 ? 0.0f : scroll);

    if (hadItems && added.size() == 1)
        reveal (added.front());

    arrange (! hadItems);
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
    auto settled = true;

    for (size_t i = 0; i < items.size(); ++i)
    {
        auto& item = items[i];
        const auto box = item.view->body();

        const auto wanted = slotX ((int) i) - scroll, distance = wanted - item.x;
        const auto there = atOnce || std::abs (distance) < 0.5f;
        item.x = there ? wanted : item.x + 0.24f * distance;
        settled = settled && there;

        // A hand tells that there is more to see.
        item.view->setMouseCursor (maximumScroll() > 0.0f ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::NormalCursor);
        item.view->setTopLeftPosition (juce::roundToInt (item.x - box.getX()), juce::roundToInt (0.5f * ((float) getHeight() - box.getHeight()) - box.getY()));
    }

    left->setVisible (scroll > 0.5f);
    right->setVisible (scroll < maximumScroll() - 0.5f);

    if (settled)
        stopTimer();
    else if (! isTimerRunning())
        startTimerHz (60);
}

void BoardView::resized()
{
    backdrop = makeBackdrop (getWidth(), getHeight());

    const auto size = 40;
    left->setBounds  (6, getHeight() / 2 - size / 2, size, size);
    right->setBounds (getWidth() - 6 - size, getHeight() / 2 - size / 2, size, size);

    scroll = juce::jlimit (0.0f, maximumScroll(), scroll);
    arrange (true);
}

void BoardView::paint (juce::Graphics& g)
{
    g.drawImage (backdrop, getLocalBounds().toFloat());

    if (items.empty())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (22.0f));
        g.drawText ("No pedals yet. Add one with + below.",
                    getLocalBounds(), juce::Justification::centred);
    }
}

//==============================================================================
void BoardView::mouseDown (const juce::MouseEvent& e)
{
    if (auto* view = dynamic_cast<PedalView*> (e.eventComponent); view != nullptr && e.mods.isPopupMenu())
        return showPedalMenu (plugin, view->getPedalID(), *view, false);

    // Where the row is now, also if it was still on its way.
    grabbed = items.empty() ? 0.0f : slotX (0) - items.front().x;
}

void BoardView::mouseDrag (const juce::MouseEvent& e)
{
    if (maximumScroll() <= 0.0f || e.mods.isPopupMenu())
        return;

    scroll = juce::jlimit (0.0f, maximumScroll(), grabbed - (float) e.getDistanceFromDragStartX());
    arrange (true);
}

void BoardView::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    if (maximumScroll() <= 0.0f)
        return juce::Component::mouseWheelMove (e, wheel);

    const auto amount = std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY;
    scroll = juce::jlimit (0.0f, maximumScroll(), scroll - amount * 400.0f);
    arrange (true);
}
}
