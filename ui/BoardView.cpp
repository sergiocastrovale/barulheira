#include "BoardView.h"
#include "ChainBar.h"
#include "Icons.h"

namespace barulheira
{
BoardView::BoardView (Plugin& p)
    : plugin (p), left (std::make_unique<ArrowButton> (-1, "Show the pedal before")), right (std::make_unique<ArrowButton> (1, "Show the next pedal"))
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
    awaited = pedalID;

    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].view->getPedalID() == pedalID)
        {
            awaited.clear();
            scroll = juce::jlimit (0.0f, maximumScroll(), slotX ((int) i) + 0.5f * (items[i].width() - (float) getWidth()));
        }

    arrange (false);
}

juce::StringArray BoardView::findShown() const
{
    juce::StringArray shown;

    for (const auto& id : plugin.getBoard().getOrder())
    {
        const auto* pedal = plugin.getBoard().find (id);

        if (pedal == nullptr)       // the amps, which have their own page
            continue;

        const auto isHeld = [&id] (const Item& item) { return item.view->getPedalID() == id && item.view->isMouseButtonDown (true); };

        if (*plugin.params.getRawParameterValue (pedal->parameterID ("on")) > 0.5f || std::any_of (items.begin(), items.end(), isHeld))
            shown.add (id);
    }

    return shown;
}

void BoardView::update()
{
    std::vector<Item> next;
    const auto hadItems = ! items.empty();
    std::vector<int> added;

    for (const auto& id : findShown())
    {
        auto* pedal = plugin.getBoard().find (id);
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

    // What is left goes away, and the others close the gap.
    for (auto& item : items)
        if (item.view != nullptr && isShowing())
            juce::Desktop::getInstance().getAnimator().fadeOut (item.view.get(), 140);

    items = std::move (next);
    for (const auto i : added)
        items[(size_t) i].x = slotX (i) - scroll;

    scroll = juce::jlimit (0.0f, maximumScroll(), added.size() > 1 ? 0.0f : scroll);

    if (hadItems && added.size() == 1)
        reveal (added.front());

    if (awaited.isNotEmpty())
        show (std::exchange (awaited, {}));

    arrange (! hadItems);
    repaint();
}

void BoardView::refresh()
{
    const auto shown = findShown();

    if (! std::equal (items.begin(), items.end(), shown.begin(), shown.end(), [] (const Item& item, const juce::String& id) { return item.view->getPedalID() == id; }))
        update();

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
    const auto size = ArrowButton::size;
    left->setBounds  (6, getHeight() / 2 - size / 2, size, size);
    right->setBounds (getWidth() - 6 - size, getHeight() / 2 - size / 2, size, size);

    scroll = juce::jlimit (0.0f, maximumScroll(), scroll);
    arrange (true);
}

void BoardView::paint (juce::Graphics& g)
{
    drawBackdrop (g, backdrop, getLocalBounds());

    if (items.empty())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (22.0f));
        const auto& pedals = plugin.getBoard().getPedals();
        const auto order = plugin.getBoard().getOrder();
        const auto any = std::any_of (pedals.begin(), pedals.end(), [&order] (const auto& pedal) { return order.contains (pedal->getID()); });
        g.drawText (any ? "All pedals are off. Click one below to switch it on." : "No pedals yet. Add one with the button below.",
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
