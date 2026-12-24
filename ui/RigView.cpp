#include "RigView.h"
#include "CabPictures.h"
#include "UiAssets.h"

namespace barulheira
{
namespace
{
constexpr int margin = 20, nameHeight = 40, controlsHeight = 104, listHeight = 34, listWidth = 280, dialWidth = 90, dialGap = 18;
// The page of the amps: tabs, list, amp, and the row with Level and Pan, which keeps away from the chain below it.
constexpr int tabsHeight = 40, tabWidth = 220, ampListHeight = 30, aboveHeight = ampListHeight + 14, dialHeight = 78, belowHeight = dialHeight + 24;
constexpr double slideMs = 280.0;
constexpr int cabWidth = 700;                               // of the column of a single cabinet
constexpr float ampWidth = 928.0f, ampHeight = 320.0f;       // of the box, at most
constexpr float cabHeight = 296.0f;                         // of the box

const CabPicture& pictureOf (CabType::Picture p)
{
    switch (p)
    {
        case CabType::Picture::twoByTwelve:     return cab2x12;
        case CabType::Picture::oneByTwelve:     return cab1x12;
        case CabType::Picture::oneByFifteen:    return cab1x15;
        case CabType::Picture::oneByTen:        return cab1x10;
        case CabType::Picture::fourByTwelve:    break;
    }

    return cab4x12;
}

/** A choice between a few words, side by side. */
class Words final : public juce::Component
{
public:
    Words (Plugin& plugin, const juce::String& parameterID)
        : parameter (dynamic_cast<juce::AudioParameterChoice&> (*plugin.params.getParameter (parameterID))),
          attachment (parameter, [this] (float value) { show (juce::roundToInt (value)); })
    {
        for (int i = 0; i < parameter.choices.size(); ++i)
        {
            auto& button = *buttons.emplace_back (std::make_unique<juce::TextButton> (parameter.choices[i]));
            button.setMouseCursor (juce::MouseCursor::PointingHandCursor);
            button.onClick = [this, i] { attachment.setValueAsCompleteGesture ((float) i); };
            addAndMakeVisible (button);
        }

        setTitle (parameter.getName (64));
        attachment.sendInitialUpdate();
    }

    void resized() override
    {
        auto area = getLocalBounds();
        const auto width = area.getWidth() / (int) buttons.size();
        for (auto& button : buttons)
            button->setBounds (area.removeFromLeft (width).reduced (2, 0));
    }

private:
    void show (int chosen)
    {
        for (size_t i = 0; i < buttons.size(); ++i)
            buttons[i]->setToggleState ((int) i == chosen, juce::dontSendNotification);
    }

    juce::AudioParameterChoice& parameter;
    std::vector<std::unique_ptr<juce::TextButton>> buttons;
    juce::ParameterAttachment attachment;
};
}

/** A button that shows the choice and opens a list. */
class RigView::List final : public juce::Button
{
public:
    List() : juce::Button (juce::String())                      { setMouseCursor (juce::MouseCursor::PointingHandCursor); }

