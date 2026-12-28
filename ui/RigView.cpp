#include "RigView.h"
#include "CabPictures.h"
#include "ChainBar.h"
#include "UiAssets.h"

namespace barulheira
{
namespace
{
constexpr int margin = 20, nameHeight = 40, controlsHeight = 104, listHeight = 34, dialWidth = 90, dialGap = 18;
// The page of the amps: tabs, list, amp, and the row with Level and Pan, which keeps away from the chain below it.
constexpr int tabsHeight = 40, ampListHeight = 30, aboveHeight = ampListHeight + 14, dialHeight = 78, belowHeight = dialHeight + 24;
constexpr double slideMs = 280.0;
constexpr int cabWidth = 700, widestCab = 980;              // of the column of a single cabinet
constexpr float ampWidth = 928.0f, ampHeight = 320.0f;       // of the box, at most
constexpr float cabHeight = 296.0f, tallestCab = 400.0f;    // of the box
constexpr int cabRoom = 66, micsHeight = 346;               // what stays free around it, and the height of the controls beside it
constexpr int cabArrowSize = 32, micRowHeight = 42, cutsWidth = 124;

const CabPicture& pictureOf (CabType::Picture p)
{
    switch (p)
    {
        case CabType::Picture::fourByTen:       return cab4x10;
        case CabType::Picture::twoByTwelve:     return cab2x12;
        case CabType::Picture::oneByTwelve:     return cab1x12;
        case CabType::Picture::oneByFifteen:    return cab1x15;
        case CabType::Picture::oneByTen:        return cab1x10;
        case CabType::Picture::fourByTwelve:    break;
    }

    return cab4x12;
}

/** Wide enough for every amp or cabinet, so that nothing moves when another one is chosen. */
template <typename Types>
int widthForAll (const Types& types, const juce::String& before, float fontHeight, int extra)
{
    auto longest = 0;
    for (const auto& type : types)
        longest = juce::jmax (longest, juce::GlyphArrangement::getStringWidthInt (Look::label (fontHeight), before + type.name));
    return longest + 1 + extra;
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
        const auto widthOf = [this] (const juce::TextButton& button) { return Look::widthFor (button.getButtonText(), getHeight()) + 4; };
        auto width = 0;
        for (const auto& button : buttons)
            width += widthOf (*button);

        auto area = getLocalBounds().withSizeKeepingCentre (width, getHeight());
        for (auto& button : buttons)
            button->setBounds (area.removeFromLeft (widthOf (*button)).reduced (2, 0));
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

/** One of the two microphones of a slot. */
struct RigView::Mic
{
    Mic (Plugin& p, const juce::String& slot, const juce::String& number)
        : type (p, slot + "_mic" + number),
          position (p, "Position", slot + "_position" + number, {}, "From the middle of the cone, which is bright, to its edge, which is dark"),
          distance (p, "Distance", slot + "_distance" + number, {}, "From the microphone to the speaker. Close up there is more bass") {}

    Words type;
    Dial position, distance;
};

/** Chooses which microphone the controls below belong to, and how much of each is heard. */
class RigView::MicBlend final : public juce::Component
{
public:
    MicBlend (Plugin& plugin, const juce::String& parameterID)
        : attachment (plugin.params, parameterID, slider)
    {
        for (int i = 0; i < 2; ++i)
        {
            auto& button = buttons[(size_t) i];
            button.setButtonText ("Mic " + juce::String (i + 1));
            button.setTooltip ("Shows the controls of this microphone");
            button.setMouseCursor (juce::MouseCursor::PointingHandCursor);
            button.onClick = [this, i] { choose (i); };
            addAndMakeVisible (button);
        }

        setTarget (slider, "parameter:" + parameterID);
        slider.setTitle (plugin.params.getParameter (parameterID)->getName (64));
        slider.setTooltip ("How much of each microphone is heard. All the way to the left there is only the first");
        slider.setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
        slider.onValueChange = [this] { repaint(); };
        addAndMakeVisible (slider);
        choose (0);
    }

    std::function<void()> onChoose;
    int getChosen() const                                       { return chosen; }

    void choose (int number)
    {
        chosen = number;
        for (int i = 0; i < 2; ++i)
            buttons[(size_t) i].setToggleState (i == chosen, juce::dontSendNotification);
        if (onChoose != nullptr)
            onChoose();
    }

    void resized() override
    {
        const auto width = Look::widthFor (buttons[0].getButtonText(), 30);
        auto area = getLocalBounds();
        buttons[0].setBounds (area.removeFromLeft (width + 4).withSizeKeepingCentre (width, 30));
        buttons[1].setBounds (area.removeFromRight (width + 4).withSizeKeepingCentre (width, 30));
        slider.setBounds (area.withTrimmedBottom (14));
    }

    void paint (juce::Graphics& g) override
    {
        const auto second = juce::roundToInt (slider.getValue());
        g.setColour (colour::dim);
        g.setFont (Look::label (14.0f));
        g.drawText (juce::String (100 - second) + " : " + juce::String (second), slider.getBounds().withTop (slider.getBottom() - 2).withBottom (getHeight()), juce::Justification::centred);
    }

private:
    std::array<juce::TextButton, 2> buttons;
    WithMenu<juce::Slider> slider { juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };
    ParameterState::SliderAttachment attachment;
    int chosen = 0;
};

struct RigView::Slot
{
    Slot (Plugin& p, const juce::String& id)
        : level (p, "Level", id + "_level", {}, "How loud this amp is"),
          pan (p, "Pan", id + "_pan", {}, "Where this amp plays, from left to right. Several amps need stereo for it: in mono each plays into the next one"),
          mics { Mic { p, id, {} }, Mic { p, id, "2" } },
          blend (p, id + "_blend"),
          lowCut (p, "Low Cut", id + "_lowcut", {}, "Takes away what is below"),
          highCut (p, "High Cut", id + "_highcut", {}, "Takes away what is above") {}

    juce::String ampID;                     // of the view
    std::unique_ptr<PedalView> amp;
    Tab tab;
    List list;
    juce::TextButton load { "Load IR" };
    Dial level, pan;
    std::array<Mic, 2> mics;
    MicBlend blend;
    Dial lowCut, highCut;
    ArrowButton previousCab { -1, "Previous cabinet" }, nextCab { 1, "Next cabinet" };
    IrFolder folder;
    std::array<float, 3> shownMics {};      // both positions, and the blend
};

//==============================================================================
RigView::RigView (Plugin& p) : plugin (p)
{
    for (const auto* file : { "cab_4x12.png", "cab_4x10.png", "cab_2x12.png", "cab_1x12.png", "cab_1x15.png", "cab_1x10.png" })
        cabs.emplace_back (UiAssets::getNamedResource, file);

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

        slot.previousCab.onClick = [this, i] { stepCab (i, -1); };
        slot.nextCab.onClick = [this, i] { stepCab (i, 1); };
        slot.blend.onChoose = [this] { arrange(); };
        slot.folder.onChoose = [this, i] (const juce::File& file) { this->load (i, file); };

        for (auto* part : std::initializer_list<juce::Component*> { &slot.tab, &slot.list, &slot.load, &slot.level, &slot.pan, &slot.blend, &slot.lowCut, &slot.highCut, &slot.previousCab, &slot.nextCab, &slot.folder })
            addChildComponent (part);

        for (auto& mic : slot.mics)
            for (auto* part : std::initializer_list<juce::Component*> { &mic.type, &mic.position, &mic.distance })
                addChildComponent (part);
    }
}

RigView::~RigView() = default;

juce::Button& RigView::getTab (int slot)                        { return slots[(size_t) slot]->tab; }
juce::Button& RigView::getList (int slot)                       { return slots[(size_t) slot]->list; }
PedalView* RigView::getAmp (int slot) const                     { return slots[(size_t) slot]->amp.get(); }
IrFolder& RigView::getFolder (int slot)                         { return slots[(size_t) slot]->folder; }
void RigView::showMic (int slot, int number)                    { slots[(size_t) slot]->blend.choose (number); }

juce::Button& RigView::getCabArrow (int slot, int direction)
{
    auto& s = *slots[(size_t) slot];
    return direction < 0 ? s.previousCab : s.nextCab;
}

void RigView::setSection (Section wanted)
{
    section = wanted;
    setTitle (section == Section::amps ? "Amps" : "Cabinets");
    message.clear();
    finishMoving();
    arrange();

    // Files may have come or gone.
    if (section == Section::cabs)
        for (int i = 0; i < AmpRig::slots; ++i)
            if (hasFile (i))
                getFolder (i).update();
}

void RigView::stepCab (int slot, int direction)
{
    if (hasFile (slot))
    {
        if (! getFolder (slot).step (direction))
            showMessage ("The folder of this impulse response is not on this computer.");
        return;
    }

    const auto& types = cabTypes();
    const auto count = (int) types.size();
    const auto now = (int) std::distance (types.begin(), std::find_if (types.begin(), types.end(), [this, slot] (const CabType& type) { return type.id == choiceOf (slot).cab; }));

    // "No cabinet" stands before the first and after the last one.
    const auto index = now == count ? (direction > 0 ? 0 : count - 1) : (now + direction + count) % count;
    plugin.setCab (slot, types[(size_t) index].id);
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
    const auto isTaken = [&] { return std::any_of (plugin.getAmps().get().begin(), plugin.getAmps().get().end(), [&] (const auto& choice) { return &choice != &choiceOf (shown) && choice.amp == types[(size_t) index].id; }); };
    do
        index = (index + direction + count) % count;
    while (isTaken());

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
            slot.amp->addMouseListener (this, false);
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
            placeOnPixel (*amp, place + juce::Point<float> (x, 0.0f) - amp->body().getCentre());
}

void RigView::refresh()
{
    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *slots[(size_t) i];

        if (slot.amp != nullptr)
            slot.amp->refresh();

        // The microphones move in the picture.
        const auto value = [this, i] (const char* id) { return plugin.params.getRawParameterValue (AmpRig::slotID (i) + id)->load(); };
        if (const std::array now { value ("_position"), value ("_position2"), value ("_blend") }; std::exchange (slot.shownMics, now) != now)
            if (section == Section::cabs)
                repaint (column (i));
    }

