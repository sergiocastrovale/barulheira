#include "AddPanel.h"
#include "ControlMenu.h"
#include "Look.h"
#include "PedalView.h"

namespace barulheira
{
namespace
{
constexpr int headerHeight = 50, inset = 14, gap = 10, scrollBar = 10;
constexpr int titleWidth = 48, panSize = 38;
constexpr int pedalWidth = 200, pedalHeight = 220, ampWidth = 240, ampHeight = 156;     // of a block. The width is the least
constexpr float wordsHeight = 46.0f;                    // the name, and a line below it
constexpr float pictureDetail = 2.0f;                   // pixels for each one of the layout, for large windows and fine screens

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
    g.drawText (getButtonText(), getLocalBounds(), juce::Justification::centred, false);
}

//==============================================================================
AddPanel::Item::Item (const juce::String& i, const juce::String& name, const juce::String& words, juce::Colour c, bool amp)
    : juce::Button (name), id (i), description (words), colour (c), isAmp (amp)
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

    auto area = box.reduced (10.0f, 8.0f);
    auto words = area.removeFromBottom (wordsHeight);
    const auto most = pictureSize (isAmp);
    const auto place = area.withSizeKeepingCentre (juce::jmin (most.x, area.getWidth()), juce::jmin (most.y, area.getHeight()));