    void paintButton (juce::Graphics& g, bool highlighted, bool down) override
    {
        const auto area = getLocalBounds().toFloat().reduced (0.5f);
        g.setColour (colour::raised.brighter (down ? 0.15f : highlighted && isEnabled() ? 0.08f : 0.0f));
        g.fillRoundedRectangle (area, 6.0f);
        g.setColour (colour::line.brighter (0.2f));
        g.drawRoundedRectangle (area, 6.0f, 1.0f);

        g.setColour (isEnabled() ? colour::text : colour::dim);
        g.setFont (Look::label (17.0f));
        g.drawFittedText (getButtonText(), getLocalBounds().withTrimmedLeft (12).withTrimmedRight (30), juce::Justification::centredLeft, 1, 0.8f);

        juce::Path arrow;
        const auto tip = juce::Point<float> (area.getRight() - 16.0f, area.getCentreY() + 3.0f);
        arrow.startNewSubPath (tip.translated (-5.0f, -5.0f));
        arrow.lineTo (tip);
        arrow.lineTo (tip.translated (5.0f, -5.0f));
        g.setColour (isEnabled() ? colour::accent : colour::line);
        g.strokePath (arrow, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
};

/** Tells what is in a slot and brings it to the front. */
class RigView::Tab final : public juce::Button
{
public:
    Tab() : juce::Button (juce::String())                       { setMouseCursor (juce::MouseCursor::PointingHandCursor); }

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

struct RigView::Slot
{
    Slot (Plugin& p, const juce::String& id)
        : level (p, "Level", id + "_level", {}, "How loud this amp is"),
          pan (p, "Pan", id + "_pan", {}, "Where this amp plays, from left to right. Two amps need stereo for it: in mono the first plays into the second"),
          mic (p, id + "_mic"),
          position (p, "Position", id + "_position", {}, "From the middle of the cone, which is bright, to its edge, which is dark"),
          distance (p, "Distance", id + "_distance", {}, "From the microphone to the speaker. Close up there is more bass"),
          lowCut (p, "Low Cut", id + "_lowcut", {}, "Takes away what is below"),
          highCut (p, "High Cut", id + "_highcut", {}, "Takes away what is above") {}

    std::array<Dial*, 2> micDials()                             { return { &position, &distance }; }

    juce::String ampID;                     // of the view
    std::unique_ptr<PedalView> amp;
    Tab tab;
    List list;
    juce::TextButton load { "Load IR" };
    Dial level, pan;
    Words mic;
    Dial position, distance, lowCut, highCut;
    float shownPosition = -1.0f;
};

//==============================================================================
RigView::RigView (Plugin& p) : plugin (p)
{
    const auto load = [this] (const char* data, int size) { cabs.emplace_back (juce::ImageFileFormat::loadFrom (data, (size_t) size)); };
    load (UiAssets::cab_4x12_png, UiAssets::cab_4x12_pngSize);
    load (UiAssets::cab_2x12_png, UiAssets::cab_2x12_pngSize);
    load (UiAssets::cab_1x12_png, UiAssets::cab_1x12_pngSize);
    load (UiAssets::cab_1x15_png, UiAssets::cab_1x15_pngSize);
    load (UiAssets::cab_1x10_png, UiAssets::cab_1x10_pngSize);

    stage.setComponentID ("stage");
    stage.setInterceptsMouseClicks (false, true);
    addChildComponent (stage);
    previous.onClick = [this] { step (-1); };
    next.onClick = [this] { step (1); };
    addChildComponent (previous);
    addChildComponent (next);

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *(slots[(size_t) i] = std::make_unique<Slot> (plugin, AmpRig::slotID (i)));
        slot.tab.onClick = [this, i] { showSlot (i); };
        slot.list.setTitle (AmpRig::slotName (i));
        slot.list.onClick = [this, i] { section == Section::amps ? showAmps (i) : showCabs (i); };

        slot.load.setTooltip ("Load an impulse response of your own, a recording of a cabinet");
        slot.load.setMouseCursor (juce::MouseCursor::PointingHandCursor);
        slot.load.onClick = [this, i] { loadFile (i); };

        for (auto* part : std::initializer_list<juce::Component*> { &slot.tab, &slot.list, &slot.load, &slot.level, &slot.pan, &slot.mic, &slot.position, &slot.distance, &slot.lowCut, &slot.highCut })
            addChildComponent (part);
    }
}

RigView::~RigView() = default;

juce::Button& RigView::getTab (int slot)                        { return slots[(size_t) slot]->tab; }
juce::Button& RigView::getList (int slot)                       { return slots[(size_t) slot]->list; }
PedalView* RigView::getAmp (int slot) const                     { return slots[(size_t) slot]->amp.get(); }

void RigView::setSection (Section wanted)
{
    section = wanted;
    setTitle (section == Section::amps ? "Amps" : "Cabinets");
    message.clear();
    finishMoving();
    arrange();
}

void RigView::showSlot (int slot)
{
    finishMoving();
    shown = slot;
    arrange();
}

void RigView::step (int direction)
{
    const auto& types = ampTypes();
    const auto count = (int) types.size();
    const auto indexOf = [&types] (const juce::String& id) { return (int) std::distance (types.begin(), std::find_if (types.begin(), types.end(), [&id] (const AmpType& type) { return type.id == id; })); };

    // An empty slot stands before the first amp and after the last one.
    auto index = isLoaded (shown) ? indexOf (choiceOf (shown).amp) : direction > 0 ? -1 : count;
    do
        index = (index + direction + count) % count;
    while (types[(size_t) index].id == choiceOf (1 - shown).amp);

    arrowPressed = direction;
    plugin.setAmp (shown, types[(size_t) index].id);
}

void RigView::update()
{
    const auto pressed = std::exchange (arrowPressed, 0);

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *slots[(size_t) i];
        const auto& id = choiceOf (i).amp;

        if (std::exchange (slot.ampID, id) == id)
            continue;

        // A project or preset with an amp in the other slot only.
        if (! isLoaded (shown) && id.isNotEmpty())
        {
            finishMoving();
            shown = i;
        }

        const auto slides = pressed != 0 && i == shown && section == Section::amps;

        if (i == shown)
        {
            const auto from = offset;
            finishMoving();

            if (slides)
            {
                leaving = std::move (slot.amp);
                leavingBy = (float) -pressed * (float) stage.getWidth();
                offset = slideStart = from - leavingBy;
                slideBegan = 0;
                startTimerHz (60);
            }
        }

        slot.amp.reset();

        if (const auto* type = findAmpType (id))
        {
            const auto layout = type->createLayout();
            const auto box = layout.body();
            slot.amp = std::make_unique<PedalView> (plugin.params, AmpRig::slotID (i) + "_" + id, layout, AmpRig::slotID (i) + "_on",
                                                    juce::jmin (ampWidth / box.getWidth(), ampHeight / box.getHeight()));
            stage.addChildComponent (*slot.amp);
        }
    }

    // While they move, both are pictures that are only copied.
    if (isTimerRunning())
        for (auto* amp : { leaving.get(), slots[(size_t) shown]->amp.get() })
            if (amp != nullptr)
                amp->setBufferedToImage (true);

    if (leaving != nullptr)
        leaving->setInterceptsMouseClicks (false, false);

    arrange();
}

void RigView::timerCallback()
{
    const auto now = juce::Time::getMillisecondCounter();

    // Loading the amp took a while, so the clock starts here.
    if (slideBegan == 0)
        slideBegan = now;

    const auto left = 1.0 - (double) (now - slideBegan) / slideMs;

    if (left <= 0.0)
        return finishMoving();

    offset = slideStart * (float) (left * left * left);
    placeAmps();
}

void RigView::finishMoving()
{
    stopTimer();
    leaving.reset();
    offset = 0.0f;

    if (auto* amp = slots[(size_t) shown]->amp.get())
        amp->setBufferedToImage (false);

    placeAmps();
}

/** Puts the amp of the tab in front, and the one that leaves, where they are now. */
void RigView::placeAmps()
{
    const auto place = pictureBounds (shown).getCentre() - stage.getPosition().toFloat();

    for (const auto& [amp, x] : { std::pair { slots[(size_t) shown]->amp.get(), offset }, std::pair { leaving.get(), offset + leavingBy } })
        if (amp != nullptr)
            amp->setTopLeftPosition ((place + juce::Point<float> (x, 0.0f) - amp->body().getCentre()).roundToInt());
}

void RigView::refresh()
{
    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *slots[(size_t) i];

        if (slot.amp != nullptr)
            slot.amp->refresh();

        // The microphone moves in the picture.
        if (const auto now = plugin.params.getRawParameterValue (AmpRig::slotID (i) + "_position")->load(); ! juce::exactlyEqual (std::exchange (slot.shownPosition, now), now))
            if (section == Section::cabs)
                repaint (column (i));
    }

