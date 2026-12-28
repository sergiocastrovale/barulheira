#include "AddPanel.h"
#include "ControlMenu.h"
#include "Look.h"
#include "PedalView.h"
#include "Search.h"

namespace barulheira
{
namespace
{
constexpr int toolsHeight = 50, titlesHeight = 42, inset = 14, gap = 10, scrollBar = 10;
constexpr int panSize = 38, panTextWidth = 54;
constexpr int pedalWidth = 200, pedalHeight = 220, ampWidth = 240, ampHeight = 156;     // of a block. The width is the least
constexpr float wordsHeight = 46.0f;                    // the name, and a line below it

juce::Image halved (const juce::Image& source)
{
    juce::Image result (juce::Image::ARGB, source.getWidth() / 2, source.getHeight() / 2, false, juce::SoftwareImageType());
    const juce::Image::BitmapData in (source, juce::Image::BitmapData::readOnly);
    juce::Image::BitmapData out (result, juce::Image::BitmapData::writeOnly);

    // Colours are multiplied by their opacity, so the average of the bytes is right at soft edges too.
    for (int y = 0; y < out.height; ++y)
        for (int x = 0; x < out.width; ++x)
            for (int c = 0; c < 4; ++c)
            {
                const auto at = [&] (int dx, int dy) { return (int) in.getPixelPointer (2 * x + dx, 2 * y + dy)[c]; };
                out.getPixelPointer (x, y)[c] = (juce::uint8) ((at (0, 0) + at (1, 0) + at (0, 1) + at (1, 1) + 2) / 4);
            }

    return result;
}

juce::Point<float> pictureSize (bool isAmp)             { return isAmp ? juce::Point<float> (260.0f, 90.0f) : juce::Point<float> (180.0f, 150.0f); }
}

//==============================================================================
AddButton::AddButton() : juce::Button ("Add")
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void AddButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto area = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (colour::raised.brighter (down ? 0.15f : 0.0f));
    g.fillRoundedRectangle (area, 0.5f * area.getHeight());
    g.setColour (highlighted ? colour::accent : colour::line.brighter (0.3f));
    g.drawRoundedRectangle (area, 0.5f * area.getHeight(), 1.0f);
    g.setColour (highlighted ? colour::accent : colour::text);
    g.setFont (Look::label (16.0f));