    const auto& amps = plugin.getAmps();
    for (auto& slot : slots)
        slot->pan.setEnabled (amps.canPan());

    if (const auto now = amps.getPlaces(); std::exchange (shownPlaces, now) != now)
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
    if (! isOnPage (slot))
        return {};

    // Two of them stay close enough to be seen as a pair.
    const auto page = getLocalBounds().withSizeKeepingCentre (juce::jmin (getWidth() - 2 * margin, 2 * widestCab), getHeight());
    if (hasTabs() || AmpRig::count (plugin.getAmps().get()) < 2)
        return page.withSizeKeepingCentre (juce::jlimit (cabWidth, widestCab, page.getWidth() * 6 / 10), page.getHeight());

    const auto isFirst = std::none_of (plugin.getAmps().get().begin(), plugin.getAmps().get().begin() + slot, [] (const auto& choice) { return choice.amp.isNotEmpty(); });
    return isFirst ? page.withWidth (page.getWidth() / 2) : page.withLeft (page.getRight() - page.getWidth() / 2);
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

    // The names of files need the width, and there is no microphone.
    if (hasFile (slot))
        return area.withTrimmedLeft (10.0f).withTrimmedRight ((float) cutsWidth).withSizeKeepingCentre (area.getWidth() - (float) cutsWidth - 10.0f, area.getHeight() - (float) cabRoom + 36.0f);

