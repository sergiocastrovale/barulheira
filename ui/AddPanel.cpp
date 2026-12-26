#include "AddPanel.h"
#include "Look.h"
#include "PedalView.h"

namespace barulheira
{
namespace
{
constexpr int headerHeight = 50, titleHeight = 32, itemHeight = 76, inset = 10;
constexpr float pictureWidth = 88.0f, pictureHeight = 60.0f;
constexpr float pictureDetail = 3.0f;                   // pixels for each one of the layout, for large windows and fine screens
}

//==============================================================================
AddPanel::Item::Item (const juce::String& i, const juce::String& name, const juce::String& text, juce::Colour c, bool amp)
    : juce::Button (name), id (i), description (text), colour (c), isAmp (amp)
{
    setTitle (name + ", " + description.toLowerCase());
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void AddPanel::Item::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    auto area = getLocalBounds().toFloat().reduced (0.0f, 2.0f);

    if (highlighted || down)
    {
        g.setColour (colour::line.brighter (down ? 0.15f : 0.0f));
        g.fillRoundedRectangle (area, 7.0f);
    }

    area.reduce (8.0f, 0.0f);
    const auto place = area.removeFromLeft (pictureWidth).withSizeKeepingCentre (pictureWidth, pictureHeight);

    if (picture.isValid())
    {
        g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
        g.drawImage (picture, place, juce::RectanglePlacement::centred);
    }
    else
    {
        g.setColour (colour.withAlpha (0.35f));
        g.fillRoundedRectangle (place.withSizeKeepingCentre (isAmp ? pictureWidth : 0.55f * pictureHeight, isAmp ? 0.34f * pictureWidth : pictureHeight), 4.0f);
    }

    area.removeFromLeft (14.0f);
    const auto font = Look::label (15.0f);
    const auto lines = juce::GlyphArrangement::getStringWidth (font, description) > area.getWidth() ? 2.0f : 1.0f;
    auto words = area.withSizeKeepingCentre (area.getWidth(), 24.0f + 17.0f * lines);
    g.setColour (highlighted ? colour::accent : colour::text);
    g.setFont (Look::label (21.0f));
    g.drawText (getName(), words.removeFromTop (24.0f), juce::Justification::centredLeft, true);
    g.setColour (colour::dim);
    g.setFont (font);
    g.drawFittedText (description, words.toNearestInt(), juce::Justification::topLeft, 2, 1.0f);
}

void AddPanel::List::paint (juce::Graphics& g)
{
    g.setColour (colour::dim);
    g.setFont (Look::label (15.0f));

    for (const auto& [text, area] : titles)
        g.drawText (text, area, juce::Justification::centredLeft, false);
}

//==============================================================================
AddPanel::AddPanel (Plugin& p) : plugin (p)
{
    setTitle ("Add a pedal or an amp");
    viewport.setViewedComponent (&list, false);
    viewport.setScrollBarsShown (true, false);
    viewport.setScrollBarThickness (10);
    viewport.getVerticalScrollBar().setColour (juce::ScrollBar::thumbColourId, colour::dim.withAlpha (0.6f));
    viewport.setWantsKeyboardFocus (false);
    addAndMakeVisible (viewport);
    close.onClick = [this] { setOpen (false); };
    addAndMakeVisible (close);
}

AddPanel::~AddPanel() = default;

void AddPanel::setOpen (bool open)
{
    if (open == isVisible())
        return;

    setVisible (open);

    if (! open)
        return stopTimer();

    viewport.setViewPosition (0, 0);
    update();
    startTimerHz (30);
}

void AddPanel::update()
{
    if (! isVisible())
        return;

    const auto order = plugin.getBoard().getOrder();
    const auto& amps = plugin.getAmps().get();
    const auto hasRoom = std::any_of (amps.begin(), amps.end(), [] (const auto& choice) { return choice.amp.isEmpty(); });
    std::vector<std::unique_ptr<Item>> now;

    for (const auto& type : pedalTypes())
        if (! order.contains (type.id))
            now.push_back (std::make_unique<Item> (type.id, type.name, type.description, type.colour, false));

    if (hasRoom)
        for (const auto& type : ampTypes())
            now.push_back (std::make_unique<Item> (type.id, type.name, type.description, type.colour, true));

    if (std::equal (now.begin(), now.end(), items.begin(), items.end(), [] (const auto& a, const auto& b) { return a->id == b->id; }))
        return;

    items = std::move (now);

    for (auto& item : items)
    {
        if (const auto known = pictures->all.find (item->id); known != pictures->all.end())
            item->picture = known->second;

        // Copies, because the click may remove the item.
        item->onClick = [this, id = item->id, isAmp = item->isAmp]
        {
            if (const auto tell = isAmp ? onAmp : onPedal)
                tell (juce::String (id));
        };
        list.addAndMakeVisible (*item);
    }

    arrange();
    repaint();
}

/** One below the other, pedals first. */
void AddPanel::arrange()
{
    const auto wide = juce::jmax (0, viewport.getWidth() - viewport.getScrollBarThickness() - 2);
    auto y = 0;
    list.titles.clear();

    for (size_t i = 0; i < items.size(); ++i)
    {
        if (i == 0 || items[i]->isAmp != items[i - 1]->isAmp)
        {
            list.titles.push_back ({ items[i]->isAmp ? "AMPS" : "PEDALS", { 8, y, wide - 8, titleHeight } });
            y += titleHeight;
        }

        items[i]->setBounds (0, y, wide, itemHeight);
        y += itemHeight;
    }

    list.setSize (wide, y);
    list.repaint();
}

void AddPanel::resized()
{
    auto area = getLocalBounds().withTrimmedLeft (1);
    close.setBounds (area.removeFromTop (headerHeight).removeFromRight (76 + inset).withTrimmedRight (inset).withSizeKeepingCentre (76, 28));
    viewport.setBounds (area.withTrimmedLeft (inset).withTrimmedRight (4).withTrimmedBottom (6));
    arrange();
}

void AddPanel::paint (juce::Graphics& g)
{
    g.fillAll (colour::raised);
    g.setColour (colour::line.brighter (0.2f));
    g.fillRect (0, 0, 1, getHeight());
    g.fillRect (0, headerHeight - 1, getWidth(), 1);

    g.setColour (colour::text);
    g.setFont (Look::label (19.0f));
    g.drawText ("Add a pedal or an amp", getLocalBounds().removeFromTop (headerHeight).withTrimmedLeft (18), juce::Justification::centredLeft, false);

    if (items.empty())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (17.0f));
        g.drawText ("Everything is already there", viewport.getBounds().removeFromTop (80), juce::Justification::centred, false);
    }
}

//==============================================================================
bool AddPanel::makePictures (int count)
{
    const auto view = viewport.getViewArea();

    for (auto& item : items)
    {
        if (item->picture.isValid() || ! item->getBounds().intersects (view))
            continue;

        if (--count < 0)
            return true;

        item->picture = pictures->all[item->id] = makePicture (*item);
        item->repaint();
    }

    return false;
}

/** The real thing with its knobs, only smaller. */
juce::Image AddPanel::makePicture (const Item& item) const
{
    std::unique_ptr<PedalView> view;

    if (! item.isAmp)
        view = std::make_unique<PedalView> (plugin.params, item.id, plugin.getBoard().find (item.id)->createLayout(), item.id + "_on");
    else
        view = std::make_unique<PedalView> (plugin.params, AmpRig::slotID (0) + "_" + item.id, findAmpType (item.id)->createLayout(), AmpRig::slotID (0) + "_on");

    const auto box = view->body();
    const auto size = pictureDetail * juce::jmin (pictureWidth / box.getWidth(), pictureHeight / box.getHeight());
    return view->createComponentSnapshot (box.toNearestInt(), true, size, juce::SoftwareImageType());
}
}