    // A plus and the text, together in the middle
    constexpr float plus = 9.0f, space = 6.0f;
    const auto words = juce::GlyphArrangement::getStringWidth (Look::label (16.0f), getButtonText());
    auto row = area.withSizeKeepingCentre (plus + space + words + 2.0f, area.getHeight());
    const auto sign = row.removeFromLeft (plus).withSizeKeepingCentre (plus, plus);
    if (changes)
    {
        // One arrow to the right above one to the left
        juce::Path arrows;
        for (const auto way : { 1.0f, -1.0f })
        {
            const auto y = sign.getCentreY() - 2.8f * way, tip = sign.getCentreX() + 5.0f * way;
            arrows.startNewSubPath (sign.getCentreX() - 5.0f * way, y);
            arrows.lineTo (tip, y);
            arrows.startNewSubPath (tip - 2.8f * way, y - 2.6f);
            arrows.lineTo (tip, y);
            arrows.lineTo (tip - 2.8f * way, y + 2.6f);
        }
        g.strokePath (arrows, juce::PathStrokeType (1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
    else
    {
        g.fillRect (sign.withSizeKeepingCentre (plus, 1.6f));
        g.fillRect (sign.withSizeKeepingCentre (1.6f, plus));
    }
    row.removeFromLeft (space);
    g.drawText (getButtonText(), row, juce::Justification::centredLeft, false);
}

//==============================================================================
Dropdown::Dropdown (const juce::String& title) : juce::Button (title)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    onClick = [this] { createMenu().showMenuAsync (juce::PopupMenu::Options().withTargetComponent (*this).withMinimumWidth (getWidth()).withDeletionCheck (*this)); };
}

void Dropdown::setChoices (const juce::StringArray& wanted)
{
    choices = wanted;
    setChosen (0);
}

void Dropdown::setChosen (int index)
{
    chosen = index;
    setTitle (getName() + ": " + choices[chosen]);
    repaint();
}

int Dropdown::getNeededWidth (int height) const
{
    auto longest = 0;
    for (const auto& choice : choices)
        longest = juce::jmax (longest, Look::widthFor (choice, height));
    return longest + 14;            // the chevron
}

juce::PopupMenu Dropdown::createMenu()
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
    for (int i = 0; i < choices.size(); ++i)
        menu.addItem (choices[i], true, i == chosen, [this, i] { setChosen (i); if (onChange) onChange(); });
    return menu;
}

void Dropdown::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    getLookAndFeel().drawButtonBackground (g, *this, {}, highlighted, down);
    auto area = getLocalBounds().withTrimmedLeft (10);
    const auto centre = area.removeFromRight (24).toFloat().getCentre();
    juce::Path chevron;
    chevron.startNewSubPath (centre.translated (-4.0f, -2.0f));
    chevron.lineTo (centre.translated (0.0f, 2.0f));
    chevron.lineTo (centre.translated (4.0f, -2.0f));
    g.setColour (highlighted ? colour::accent : colour::text);
    g.strokePath (chevron, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setFont (Look::label (15.0f));
    g.drawText (choices[chosen], area, juce::Justification::centredLeft, true);
}

//==============================================================================
AddPanel::Item::Item (const juce::String& i, const juce::String& name, const juce::String& words, juce::Colour c, bool amp)
    : juce::Button (name), id (i), description (words), type (findGearType (i) != nullptr ? *findGearType (i) : GearType {}), colour (c), isAmp (amp)
{
    setTitle (name + ", " + description.toLowerCase());
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void AddPanel::Item::setInUse (bool wanted)
{
    if (std::exchange (inUse, wanted) == wanted)
        return;

    setTitle (getName() + ", " + description.toLowerCase() + (inUse ? ", in use" : ""));
    repaint();
}

void AddPanel::Item::setPointedAt (bool wanted)
{
    if (std::exchange (pointedAt, wanted) != wanted)
        repaint();
}

void AddPanel::Item::setLoadShown (bool wanted)
{
    if (std::exchange (loadShown, wanted) != wanted)
        repaint();
}

void AddPanel::Item::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto box = getLocalBounds().toFloat().reduced (1.0f);
    g.setColour (highlighted || down ? colour::line.brighter (down ? 0.15f : 0.0f) : colour::strip);
    g.fillRoundedRectangle (box, 8.0f);

    if (inUse)
    {
        g.setColour (colour::accent.withAlpha (0.2f));
        g.fillRoundedRectangle (box, 8.0f);
        g.setColour (colour::accent);
        g.drawRoundedRectangle (box, 8.0f, 2.0f);
    }

    if (pointedAt)          // inside the other frame, because it can have both
    {
        g.setColour (colour::text);
        g.drawRoundedRectangle (box.reduced (inUse ? 3.0f : 0.0f), inUse ? 6.0f : 8.0f, 1.5f);
    }

    auto area = box.reduced (10.0f, 8.0f);
    auto words = area.removeFromBottom (wordsHeight);
    const auto most = pictureSize (isAmp);
    const auto place = area.withSizeKeepingCentre (juce::jmin (most.x, area.getWidth()), juce::jmin (most.y, area.getHeight()));

    if (picture.isValid())
    {
        g.setOpacity (1.0f);                // not that of the background
        g.setImageResamplingQuality (juce::Graphics::lowResamplingQuality);         // copies it: it was made for these pixels
        const auto size = juce::Point<int> (picture.getWidth(), picture.getHeight()).toFloat() / pictureDetail;
        const auto corner = toWholePixel (*this, place.getCentre() - size * 0.5f);
        g.drawImageTransformed (picture, juce::AffineTransform::scale (1.0f / pictureDetail).translated (corner));
    }
    else
    {
        g.setColour (colour.withAlpha (0.35f));
        g.fillRoundedRectangle (isAmp ? place : place.withSizeKeepingCentre (0.55f * place.getHeight(), place.getHeight()), 4.0f);
    }

    g.setColour (highlighted ? colour::accent : colour::text);
    g.setFont (Look::label (21.0f));
    g.drawText (getName(), words.removeFromTop (26.0f), juce::Justification::centred, true);
    g.setColour (colour::dim);
    g.setFont (Look::label (15.0f));
    g.drawFittedText (description, words.toNearestInt(), juce::Justification::centredTop, 1, 0.8f);

    if (loadShown)
    {
        // On a ground of its own, because it can lie over the picture.
        const auto place = box.reduced (6.0f).removeFromTop (20.0f).removeFromRight (50.0f);
        g.setColour (colour::floor.withAlpha (0.88f));
        g.fillRoundedRectangle (place, 4.0f);
        g.setColour (colour::text);
        g.drawText (juce::String (type.load, 1) + " %", place, juce::Justification::centred, false);
    }
}

//==============================================================================
AddPanel::AddPanel (Plugin& p) : plugin (p)
{
    const auto add = [this] (Grid& grid, const auto& type)
    {
        auto& item = *grid.items.emplace_back (std::make_unique<Item> (type.id, type.name, type.description, type.colour, grid.slot >= 0));
        item.setWantsKeyboardFocus (false);         // it stays with the search
        item.onClick = [this, &item, slot = grid.slot]
        {
            const auto& all = grids[(size_t) slot + 1].items;
            pointAt (slot + 1, (int) std::distance (all.begin(), std::find_if (all.begin(), all.end(), [&item] (const auto& each) { return each.get() == &item; })), false);    // nothing moves under the mouse

            if (slot >= 0 && onAmp)
                onAmp (slot, item.id);
            else if (slot < 0 && onPedal)
                onPedal (item.id);
        };
        grid.content.addAndMakeVisible (item);
    };

    for (size_t i = 0; i < grids.size(); ++i)
    {
        auto& grid = grids[i];
        grid.slot = (int) i - 1;

        if (grid.slot < 0)
            for (const auto& type : pedalTypes())
                add (grid, type);
        else
            for (const auto& type : ampTypes())
                add (grid, type);

        grid.viewport.setViewedComponent (&grid.content, false);
        grid.viewport.setScrollBarsShown (true, false);
        grid.viewport.setScrollBarThickness (scrollBar);
        grid.viewport.getVerticalScrollBar().setColour (juce::ScrollBar::thumbColourId, colour::dim.withAlpha (0.6f));
        grid.viewport.setWantsKeyboardFocus (false);
        addChildComponent (grid.viewport);
    }

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        const auto id = AmpRig::slotID (slot) + "_pan";
        auto pan = std::make_unique<WithMenu<juce::Slider>> (juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox);
        setTarget (*pan, "parameter:" + id);
        pan->setTitle (plugin.params.getParameter (id)->getName (64));
        pan->setTooltip ("Where this amp plays, from left to right. Several amps need stereo for it: in mono each plays into the next one");
        pan->setMouseDragSensitivity (220);
        addChildComponent (*pan);
        attachments[(size_t) slot] = std::make_unique<ParameterState::SliderAttachment> (plugin.params, id, *pan);
        pan->setDoubleClickReturnValue (true, 0.0);
        pan->onValueChange = [this, slot] { repaint (titleBounds (slot)); };
        pans[(size_t) slot] = std::move (pan);

        auto& remove = removes[(size_t) slot];
        remove.setButtonText ("Remove");
        remove.setTitle ("Remove " + AmpRig::slotName (slot));
        remove.setTooltip ("Takes this amp out");
        remove.setMouseCursor (juce::MouseCursor::PointingHandCursor);
        remove.setWantsKeyboardFocus (false);
        // A second click on an amp takes it out.
        remove.onClick = [this, slot] { if (const auto id = plugin.getAmps().get()[(size_t) slot].amp; id.isNotEmpty() && onAmp) onAmp (slot, id); };
        addChildComponent (remove);
    }