    area = area.removeFromLeft (area.getWidth() * 0.5f);
    const auto* cab = findCabType (choiceOf (slot).cab);
    const auto& box = pictureOf (cab != nullptr ? cab->picture : CabType::Picture::fourByTwelve).box;
    const auto scale = juce::jmin (juce::jlimit (cabHeight, tallestCab, area.getHeight() - (float) cabRoom) / box.getHeight(), (area.getWidth() - 14.0f) / box.getWidth());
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

    // With the arrow and the space of the list and the tab, as they paint themselves
    static const auto tabWidth = widthForAll (ampTypes(), AmpRig::slotName (0) + ": ", 18.0f, 24);
    static const auto ampListWidth = widthForAll (ampTypes(), {}, 17.0f, 42), cabListWidth = widthForAll (cabTypes(), {}, 17.0f, 42);

    stage.setBounds (page);
    stage.setVisible (onAmps);

    for (auto* arrow : { &previous, &next })
    {
        // At the sides of the window, but not far from the amp.
        const auto reach = juce::jmin (getWidth() / 2 - margin, (int) ampWidth / 2 + 106), middle = getWidth() / 2;
        const auto x = arrow == &previous ? middle - reach : middle + reach - ArrowButton::size;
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
        slot.tab.setBounds (getWidth() / 2 - (AmpRig::slots * (tabWidth + 4) - 4) / 2 + i * (tabWidth + 4), 6, tabWidth, tabsHeight - 6);
        slot.tab.setVisible (hasTabs());

        // The list, with the button for files beside it on the page of the cabinets
        auto below = area.withTop (area.getBottom() - controlsHeight).reduced (10, 0);
        slot.list.setButtonText (onAmps ? (loaded ? name : "Empty")
                                        : (cab != nullptr ? cab->name : choice.file != nullptr ? choice.file->getName() : "No cabinet"));
        slot.list.setBounds (onAmps ? page.withHeight (aboveHeight).withSizeKeepingCentre (ampListWidth, ampListHeight)
                                    : below.withSizeKeepingCentre (cabListWidth, listHeight).withY (below.getY() + 26));
        slot.list.setVisible (isOnPage (i));

        if (loaded)
            slot.amp->setVisible (inFront);

        slot.level.setBounds (dials.withWidth (dialWidth));
        slot.pan.setBounds (dials.withLeft (dials.getRight() - dialWidth));
        slot.level.setVisible (inFront && loaded);
        slot.pan.setVisible (inFront && loaded);

        for (const auto direction : { -1, 1 })
        {
            auto& arrow = getCabArrow (i, direction);
            const auto x = direction < 0 ? slot.list.getX() - 6 - cabArrowSize : slot.list.getRight() + 6;
            arrow.setBounds (juce::Rectangle<int> (x, slot.list.getY(), cabArrowSize, listHeight).withSizeKeepingCentre (cabArrowSize, cabArrowSize));
            arrow.setVisible (! onAmps && isOnPage (i));
        }

        slot.load.setBounds (slot.nextCab.getRight() + 8, slot.list.getY(), Look::widthFor (slot.load.getButtonText(), listHeight), listHeight);
        slot.load.setVisible (! onAmps && isOnPage (i));

        // The microphones, and the filters below them. Without microphones the filters stand beside the files.
        const auto hasCab = ! onAmps && isOnPage (i), hasMics = hasCab && cab != nullptr && cab->model != nullptr, files = hasCab && hasFile (i);
        const auto place = [] (Dial& dial, juce::Rectangle<int> cell, bool visible) { dial.setBounds (cell.withSizeKeepingCentre (96, 100)); dial.setVisible (visible); };
        const auto left = [] (juce::Rectangle<int> row) { return row.withWidth (row.getWidth() / 2); };
        const auto right = [] (juce::Rectangle<int> row) { return row.withTrimmedLeft (row.getWidth() / 2); };

        auto controls = area.withTrimmedTop (nameHeight + 2).withTrimmedBottom (controlsHeight).withTrimmedLeft (area.getWidth() / 2).reduced (24, 0);
        controls.removeFromTop (juce::jmax (0, (controls.getHeight() - micsHeight) / 2));
        slot.blend.setBounds (controls.removeFromTop (micRowHeight));
        slot.blend.setVisible (hasMics);
        controls.removeFromTop (8);
        const auto words = controls.removeFromTop (32);
        controls.removeFromTop (14);
        const auto upper = controls.removeFromTop (112), lower = controls.removeFromTop (112);

        for (int number = 0; number < 2; ++number)
        {
            auto& mic = slot.mics[(size_t) number];
            const auto visible = hasMics && number == slot.blend.getChosen();
            mic.type.setBounds (words);
            mic.type.setVisible (visible);
            place (mic.position, left (upper), visible);
            place (mic.distance, right (upper), visible);
        }

        const auto cuts = area.withLeft (area.getRight() - cutsWidth);
        place (slot.lowCut, files ? cuts.withTop (upper.getY()).withHeight (112) : left (lower), hasCab);
        place (slot.highCut, files ? cuts.withTop (lower.getY()).withHeight (112) : right (lower), hasCab);

        slot.folder.setLoaded (hasFile (i) ? choice.file->path : juce::String());
        slot.folder.setBounds (files ? pictureBounds (i).toNearestInt() : juce::Rectangle<int>());
        slot.folder.setVisible (files && slot.folder.isUsable());
    }

