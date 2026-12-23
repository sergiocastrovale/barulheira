#include "RigView.h"
#include "CabPictures.h"
#include "UiAssets.h"

namespace barulheira
{
namespace
{
constexpr int margin = 20, smallWidth = 240, nameHeight = 40, controlsHeight = 104, listHeight = 34;
constexpr int cabWidth = 700;                               // of the column of a single cabinet
constexpr float ampScale = 0.75f, pairScale = 0.69f, noAmpScale = 0.29f;    // of the artwork: alone, one of two, and an empty slot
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

struct RigView::Slot
{
    Slot (Plugin& p, const juce::String& id)
        : level (p, "Level", id + "_level", {}, "How loud this amp is"),
          mic (p, id + "_mic"),
          position (p, "Position", id + "_position", {}, "From the middle of the cone, which is bright, to its edge, which is dark"),
          distance (p, "Distance", id + "_distance", {}, "From the microphone to the speaker. Close up there is more bass"),
          lowCut (p, "Low Cut", id + "_lowcut", {}, "Takes away what is below"),
          highCut (p, "High Cut", id + "_highcut", {}, "Takes away what is above") {}

    std::array<Dial*, 2> micDials()                             { return { &position, &distance }; }

    juce::String ampID;                     // of the view
    std::unique_ptr<PedalView> amp;
    List list;
    juce::TextButton load { "Load IR" };
    Dial level;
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

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *(slots[(size_t) i] = std::make_unique<Slot> (plugin, AmpRig::slotID (i)));
        slot.list.setTitle (AmpRig::slotName (i));
        slot.list.onClick = [this, i] { section == Section::amps ? showAmps (i) : showCabs (i); };

        slot.load.setTooltip ("Load an impulse response of your own, a recording of a cabinet");
        slot.load.setMouseCursor (juce::MouseCursor::PointingHandCursor);
        slot.load.onClick = [this, i] { loadFile (i); };

        for (auto* part : std::initializer_list<juce::Component*> { &slot.list, &slot.load, &slot.level, &slot.mic, &slot.position, &slot.distance, &slot.lowCut, &slot.highCut })
            addChildComponent (part);
    }
}

RigView::~RigView() = default;

juce::Button& RigView::getList (int slot)                       { return slots[(size_t) slot]->list; }
PedalView* RigView::getAmp (int slot) const                     { return slots[(size_t) slot]->amp.get(); }

void RigView::setSection (Section wanted)
{
    section = wanted;
    setTitle (section == Section::amps ? "Amps" : "Cabinets");
    message.clear();
    arrange();
}

void RigView::update()
{
    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *slots[(size_t) i];
        const auto& id = choiceOf (i).amp;

        if (std::exchange (slot.ampID, id) == id)
            continue;

        slot.amp.reset();

        if (const auto* type = findAmpType (id))
        {
            slot.amp = std::make_unique<PedalView> (plugin.params, AmpRig::slotID (i) + "_" + id, type->createLayout(), AmpRig::slotID (i) + "_on", ampScale);
            addChildComponent (*slot.amp);
        }
    }

    arrange();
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
            repaint (column (i));
    }

    if (const auto now = plugin.getAmps().getWiring(); std::exchange (shownWiring, now) != now)
        repaint();

    if (message.isNotEmpty() && juce::Time::getMillisecondCounter() > messageUntil)
    {
        message.clear();
        repaint();
    }
}

//==============================================================================
juce::Rectangle<int> RigView::column (int slot) const
{
    const auto page = getLocalBounds().reduced (margin, 0);
    const auto half = [&page, slot] (int width) { return slot == 0 ? page.withWidth (width) : page.withLeft (page.getRight() - width); };
    const auto both = isLoaded (0) && isLoaded (1);

    if (section == Section::cabs)
        return both ? half (page.getWidth() / 2) : isLoaded (slot) ? page.withSizeKeepingCentre (cabWidth, page.getHeight()) : juce::Rectangle<int>();

    if (isLoaded (0) == isLoaded (1))
        return half (page.getWidth() / 2);

    return half (isLoaded (slot) ? page.getWidth() - smallWidth : smallWidth);
}