    search.setTitle ("Search");
    search.setFont (Look::label (17.0f));
    Look::makeRound (search);
    search.setIndents (10, 5);
    search.setInputRestrictions (40);
    search.onTextChange = [this] { list(); };
    search.addKeyListener (this);
    addAndMakeVisible (search);

    sort.setChoices ({ "Alphabetical", "Type", "CPU load" });
    sort.setTooltip ("Sorts the list. CPU load: the leanest first, in percent of one processor core on the computer where we measured it");
    for (auto* menu : { &filter, &sort })
    {
        menu->onChange = [this] { list(); search.grabKeyboardFocus(); };
        addAndMakeVisible (*menu);
    }

    for (auto* button : std::initializer_list<juce::Button*> { &filter, &sort, &removeAll, &reset, &cross })
        button->setWantsKeyboardFocus (false);

    removeAll.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    removeAll.onClick = [this] { takeAllOut(); };
    addAndMakeVisible (removeAll);
    reset.setTooltip ("Back to what was here when this opened");
    reset.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    reset.onClick = [this] { plugin.history.backToMark(); };
    addAndMakeVisible (reset);
    cross.onClick = [this] { if (onClose) onClose(); };
    addAndMakeVisible (cross);
}

AddPanel::~AddPanel() = default;

void AddPanel::open (Kind wanted)
{
    if (isVisible() && kind == wanted)
        return;

    kind = wanted;
    setTitle (kind == Kind::pedals ? "Pedals" : "Amps");
    removeAll.setTooltip (kind == Kind::pedals ? "Takes all pedals out" : "Takes all amps out");
    plugin.history.mark();

    for (auto& grid : grids)
        grid.viewport.setVisible (isShown (grid));

    juce::StringArray types { kind == Kind::pedals ? "All pedals" : "All amps" };
    types.addArray (kind == Kind::pedals ? pedalTypeNames() : ampTypeNames());
    filter.setChoices (types);
    search.setTextToShowWhenEmpty (kind == Kind::pedals ? "Search pedals" : "Search amps", colour::dim);

    setVisible (true);
    resized();              // amps have a second row above them
    setSearch ({});
    update();
    search.grabKeyboardFocus();
    startTimerHz (30);
}