    placeAmps();
    repaint();
}

void RigView::resized()
{
    arrange();
}

//==============================================================================
void RigView::paint (juce::Graphics& g)
{
    drawBackdrop (g, backdrop, getLocalBounds());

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

void RigView::paintTabRow (juce::Graphics& g) const
{
    g.setColour (colour::floor);            // as the row above it
    g.fillRect (0, 0, getWidth(), tabsHeight - 1);
    g.setColour (colour::line);
    g.fillRect (0, tabsHeight - 1, getWidth(), 1);
}

void RigView::paintAmpPage (juce::Graphics& g) const
{
    paintTabRow (g);

    if (! isLoaded (shown))
        paintNothing (g, pictureBounds (shown), "Empty. Click to choose an amp");
}

void RigView::paintCabPage (juce::Graphics& g) const
{
    // The names are in the tabs, if there are any.
    if (hasTabs())
    {
        paintTabRow (g);
        return paintCab (g, shown);
    }

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        if (! isOnPage (i))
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
    if (plugin.getAmps().getWiring() == AmpRig::Wiring::series)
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
        return hasFile (slot) && slots[(size_t) slot]->folder.isUsable() ? void()
                                                                         : paintNothing (g, area, hasFile (slot) ? choice.file->getName() + "\n(its folder is not on this computer)" : juce::String ("No cabinet"));

    const auto& picture = pictureOf (cab->picture);
    const auto& image = cabs[(size_t) cab->picture];
    const auto scale = area.getWidth() / picture.box.getWidth();
    const auto at = [&] (juce::Point<float> p) { return area.getPosition() + (p - picture.box.getPosition()) * scale; };
    {
        const juce::Graphics::ScopedSaveState state (g);
        g.addTransform (juce::AffineTransform::translation (toWholePixel (*this, at ({}))));
        image.drawPart (g, { image.getWidth(), image.getHeight() }, 0, 0.5f * scale);
    }

    if (cab->model == nullptr)
        return;

    // The microphones, seen from the front: the first to the right of the middle, the second to the left. The one that
    // is not heard is only shown while its controls are.
    const auto value = [this, slot] (const char* id) { return 0.01f * plugin.params.getRawParameterValue (AmpRig::slotID (slot) + id)->load(); };
    const auto radius = 0.9f * picture.radius * scale, share = value ("_blend");
    const auto chosen = slots[(size_t) slot]->blend.getChosen();
    const auto both = share > 0.0f || chosen == 1;

    for (const auto number : { 1 - chosen, chosen })
    {
        const auto weight = number == 0 ? 1.0f - share : share;

        if (weight <= 0.0f && number != chosen)
            continue;

        const auto mic = at (picture.speaker).translated (radius * (number == 0 ? value ("_position") : -value ("_position2")), 0.0f);
        const auto disc = [&g, mic] (float size, juce::Colour c) { g.setColour (c); g.fillEllipse (juce::Rectangle<float> (size, size).withCentre (mic)); };
        const auto ring = weight > 0.0f ? colour::accent : colour::dim;
        disc (both ? 24.0f : 21.0f, juce::Colours::black.withAlpha (0.55f));
        disc (both ? 20.0f : 17.0f, ring);

        if (both)
        {
            g.setColour (colour::floor);
            g.setFont (Look::label (17.0f));
            g.drawText (juce::String (number + 1), juce::Rectangle<float> (20.0f, 20.0f).withCentre (mic), juce::Justification::centred);
        }
        else
        {
            disc (9.0f, colour::floor);
        }
    }
}

//==============================================================================
void RigView::mouseMove (const juce::MouseEvent& e)
{
    setMouseCursor (emptySlotAt (e.getEventRelativeTo (this).position) >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
}

void RigView::mouseDown (const juce::MouseEvent& e)
{
    if (auto* view = dynamic_cast<PedalView*> (e.eventComponent))
    {
        for (int i = 0; i < AmpRig::slots; ++i)
            if (e.mods.isPopupMenu() && getAmp (i) == view)
                showPedalMenu (plugin, AmpRig::slotID (i), *view, false);

        return;
    }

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
    chooser = std::make_unique<juce::FileChooser> ("Load an impulse response", getFolder (slot).isUsable() ? juce::File (choice.file->path) : plugin.getCabFolder(), "*.wav;*.aif;*.aiff;*.flac");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this, slot] (const juce::FileChooser& c)
    {
        if (const auto file = c.getResult(); file != juce::File())
            load (slot, file);
    });
}

void RigView::load (int slot, const juce::File& file)
{
    if (const auto result = plugin.loadCabFile (slot, file); result.failed())
        showMessage (result.getErrorMessage());
}

void RigView::showMessage (const juce::String& text)
{
    message = text;
    messageUntil = juce::Time::getMillisecondCounter() + 9000;
    repaint();
}
}