juce::Rectangle<float> RigView::pictureBounds (int slot) const
{
    auto area = column (slot).withTrimmedTop (nameHeight).withTrimmedBottom (controlsHeight).toFloat();

    if (section == Section::amps)
    {
        const auto scale = ! isLoaded (slot) ? noAmpScale : isLoaded (1 - slot) ? pairScale : ampScale;
        return (juce::Rectangle<float> (792.0f, 374.0f) * scale).withCentre (area.getCentre());
    }

    if (area.isEmpty())
        return {};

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

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        auto& slot = *slots[(size_t) i];
        const auto& choice = choiceOf (i);
        const auto onAmps = section == Section::amps, loaded = slot.amp != nullptr;
        const auto* cab = findCabType (choice.cab);
        const auto area = column (i);
        const auto picture = pictureBounds (i);

        // The list
        auto below = area.withTop (area.getBottom() - controlsHeight).reduced (10, 0);
        slot.list.setButtonText (onAmps ? (loaded ? findAmpType (choice.amp)->name : "Empty")
                                        : (cab != nullptr ? cab->name : choice.file != nullptr ? choice.file->getName() : "No cabinet"));
        slot.list.setBounds (below.withSizeKeepingCentre (juce::jmin (below.getWidth(), 280), listHeight).withY (below.getY() + 26));
        slot.list.setVisible (onAmps || loaded);

        if (loaded)
        {
            const auto scale = picture.getWidth() / slot.amp->body().getWidth();
            const auto box = slot.amp->body() * scale;
            if (onAmps)
                slot.amp->setTransform (juce::AffineTransform::scale (scale).translated (picture.getX() - box.getX(), picture.getY() - box.getY()));
            slot.amp->setVisible (onAmps);
        }

        slot.level.setBounds (juce::Rectangle<int> (90, 94).withPosition (slot.list.getRight() + 26, below.getY()));
        slot.level.setVisible (onAmps && loaded);

        slot.load.setBounds (slot.list.getRight() + 12, slot.list.getY(), 84, listHeight);
        slot.load.setVisible (! onAmps && loaded);

        // The microphone
        const auto hasCab = ! onAmps && loaded, hasMic = hasCab && cab != nullptr && cab->model != nullptr;
        auto side = area.withTrimmedTop (nameHeight + 6).withTrimmedBottom (controlsHeight).withTrimmedLeft (area.getWidth() / 2).reduced (24, 0);
        slot.mic.setBounds (side.removeFromTop (32));
        slot.mic.setVisible (hasMic);
        side.removeFromTop (22);

        for (const auto& [dials, visible] : { std::pair { slot.micDials(), hasMic }, std::pair { std::array<Dial*, 2> { &slot.lowCut, &slot.highCut }, hasCab } })
        {
            auto row = side.removeFromTop (112);
            for (auto* dial : dials)
            {
                dial->setBounds (row.removeFromLeft (row.getWidth() / (dial == dials[0] ? 2 : 1)).withSizeKeepingCentre (96, 104));
                dial->setVisible (visible);
            }
        }
    }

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

    const auto wiring = plugin.getAmps().getWiring();

    for (int i = 0; i < AmpRig::slots; ++i)
    {
        const auto area = column (i);
        const auto side = wiring != AmpRig::Wiring::sides ? juce::String() : i == 0 ? ", LEFT" : ", RIGHT";
        g.setColour (isLoaded (i) ? colour::accent : colour::dim);
        g.setFont (Look::label (16.0f));
        g.drawText (AmpRig::slotName (i).toUpperCase() + side, area.withHeight (nameHeight), juce::Justification::centred);

        if (section == Section::cabs && isLoaded (i))
            paintCab (g, i);
        else if (section == Section::amps && ! isLoaded (i))
            paintNothing (g, pictureBounds (i), "Empty");
    }

    if (section == Section::cabs && plugin.getAmps().isEmpty())
        paintNothing (g, getLocalBounds().toFloat().withSizeKeepingCentre (420.0f, 140.0f), "Choose an amp first");

    // One after the other: the signal goes from the first to the second.
    if (wiring == AmpRig::Wiring::series)
    {
        const auto y = 0.5f * (float) nameHeight, x = 0.5f * (float) getWidth();
        g.setColour (colour::accent);
        g.drawArrow ({ x - 60.0f, y, x + 60.0f, y }, 2.0f, 9.0f, 10.0f);
    }

    if (message.isNotEmpty())
    {
        g.setColour (colour::bad);
        g.setFont (Look::label (16.0f));
        g.drawFittedText (message, getLocalBounds().removeFromBottom (36).reduced (margin, 0), juce::Justification::centred, 2);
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