void AddPanel::close()
{
    if (! isVisible())
        return;

    setVisible (false);
    stopTimer();
    plugin.history.unmark();
}

void AddPanel::update()
{
    if (! isVisible())
        return;

    for (auto& grid : grids)
        for (auto& item : grid.items)
            item->setInUse (isInUse (item->id, grid.slot));

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        getRemove (slot).setVisible (kind == Kind::amps);
        getRemove (slot).setEnabled (plugin.getAmps().get()[(size_t) slot].amp.isNotEmpty());
        repaint (titleBounds (slot));
    }

    removeAll.setEnabled (isAnyInUse());
    refresh();
}

void AddPanel::refresh()
{
    if (! isVisible())
        return;

    reset.setEnabled (plugin.history.hasChangedSinceMark());
    const auto& amps = plugin.getAmps();
    const auto several = kind == Kind::amps && AmpRig::count (amps.get()) > 1;

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        auto& pan = getPan (slot);

        const auto shows = several && amps.get()[(size_t) slot].amp.isNotEmpty();

        if (pan.isVisible() == shows && pan.isEnabled() == amps.canPan())
            continue;

        pan.setVisible (shows);
        pan.setEnabled (amps.canPan());
        repaint (titleBounds (slot));
    }
}

bool AddPanel::isInUse (const juce::String& id, int slot) const
{
    return slot >= 0 ? plugin.getAmps().get()[(size_t) slot].amp == id : plugin.getBoard().getOrder().contains (id);
}

bool AddPanel::isAnyInUse() const
{
    if (kind == Kind::amps)
        return ! plugin.getAmps().isEmpty();

    auto order = plugin.getBoard().getOrder();
    order.removeString (AmpRig::id);
    return ! order.isEmpty();
}

/** All in one go, so that it is one step to undo. */
void AddPanel::takeAllOut()
{
    if (kind == Kind::pedals)
    {
        // The amps stay, and so does their place.
        const auto hasAmps = plugin.getBoard().getOrder().contains (AmpRig::id);
        plugin.setBoard (hasAmps ? juce::StringArray (AmpRig::id) : juce::StringArray());
        return;
    }

    // Backwards, so that the page behind ends at the first slot
    for (int slot = AmpRig::slots; --slot >= 0;)
        getRemove (slot).onClick();
}