    const auto& amps = plugin.getAmps();
    for (auto& slot : slots)
        slot->pan.setEnabled (amps.canPan());

    if (const std::array now { amps.getSide (0), amps.getSide (1), (int) amps.getWiring() }; std::exchange (shownSides, now) != now)
        repaint();

    if (message.isNotEmpty() && juce::Time::getMillisecondCounter() > messageUntil)
    {
        message.clear();
        repaint();
    }
}

//==============================================================================
/** On the page of the cabinets. */
juce::Rectangle<int> RigView::column (int slot) const
{
    const auto page = getLocalBounds().reduced (margin, 0);
    const auto half = [&page, slot] (int width) { return slot == 0 ? page.withWidth (width) : page.withLeft (page.getRight() - width); };
    const auto both = isLoaded (0) && isLoaded (1);

    return both ? half (page.getWidth() / 2) : isLoaded (slot) ? page.withSizeKeepingCentre (cabWidth, page.getHeight()) : juce::Rectangle<int>();
}

juce::Rectangle<float> RigView::pictureBounds (int slot) const
{
    if (! isOnPage (slot))
        return {};

    if (section == Section::amps)
    {
        const auto* amp = slots[(size_t) slot]->amp.get();
        const auto box = amp != nullptr ? amp->body() : juce::Rectangle<float> (ampWidth, ampHeight);
        return getLocalBounds().withTrimmedTop (tabsHeight + aboveHeight).withTrimmedBottom (belowHeight).toFloat().withSizeKeepingCentre (box.getWidth(), box.getHeight());
    }

    auto area = column (slot).withTrimmedTop (nameHeight).withTrimmedBottom (controlsHeight).toFloat();
    area = area.removeFromLeft (area.getWidth() * 0.5f);
    const auto* cab = findCabType (choiceOf (slot).cab);
    const auto& box = pictureOf (cab != nullptr ? cab->picture : CabType::Picture::fourByTwelve).box;
    const auto scale = juce::jmin (cabHeight / box.getHeight(), (area.getWidth() - 14.0f) / box.getWidth());
    return (box.withZeroOrigin() * scale).withCentre (area.getCentre());
}

/** Puts everything in its place and hides what does not belong to this page. */
void RigView::arrange()
{
    if (getWidth() <= 0)
        return;

    const auto onAmps = section == Section::amps;
    const auto page = getLocalBounds().withTrimmedTop (tabsHeight);
    const auto ampRow = page.withTrimmedTop (aboveHeight).withTrimmedBottom (belowHeight);
    const auto dials = page.withTop (ampRow.getBottom() + 2).withHeight (dialHeight).withSizeKeepingCentre (2 * dialWidth + dialGap, dialHeight);

    stage.setBounds (page);
    stage.setVisible (onAmps);

    for (auto* arrow : { &previous, &next })
    {
        const auto x = arrow == &previous ? margin : getWidth() - margin - ArrowButton::size;
        arrow->setBounds (x, ampRow.getCentreY() - ArrowButton::size / 2, ArrowButton::size, ArrowButton::size);
        arrow->setVisible (onAmps);
    }

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *slots[(size_t) i];
        const auto& choice = choiceOf (i);
        const auto loaded = slot.amp != nullptr, inFront = onAmps && i == shown;
        const auto* cab = findCabType (choice.cab);
        const auto area = column (i);
        const auto name = loaded ? findAmpType (choice.amp)->name : juce::String();

        slot.tab.setButtonText (AmpRig::slotName (i) + ": " + (loaded ? name : "(empty)"));
        slot.tab.setToggleState (i == shown, juce::dontSendNotification);
        slot.tab.setBounds (getWidth() / 2 + (i == 0 ? -tabWidth - 2 : 2), 6, tabWidth, tabsHeight - 6);
        slot.tab.setVisible (onAmps);

        // The list, with the button for files beside it on the page of the cabinets
        auto below = area.withTop (area.getBottom() - controlsHeight).reduced (10, 0);
        slot.list.setButtonText (onAmps ? (loaded ? name : "Empty")
                                        : (cab != nullptr ? cab->name : choice.file != nullptr ? choice.file->getName() : "No cabinet"));
        slot.list.setBounds (onAmps ? page.withHeight (aboveHeight).withSizeKeepingCentre (listWidth, ampListHeight)
                                    : below.withSizeKeepingCentre (juce::jmin (below.getWidth(), listWidth), listHeight).withY (below.getY() + 26));
        slot.list.setVisible (isOnPage (i));

        if (loaded)
            slot.amp->setVisible (inFront);

        slot.level.setBounds (dials.withWidth (dialWidth));
        slot.pan.setBounds (dials.withLeft (dials.getRight() - dialWidth));
        slot.level.setVisible (inFront && loaded);
        slot.pan.setVisible (inFront && loaded);

        slot.load.setBounds (slot.list.getRight() + 12, slot.list.getY(), 84, listHeight);
        slot.load.setVisible (! onAmps && loaded);

        // The microphone
        const auto hasCab = ! onAmps && loaded, hasMic = hasCab && cab != nullptr && cab->model != nullptr;
        auto controls = area.withTrimmedTop (nameHeight + 6).withTrimmedBottom (controlsHeight).withTrimmedLeft (area.getWidth() / 2).reduced (24, 0);
        slot.mic.setBounds (controls.removeFromTop (32));
        slot.mic.setVisible (hasMic);
        controls.removeFromTop (22);

        for (const auto& [inRow, visible] : { std::pair { slot.micDials(), hasMic }, std::pair { std::array<Dial*, 2> { &slot.lowCut, &slot.highCut }, hasCab } })
        {
            auto row = controls.removeFromTop (112);
            for (auto* dial : inRow)
            {
                dial->setBounds (row.removeFromLeft (row.getWidth() / (dial == inRow[0] ? 2 : 1)).withSizeKeepingCentre (96, 100));
                dial->setVisible (visible);
            }
        }
    }