    if (picture.isValid())
    {
        g.setOpacity (1.0f);                // not that of the background
        g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
        g.drawImage (picture, place, juce::RectanglePlacement::centred);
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
}

void AddPanel::Cross::paintButton (juce::Graphics& g, bool highlighted, bool down)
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

//==============================================================================
AddPanel::AddPanel (Plugin& p) : plugin (p)
{
    const auto add = [this] (Grid& grid, const auto& type)
    {
        auto& item = *grid.items.emplace_back (std::make_unique<Item> (type.id, type.name, type.description, type.colour, grid.slot >= 0));
        item.onClick = [this, &item, slot = grid.slot]
        {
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
        pan->setTooltip ("Where this amp plays, from left to right. Two amps need stereo for it: in mono the first plays into the second");
        pan->setMouseDragSensitivity (220);
        addChildComponent (*pan);
        attachments[(size_t) slot] = std::make_unique<ParameterState::SliderAttachment> (plugin.params, id, *pan);
        pan->setDoubleClickReturnValue (true, 0.0);
        pan->onValueChange = [this, slot] { repaint (titleBounds (slot)); };
        pans[(size_t) slot] = std::move (pan);
    }

    reset.setTooltip ("Back to what was here when this opened");
    reset.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    reset.onClick = [this] { plugin.history.backToMark(); };
    addAndMakeVisible (reset);
    cross.setMouseCursor (juce::MouseCursor::PointingHandCursor);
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
    plugin.history.mark();

    for (auto& grid : grids)
    {
        grid.viewport.setVisible (isShown (grid));
        grid.viewport.setViewPosition (0, 0);
    }

    setVisible (true);
    update();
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

    refresh();
}

void AddPanel::refresh()
{
    if (! isVisible())
        return;

    reset.setEnabled (plugin.history.hasChangedSinceMark());
    const auto& amps = plugin.getAmps();
    const auto both = kind == Kind::amps && AmpRig::count (amps.get()) == AmpRig::slots;

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        auto& pan = getPan (slot);

        if (pan.isVisible() == both && pan.isEnabled() == amps.canPan())
            continue;

        pan.setVisible (both);
        pan.setEnabled (amps.canPan());
        repaint (titleBounds (slot));
    }
}

bool AddPanel::isInUse (const juce::String& id, int slot) const
{
    return slot >= 0 ? plugin.getAmps().get()[(size_t) slot].amp == id : plugin.getBoard().getOrder().contains (id);
}

//==============================================================================
/** As many side by side as have room. */
void AddPanel::arrange (Grid& grid)
{
    const auto isAmp = grid.slot >= 0;
    const auto wide = juce::jmax (0, grid.viewport.getWidth() - scrollBar - 4), least = isAmp ? ampWidth : pedalWidth, height = isAmp ? ampHeight : pedalHeight;
    const auto columns = juce::jmax (1, (wide + gap) / (least + gap));
    const auto count = (int) grid.items.size();

    for (int i = 0; i < count; ++i)
    {
        // Edges from the whole width, so that nothing is left over at the right.
        const auto column = i % columns, left = column * (wide + gap) / columns, right = (column + 1) * (wide + gap) / columns - gap;
        grid.items[(size_t) i]->setBounds (left, i / columns * (height + gap), juce::jmax (0, right - left), height);
    }

    grid.content.setSize (wide, (count + columns - 1) / columns * (height + gap));
}

juce::Rectangle<int> AddPanel::titleBounds (int slot) const
{
    return juce::Rectangle<int> (slot * getWidth() / AmpRig::slots + inset, 0, titleWidth + panSize + 60, headerHeight - 1);
}

void AddPanel::resized()
{
    auto header = getLocalBounds().removeFromTop (headerHeight).withTrimmedRight (inset);
    cross.setBounds (header.removeFromRight (30).withSizeKeepingCentre (30, 30));
    header.removeFromRight (8);
    reset.setBounds (header.removeFromRight (70).withSizeKeepingCentre (70, 28));

    for (auto& grid : grids)
    {
        auto area = getLocalBounds().withTrimmedTop (headerHeight);
        if (grid.slot >= 0)
            area = area.withX (grid.slot * getWidth() / AmpRig::slots).withRight ((grid.slot + 1) * getWidth() / AmpRig::slots);

        grid.viewport.setBounds (area.withTrimmedLeft (inset).withTrimmedRight (4).withTrimmedTop (gap));
        arrange (grid);
    }

    for (int slot = 0; slot < AmpRig::slots; ++slot)
        getPan (slot).setBounds (titleBounds (slot).withTrimmedLeft (titleWidth).withWidth (panSize).withSizeKeepingCentre (panSize, panSize));
}

void AddPanel::paint (juce::Graphics& g)
{
    g.fillAll (colour::raised);
    g.setColour (colour::line.brighter (0.2f));
    g.fillRect (0, headerHeight - 1, getWidth(), 1);

    if (kind == Kind::pedals)
        return;

    g.fillRect (getWidth() / AmpRig::slots, 0, 1, getHeight());

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        const auto area = titleBounds (slot);
        auto& pan = getPan (slot);
        g.setColour (colour::text);
        g.setFont (Look::label (21.0f));
        g.drawText (slot == 0 ? "Left" : "Right", area.withWidth (titleWidth), juce::Justification::centredLeft, false);

        if (! pan.isVisible())
            continue;

        g.setColour (pan.isEnabled() ? colour::text : colour::dim);
        g.setFont (Look::label (15.0f));
        g.drawText (plugin.params.getParameter (AmpRig::slotID (slot) + "_pan")->getCurrentValueAsText(), area.withTrimmedLeft (titleWidth + panSize + 6), juce::Justification::centredLeft, false);
    }
}

//==============================================================================
bool AddPanel::makePictures (int count)
{
    for (auto& grid : grids)
    {
        if (! isShown (grid))
            continue;

        for (auto& item : grid.items)
        {
            if (item->picture.isValid() || ! item->getBounds().intersects (grid.viewport.getViewArea()))
                continue;

            auto& known = pictures->all[item->id];

            if (known.isNull())
            {
                if (--count < 0)
                    return true;

                known = makePicture (*item);
            }

            item->picture = known;
            item->repaint();
        }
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
    const auto most = pictureSize (item.isAmp);
    const auto size = pictureDetail * juce::jmin (most.x / box.getWidth(), most.y / box.getHeight());
    return view->createComponentSnapshot (box.toNearestInt(), true, size, juce::SoftwareImageType());
}
}