//==============================================================================
void AddPanel::list()
{
    const auto& names = kind == Kind::pedals ? pedalTypeNames() : ampTypeNames();
    const auto typed = search.getText();
    const auto wanted = filter.getChosen() > 0 ? names[filter.getChosen() - 1] : juce::String();
    const auto comesFirst = [this, &names] (const auto& a, const auto& b)
    {
        if (sort.getChosen() == byLoad && ! juce::exactlyEqual (a->type.load, b->type.load))
            return a->type.load < b->type.load;
        if (const auto x = names.indexOf (a->type.types[0]), y = names.indexOf (b->type.types[0]); sort.getChosen() == byType && x != y)
            return x < y;
        return plain (a->getName()).compareNatural (plain (b->getName())) < 0;
    };

    for (auto& grid : grids)
    {
        if (! isShown (grid))
            continue;

        const auto ofType = [&wanted] (const Item& item) { return wanted.isEmpty() || item.type.types.contains (wanted); };
        const auto named = [&] (const Item& item) { return ofType (item) && containsWords (item.getName(), typed); };
        // If nothing has that name, it may be what the pedal does.
        const auto byNameOnly = std::any_of (grid.items.begin(), grid.items.end(), [&named] (const auto& item) { return named (*item); });
        const auto fits = [&] (const auto& item) { return byNameOnly ? named (*item) : ofType (*item) && containsWords (item->description + " " + item->type.types.joinIntoString (" "), typed); };

        std::sort (grid.items.begin(), grid.items.end(), comesFirst);
        const auto end = std::stable_partition (grid.items.begin(), grid.items.end(), fits);
        grid.shown = (int) std::distance (grid.items.begin(), end);

        for (int i = 0; i < (int) grid.items.size(); ++i)
        {
            auto& item = *grid.items[(size_t) i];
            item.setVisible (i < grid.shown);
            item.setLoadShown (sort.getChosen() == byLoad);
        }

        arrange (grid);
        grid.viewport.setViewPosition (0, 0);
    }

    pointAt (kind == Kind::pedals ? 0 : 1, 0);
    repaint();
}

void AddPanel::setSearch (const juce::String& text)
{
    search.setText (text, false);
    list();
}

AddPanel::Item* AddPanel::getPointedAt()
{
    auto& grid = grids[pointedGrid];
    return juce::isPositiveAndBelow (pointedItem, grid.shown) ? grid.items[(size_t) pointedItem].get() : nullptr;
}

void AddPanel::pointAt (int gridIndex, int index, bool scrolls)
{
    pointedGrid = (size_t) gridIndex;
    pointedItem = index;
    auto* now = getPointedAt();

    for (auto& grid : grids)
        for (auto& item : grid.items)
            item->setPointedAt (item.get() == now);

    if (now == nullptr || ! scrolls)
        return;

    // Into view, if it is not there yet
    auto& view = grids[pointedGrid].viewport;
    const auto area = view.getViewArea();
    if (now->getY() < area.getY())
        view.setViewPosition (0, now->getY());
    else if (now->getBottom() > area.getBottom())
        view.setViewPosition (0, now->getBottom() - area.getHeight());
}

bool AddPanel::move (const juce::KeyPress& key)
{
    if (! isVisible() || key.getModifiers().isAnyModifierKeyDown())
        return false;

    const auto is = [&key] (int code) { return key.isKeyCode (code); };
    const auto& grid = grids[pointedGrid];

    if (is (juce::KeyPress::returnKey))
    {
        if (auto* item = getPointedAt())
            item->onClick();
    }
    else if (is (juce::KeyPress::upKey) || is (juce::KeyPress::downKey))
    {
        const auto isUp = is (juce::KeyPress::upKey);
        const auto lastRow = (grid.shown - 1) / grid.columns;

        // The last row can be shorter than the one above.
        if (isUp ? pointedItem >= grid.columns : pointedItem / grid.columns < lastRow)
            pointAt ((int) pointedGrid, juce::jmin (grid.shown - 1, pointedItem + (isUp ? -grid.columns : grid.columns)));
    }
    else if (is (juce::KeyPress::leftKey) || is (juce::KeyPress::rightKey))
    {
        const auto isLeft = is (juce::KeyPress::leftKey);
        const auto column = pointedItem % grid.columns, row = pointedItem / grid.columns;
        const auto atEdge = isLeft ? column == 0 : column == grid.columns - 1 || pointedItem == grid.shown - 1;

        if (kind == Kind::amps && atEdge)
        {
            // Over to the same row of the amp beside it. All show the same amps.
            const auto beside = (int) pointedGrid + (isLeft ? -1 : 1);
            if (beside >= 1 && beside <= AmpRig::slots && grid.shown > 0)
                pointAt (beside, juce::jmin (grid.shown - 1, row * grid.columns + (isLeft ? grid.columns - 1 : 0)));
        }
        else if (juce::isPositiveAndBelow (pointedItem + (isLeft ? -1 : 1), grid.shown))
        {
            pointAt ((int) pointedGrid, pointedItem + (isLeft ? -1 : 1));
        }
    }
    else
    {
        return false;
    }

    return true;
}