    placeAmps();
    repaint();
}

void RigView::resized()
{
    backdrop = makeBackdrop (getWidth(), getHeight());
    arrange();
}

//==============================================================================
void RigView::paint (juce::Graphics& g)
{
    g.drawImage (backdrop, getLocalBounds().toFloat());

    if (section == Section::amps)
        paintAmpPage (g);
    else
        paintCabPage (g);

    if (message.isNotEmpty())
    {
        g.setColour (colour::bad);
        g.setFont (Look::label (16.0f));
        g.drawFittedText (message, getLocalBounds().removeFromBottom (36).reduced (margin, 0), juce::Justification::centred, 2);
    }
}

void RigView::paintAmpPage (juce::Graphics& g) const
{
    g.setColour (colour::line);
    g.fillRect (0, tabsHeight - 1, getWidth(), 1);

    if (! isLoaded (shown))
        paintNothing (g, pictureBounds (shown), "Empty. Click to choose an amp");
}

void RigView::paintCabPage (juce::Graphics& g) const
{
    const auto wiring = plugin.getAmps().getWiring();

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        if (! isLoaded (i))
            continue;

        const auto place = plugin.getAmps().getSide (i);
        const auto side = juce::String (place < 0 ? ", LEFT" : place > 0 ? ", RIGHT" : "");
        g.setColour (colour::accent);
        g.setFont (Look::label (16.0f));
        g.drawText (AmpRig::slotName (i).toUpperCase() + side, column (i).withHeight (nameHeight), juce::Justification::centred);
        paintCab (g, i);
    }

    if (plugin.getAmps().isEmpty())
        paintNothing (g, getLocalBounds().toFloat().withSizeKeepingCentre (420.0f, 140.0f), "Choose an amp first");

    // One after the other: the signal goes from the first to the second.
    if (wiring == AmpRig::Wiring::series)
    {
        const auto y = 0.5f * (float) nameHeight, x = 0.5f * (float) getWidth();
        g.setColour (colour::accent);
        g.drawArrow ({ x - 60.0f, y, x + 60.0f, y }, 2.0f, 9.0f, 10.0f);
    }
}