bool AddPanel::keyPressed (const juce::KeyPress& key)
{
    if (move (key))
        return true;

    const auto letter = key.getTextCharacter();
    const auto isBack = key.isKeyCode (juce::KeyPress::backspaceKey);
    if (! isVisible() || search.hasKeyboardFocus (true) || key.getModifiers().isCtrlDown() || key.getModifiers().isCommandDown() || key.getModifiers().isAltDown() || (letter < 32 && ! isBack) || letter == 127)
        return false;

    setSearch (isBack ? search.getText().dropLastCharacters (1) : search.getText() + juce::String::charToString (letter));
    search.moveCaretToEnd();
    search.grabKeyboardFocus();
    return true;
}

/** Before the search gets it. */
bool AddPanel::keyPressed (const juce::KeyPress& key, juce::Component*)
{
    if (move (key))
        return true;

    // These belong to the window: Esc closes, and in the app the others undo.
    const auto isUndo = key.getModifiers().isCommandDown() && (key.isKeyCode ('z') || key.isKeyCode ('Z') || key.isKeyCode ('y') || key.isKeyCode ('Y'));
    auto* window = findParentComponentOfClass<juce::AudioProcessorEditor>();
    return (isUndo || key.isKeyCode (juce::KeyPress::escapeKey)) && window != nullptr && window->keyPressed (key);
}

/** As many side by side as have room. */
void AddPanel::arrange (Grid& grid)
{
    const auto isAmp = grid.slot >= 0;
    const auto wide = juce::jmax (0, grid.viewport.getWidth() - scrollBar - 4), least = isAmp ? ampWidth : pedalWidth, height = isAmp ? ampHeight : pedalHeight;
    const auto columns = grid.columns = juce::jmax (1, (wide + gap) / (least + gap));
    const auto count = grid.shown;

    for (int i = 0; i < count; ++i)
    {
        // Edges from the whole width, so that nothing is left over at the right.
        const auto column = i % columns, left = column * (wide + gap) / columns, right = (column + 1) * (wide + gap) / columns - gap;
        grid.items[(size_t) i]->setBounds (left, i / columns * (height + gap), juce::jmax (0, right - left), height);
    }

    grid.content.setSize (wide, (count + columns - 1) / columns * (height + gap));
}

int AddPanel::headerHeight() const
{
    return toolsHeight + (kind == Kind::amps ? titlesHeight : 0);
}

juce::Rectangle<int> AddPanel::titleBounds (int slot) const
{
    // As wide as the blocks below it
    const auto left = slot * getWidth() / AmpRig::slots + inset, right = (slot + 1) * getWidth() / AmpRig::slots - 8 - scrollBar;
    return juce::Rectangle<int>::leftTopRightBottom (left, toolsHeight, right, toolsHeight + titlesHeight);
}

juce::String AddPanel::titleOf (int slot) const
{
    const auto* type = findAmpType (plugin.getAmps().get()[(size_t) slot].amp);
    return AmpRig::slotName (slot) + (type != nullptr ? " (" + type->name + ")" : juce::String());
}

void AddPanel::resized()
{
    const auto widthOf = [] (const juce::TextButton& button) { return Look::widthFor (button.getButtonText(), 28); };
    auto header = getLocalBounds().removeFromTop (toolsHeight).withTrimmedRight (inset);
    cross.setBounds (header.removeFromRight (30).withSizeKeepingCentre (30, 30));
    header.removeFromRight (8);
    reset.setBounds (header.removeFromRight (widthOf (reset)).withSizeKeepingCentre (widthOf (reset), 28));
    header.removeFromRight (8);
    removeAll.setBounds (header.removeFromRight (widthOf (removeAll)).withSizeKeepingCentre (widthOf (removeAll), 28));
    header.removeFromLeft (inset);
    search.setBounds (header.removeFromLeft (220).withSizeKeepingCentre (220, 28));
    header.removeFromLeft (8);
    filter.setBounds (header.removeFromLeft (filter.getNeededWidth (28)).withSizeKeepingCentre (filter.getNeededWidth (28), 28));
    header.removeFromLeft (8);
    sort.setBounds (header.removeFromLeft (sort.getNeededWidth (28)).withSizeKeepingCentre (sort.getNeededWidth (28), 28));

    for (auto& grid : grids)
    {
        auto area = getLocalBounds().withTrimmedTop (headerHeight());
        if (grid.slot >= 0)
            area = area.withX (grid.slot * getWidth() / AmpRig::slots).withRight ((grid.slot + 1) * getWidth() / AmpRig::slots);

        grid.viewport.setBounds (area.withTrimmedLeft (inset).withTrimmedRight (4).withTrimmedTop (gap));
        arrange (grid);
    }

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        auto row = titleBounds (slot);
        const auto width = widthOf (removes[(size_t) slot]);
        getRemove (slot).setBounds (row.removeFromRight (width).withSizeKeepingCentre (width, 28));
        row.removeFromRight (panTextWidth);
        getPan (slot).setBounds (row.removeFromRight (panSize).withSizeKeepingCentre (panSize, panSize));
    }
}

void AddPanel::paint (juce::Graphics& g)
{
    g.fillAll (colour::raised);
    g.setColour (colour::line.brighter (0.2f));
    g.fillRect (0, toolsHeight - 1, getWidth(), 1);
    if (kind == Kind::amps)
        for (int slot = 1; slot < AmpRig::slots; ++slot)
            g.fillRect (slot * getWidth() / AmpRig::slots, toolsHeight, 1, getHeight());

    if (grids[kind == Kind::pedals ? 0 : 1].shown == 0)
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (19.0f));
        g.drawText ("Nothing fits", getLocalBounds().withTrimmedTop (headerHeight()).withHeight (80), juce::Justification::centred, false);
    }

    if (kind == Kind::pedals)
        return;

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        const auto row = titleBounds (slot);
        auto& pan = getPan (slot);
        g.setColour (colour::text);
        g.setFont (Look::label (21.0f));
        g.drawText (titleOf (slot), row.withRight (pan.isVisible() ? pan.getX() - 8 : getRemove (slot).getX() - 8), juce::Justification::centredLeft, true);

        if (! pan.isVisible())
            continue;

        g.setColour (pan.isEnabled() ? colour::text : colour::dim);
        g.setFont (Look::label (15.0f));
        g.drawText (plugin.params.getParameter (AmpRig::slotID (slot) + "_pan")->getCurrentValueAsText(), row.withLeft (pan.getRight() + 6).withRight (getRemove (slot).getX()), juce::Justification::centredLeft, false);
    }
}

//==============================================================================
bool AddPanel::makePictures (int count)
{
    // One pixel of a picture is one of the screen.
    const auto detail = pixelsPerUnit (*this);

    for (auto& grid : grids)
    {
        if (! isShown (grid))
            continue;

        for (auto& item : grid.items)
        {
            if ((item->picture.isValid() && juce::approximatelyEqual (item->pictureDetail, detail)) || ! item->isVisible() || ! item->getBounds().intersects (grid.viewport.getViewArea()))
                continue;

            auto& known = pictures->all[{ item->id, juce::roundToInt (1000.0f * detail) }];

            if (known.isNull())
            {
                if (--count < 0)
                    return true;

                known = makePicture (*item, detail);
            }

            item->picture = known;
            item->pictureDetail = detail;
            item->repaint();
        }
    }

    return false;
}

/** The real thing with its knobs, only smaller. */
juce::Image AddPanel::makePicture (const Item& item, float detail) const
{
    std::unique_ptr<PedalView> view;

    if (! item.isAmp)
        view = std::make_unique<PedalView> (plugin.params, item.id, plugin.getBoard().find (item.id)->createLayout(), item.id + "_on");
    else
        view = std::make_unique<PedalView> (plugin.params, AmpRig::slotID (0) + "_" + item.id, findAmpType (item.id)->createLayout(), AmpRig::slotID (0) + "_on");

    const auto box = view->body();
    const auto most = pictureSize (item.isAmp);
    // Twice as large, and then each pixel is the average of four: that is as fine as it gets.
    const auto size = 2.0f * detail * juce::jmin (most.x / box.getWidth(), most.y / box.getHeight());
    return halved (view->createComponentSnapshot (box.toNearestInt(), true, size, juce::SoftwareImageType()));
}
}