void RigView::paintNothing (juce::Graphics& g, juce::Rectangle<float> area, const juce::String& text) const
{
    juce::Path outline, dashes;
    outline.addRoundedRectangle (area.reduced (1.0f), 10.0f);
    const float pattern[] { 7.0f, 6.0f };
    juce::PathStrokeType (1.4f).createDashedStroke (dashes, outline, pattern, 2);
    g.setColour (colour::line.brighter (0.15f));
    g.fillPath (dashes);
    g.setColour (colour::dim);
    g.setFont (Look::label (area.getWidth() > 300.0f ? 22.0f : 17.0f));
    g.drawFittedText (text, area.reduced (12.0f).toNearestInt(), juce::Justification::centred, 3);
}

void RigView::paintCab (juce::Graphics& g, int slot) const
{
    const auto& choice = choiceOf (slot);
    const auto area = pictureBounds (slot);
    const auto* cab = findCabType (choice.cab);

    if (cab == nullptr)
        return paintNothing (g, area, choice.file != nullptr ? choice.file->getName() : "No cabinet");

    const auto& picture = pictureOf (cab->picture);
    const auto& image = cabs[(size_t) cab->picture];
    const auto scale = area.getWidth() / picture.box.getWidth();
    const auto at = [&] (juce::Point<float> p) { return area.getPosition() + (p - picture.box.getPosition()) * scale; };
    const auto frame = (juce::Rectangle<float> ((float) image.getWidth(), (float) image.getHeight()) * (0.5f * scale)).withPosition (at ({ 0.0f, 0.0f })).toNearestInt();
    image.draw (g, { image.getWidth(), image.getHeight() }, frame);

    if (cab->model == nullptr)
        return;

    // The microphone, seen from the front.
    const auto radius = picture.radius * scale;
    const auto mic = at (picture.speaker).translated (0.9f * radius * 0.01f * plugin.params.getRawParameterValue (AmpRig::slotID (slot) + "_position")->load(), 0.0f);
    const auto disc = [&g, mic] (float size, juce::Colour c) { g.setColour (c); g.fillEllipse (juce::Rectangle<float> (size, size).withCentre (mic)); };
    disc (21.0f, juce::Colours::black.withAlpha (0.55f));
    disc (17.0f, colour::accent);
    disc (9.0f, colour::floor);
}

//==============================================================================
void RigView::mouseMove (const juce::MouseEvent& e)
{
    setMouseCursor (emptySlotAt (e.position) >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
}

void RigView::mouseDown (const juce::MouseEvent& e)
{
    if (const auto slot = emptySlotAt (e.position); slot >= 0)
        showAmps (slot);
}

/** The slot whose empty frame on the page of the amps is there, or -1. */
int RigView::emptySlotAt (juce::Point<float> position) const
{
    for (int i = 0; i < AmpRig::slots; ++i)
        if (section == Section::amps && ! isLoaded (i) && pictureBounds (i).contains (position))
            return i;

    return -1;
}

void RigView::showAmps (int slot)
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
    const auto current = choiceOf (slot).amp;
    menu.addItem ("Empty", true, current.isEmpty(), [this, slot] { plugin.setAmp (slot, {}); });
    menu.addSeparator();

    for (const auto& type : ampTypes())
        menu.addItem (type.name, true, type.id == current, [this, slot, id = type.id] { plugin.setAmp (slot, id); });

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (getList (slot)).withMinimumWidth (getList (slot).getWidth()).withDeletionCheck (*this));
}

void RigView::showCabs (int slot)
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
    const auto& choice = choiceOf (slot);
    menu.addItem ("No cabinet", true, choice.cab.isEmpty(), [this, slot] { plugin.setCab (slot, {}); });
    menu.addSeparator();

    for (const auto& type : cabTypes())
        menu.addItem (type.name, true, type.id == choice.cab, [this, slot, id = type.id] { plugin.setCab (slot, id); });

    menu.addSeparator();
    if (choice.file != nullptr)
        menu.addItem (choice.file->getName(), false, true, nullptr);
    menu.addItem ("Load impulse response...", [this, slot] { loadFile (slot); });

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (getList (slot)).withMinimumWidth (getList (slot).getWidth()).withDeletionCheck (*this));
}

void RigView::loadFile (int slot)
{
    const auto& choice = choiceOf (slot);
    chooser = std::make_unique<juce::FileChooser> ("Load an impulse response", choice.file != nullptr ? juce::File (choice.file->path) : juce::File(), "*.wav;*.aif;*.aiff;*.flac");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this, slot] (const juce::FileChooser& c)
    {
        if (const auto file = c.getResult(); file != juce::File())
            if (const auto result = plugin.loadCabFile (slot, file); result.failed())
                showMessage (result.getErrorMessage());
    });
}

void RigView::showMessage (const juce::String& text)
{
    message = text;
    messageUntil = juce::Time::getMillisecondCounter() + 9000;
    repaint();
}
}
