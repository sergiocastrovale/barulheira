#include "Editor.h"

namespace barulheira
{
juce::Point<int> Editor::pixelsOf (WindowSize size)
{
    return (juce::Point<float> ((float) baseWidth, (float) baseHeight) * scaleOf (size)).roundToInt();
}

WindowSize Editor::largestFor (juce::Point<int> room, WindowSize wanted)
{
    for (auto i = (int) wanted; i > 0; --i)
        if (const auto size = pixelsOf ((WindowSize) i); size.x <= room.x && size.y <= room.y)
            return (WindowSize) i;

    return WindowSize::small;
}

Editor::Editor (Plugin& p, std::optional<juce::Point<int>> room)
    : AudioProcessorEditor (p), strip (p), sections (p), board (p), rig (p), chain (p), bottom (p), tuner (p), add (p), browser (p),
      studio (p.isApp() ? std::make_unique<StudioView> (p) : nullptr), live (p), settings (p), prompt (p), plugin (p), givenRoom (room)
{
    setOpaque (true);

    addAndMakeVisible (content);

    for (auto* part : std::initializer_list<juce::Component*> { &strip, &sections, &board, &chain, &bottom, &name })
        content.addAndMakeVisible (part);

    content.addChildComponent (rig);
    if (studio != nullptr)
        content.addChildComponent (*studio);
    content.addAndMakeVisible (addButton);
    content.addChildComponent (tuner);
    content.addChildComponent (browser);
    content.addChildComponent (add);
    content.addChildComponent (live);
    content.addAndMakeVisible (viewSwitch);     // above both views
    content.addChildComponent (settings);
    content.addChildComponent (prompt);

    tooltips.setOpaque (false);                 // it has round corners
    setLookAndFeel (&look);     // after adding the parts, which only then hear about it

    sections.onChange = [this] (Section wanted) { setSection (wanted); };
    viewSwitch.onChange = [this] (bool wanted) { setLive (wanted); };
    rig.onAdd = [this] { setAddOpen (true); };
    chain.onShow = [this] (const juce::String& id) { show (id); };
    addButton.onClick = [this] { setAddOpen (true); };
    add.onClose = [this] { setAddOpen (false); };
    add.onPedal = [this] (const juce::String& id)
    {
        if (plugin.getBoard().getOrder().contains (id))
            chain.removePedal (id);
        else
            chain.addPedal (id);
    };
    add.onAmp = [this] (int slot, const juce::String& id)
    {
        const auto& current = plugin.getAmps().get()[(size_t) slot].amp;
        const auto leaves = current == id;

        if (current.isEmpty())
            turn (*plugin.params.getParameter (AmpRig::slotID (slot) + "_on"), 1.0f);

        plugin.setAmp (slot, leaves ? juce::String() : id);
        // The page behind has the tab of what was chosen last.
        rig.update();
        const auto& amps = plugin.getAmps().get();
        const auto stays = std::find_if (amps.begin(), amps.end(), [] (const auto& choice) { return choice.amp.isNotEmpty(); });
        rig.showSlot (leaves && stays != amps.end() ? (int) std::distance (amps.begin(), stays) : slot);
    };
    bottom.onTuner = [this] { setTunerOpen (! tuner.isVisible()); };
    bottom.onSize = [this]
    {
        createSizeMenu().showMenuAsync (juce::PopupMenu::Options().withDeletionCheck (*this).withTargetComponent (bottom.size)
                                            .withPreferredPopupDirection (juce::PopupMenu::Options::PopupDirection::upwards));
    };
    bottom.onSettings = [this] { setSettingsOpen (! settings.isVisible()); };
    tuner.onClose = [this] { setTunerOpen (false); };
    strip.presetBar.onBrowse = [this] { setBrowserOpen (! browser.isVisible()); };
    browser.onLoad = [this] (const Presets::Entry& entry) { strip.presetBar.load (entry); };
    browser.onFavourite = [this] (const Presets::Entry& entry, bool wanted) { strip.presetBar.setFavourite (entry, wanted); };
    browser.onMenu = [this] (const Presets::Entry& entry) { showTargetMenu (MidiControl::presetTarget (entry.path()), nullptr); };
    browser.onNewFolder = [this] { strip.presetBar.startFolder(); };

    plugin.midi.onWindow = [this] (const juce::String& action)
    {
        if (action == "tuner")
            setTunerOpen (! tuner.isVisible());
        else if (action == "live")
            setLive (! live.isVisible());
    };

    plugin.history.letGo();
    setWantsKeyboardFocus (true);

    setResizable (false, false);

    // A project may come from a computer with a larger screen.
    const auto most = findRoom();
    const auto size = pixelsOf (most ? largestFor (*most, p.getWindowSize()) : p.getWindowSize());
    ready = true;
    setSize (size.x, size.y);

    showAddButton();
    changeListenerCallback (nullptr);
    refresh();
    plugin.addChangeListener (this);
    startTimerHz (30);
}

Editor::~Editor()
{
    plugin.midi.onWindow = nullptr;
    plugin.removeChangeListener (this);
    setLookAndFeel (nullptr);
}

void Editor::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);
}

void Editor::resized()
{
    if (! ready)
        return;

    // What is left belongs to the content. A screen that is too small even for the smallest size gets a picture that fits.
    const auto fits = juce::jmin ((float) getWidth() / (float) baseWidth, (float) getHeight() / (float) baseHeight);
    const auto scale = juce::jmin (scaleOf (getShownSize()), juce::jmax (0.25f, fits));
    const auto cover = [scale] (int size) { return (int) std::ceil ((float) size / scale - 0.01f); };
    content.setTransform (juce::AffineTransform::scale (scale));
    content.setSize (cover (getWidth()), cover (getHeight()));
    arrange();
}

std::optional<juce::Point<int>> Editor::findRoom() const
{
    if (givenRoom || plugin.wrapperType == juce::AudioProcessor::wrapperType_Undefined)
        return givenRoom;

    // The window needs some for its own title, and that of a host for buttons too.
    const auto frame = plugin.isApp() ? juce::Point<int> (0, 32) : juce::Point<int> (20, 80);
    std::optional<juce::Point<int>> room;

    for (const auto& display : juce::Desktop::getInstance().getDisplays().displays)
    {
        const auto area = juce::Point<int> (display.userBounds.toNearestInt().getWidth(), display.userBounds.toNearestInt().getHeight()) - frame;
        room = room ? juce::Point<int> (juce::jmax (room->x, area.x), juce::jmax (room->y, area.y)) : area;
    }

    return room;
}

void Editor::setWindowSize (WindowSize size)
{
    plugin.setWindowSize (size);

    if (onWindowSize)
        onWindowSize();

    const auto pixels = pixelsOf (size);
    setSize (pixels.x, pixels.y);
}

WindowSize Editor::getShownSize() const
{
    return largestFor ({ getWidth(), getHeight() });
}

juce::PopupMenu Editor::createSizeMenu()
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&sizeLook);
    const auto room = findRoom();

    for (size_t i = 0; i < scales.size(); ++i)
    {
        const auto size = (WindowSize) i;
        const auto pixels = pixelsOf (size);
        const auto fits = i == 0 || ! room || (pixels.x <= room->x && pixels.y <= room->y);
        menu.addItem (juce::String (windowSizeNames[i]) + (fits ? "" : "  (too large for this screen)"),
                      fits, size == getShownSize(), [this, size] { setWindowSize (size); });
    }

    return menu;
}

void Editor::arrange()
{
    auto area = content.getLocalBounds();
    live.setBounds (area);
    viewSwitch.setBounds (area.getRight() - TopStrip::rightPart - 8 - ViewSwitch::width, (stripHeight - ViewSwitch::height) / 2, ViewSwitch::width, ViewSwitch::height);
    strip.setBounds (area.removeFromTop (stripHeight));
    browser.setBounds (area);
    settings.setBounds (area);
    prompt.setBounds (content.getLocalBounds().withSizeKeepingCentre (660, 60).withY (stripHeight + 14));
    sections.setBounds (area.removeFromTop (sectionsHeight));
    name.setBounds (area.removeFromBottom (nameHeight));
    add.setBounds (area.withTrimmedBottom (bottomHeight + chainHeight));        // the icons of the pages stay free
    bottom.setBounds (area.removeFromBottom (bottomHeight));
    chain.setBounds (area.removeFromBottom (chainHeight));
    addButton.setBounds (juce::Rectangle<int> (AddButton::width, AddButton::height).withCentre ({ content.getWidth() / 2, chain.getY() }));
    for (auto* page : std::initializer_list<juce::Component*> { &board, &rig, &tuner, studio.get() })
        if (page != nullptr)
            page->setBounds (area);

    // The layout is the same at every size, but whole pixels are at other places.
    shownPixels = pixelsPerUnit (content);
    board.resized();
    rig.resized();
}

void Editor::setTunerOpen (bool open)
{
    if (open)
        setAddOpen (false);

    tuner.setOpen (open);
    bottom.refresh (open);
    showAddButton();
}

void Editor::setBrowserOpen (bool open)
{
    if (open)
    {
        setAddOpen (false);
        setSettingsOpen (false);
    }

    browser.setOpen (open);
}

void Editor::setAddOpen (bool open)
{
    if (open)
    {
        setTunerOpen (false);
        setBrowserOpen (false);
        setSettingsOpen (false);
    }

    if (open)
        add.open (section == Section::amps || section == Section::cabs ? AddPanel::Kind::amps : AddPanel::Kind::pedals);
    else
        add.close();

    showAddButton();
}

void Editor::setSettingsOpen (bool open, SettingsView::Tab tab)
{
    if (open)
    {
        setBrowserOpen (false);
        setAddOpen (false);
    }

    settings.setOpen (open, tab);
}

bool Editor::showControlMenu (juce::Component& control, const juce::String& target)
{
    if (plugin.isApp())
        showTargetMenu (target, &control);

    return plugin.isApp();
}

void Editor::showTargetMenu (const juce::String& target, juce::Component* below)
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&look);
    menu.addSectionHeader (plugin.midi.nameOf (target));
    addMidiItems (menu, plugin, target);
    const auto options = juce::PopupMenu::Options().withDeletionCheck (*this);
    menu.showMenuAsync (below != nullptr ? options.withTargetComponent (below).withMousePosition() : options.withMousePosition());
}

bool Editor::keyPressed (const juce::KeyPress& key)
{
    const auto isUndo = key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier, 0);
    const auto isPlay = key == juce::KeyPress (juce::KeyPress::spaceKey) && studio != nullptr && studio->isVisible();
    const auto scene = key.getModifiers().isAnyModifierKeyDown() ? -1 : (int) key.getTextCharacter() - '1';
    const auto isScene = live.isVisible() && juce::isPositiveAndBelow (scene, Scenes::count);
    const auto isRedo = key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier, 0) || key == juce::KeyPress ('y', juce::ModifierKeys::commandModifier, 0);

    if (key.isKeyCode (juce::KeyPress::escapeKey) && plugin.midi.getLearning().isNotEmpty())
    {
        prompt.cancel.onClick();
        return true;
    }

    if (key.isKeyCode (juce::KeyPress::escapeKey) && settings.isVisible())
    {
        setSettingsOpen (false);
        return true;
    }

    if (key.isKeyCode (juce::KeyPress::escapeKey) && add.isVisible())
    {
        setAddOpen (false);
        return true;
    }

    // Also when something else was clicked in between
    if (add.isVisible() && ! isUndo && ! isRedo && add.keyPressed (key))
        return true;

    // Also in a DAW, if it hands them on
    if (key == juce::KeyPress::pageUpKey || key == juce::KeyPress::pageDownKey)
    {
        if (add.isVisible() || browser.isVisible() || settings.isVisible())
            return false;

        strip.presetBar.step (key == juce::KeyPress::pageDownKey ? 1 : -1);
        return true;
    }

    if (! juce::JUCEApplicationBase::isStandaloneApp() || (! isUndo && ! isRedo && ! isPlay && ! isScene))
        return false;

    if (isScene)
        plugin.scenes.go (scene);
    else if (isPlay)
        studio->togglePlay();
    else if (isUndo)
        plugin.history.undo();
    else
        plugin.history.redo();

    return true;
}

void Editor::setLive (bool wanted)
{
    if (wanted)
    {
        setTunerOpen (false);
        setBrowserOpen (false);
        setAddOpen (false);
    }

    viewSwitch.setLive (wanted);
    live.setOpen (wanted);
    showPages();
    refresh();

    if (plugin.isLive() != wanted)
        plugin.setLive (wanted);
}

void Editor::setSection (Section wanted)
{
    if (tuner.isVisible())
        setTunerOpen (false);

    setAddOpen (false);
    section = wanted;
    sections.setSection (section);
    if (section == Section::amps || section == Section::cabs)
        rig.setSection (section);
    showPages();
}

void Editor::showPages()
{
    const auto all = ! live.isVisible();
    for (auto* part : std::initializer_list<juce::Component*> { &strip, &sections, &chain, &bottom, &name })
        part->setVisible (all);

    board.setVisible (all && section == Section::pedals);
    rig.setVisible (all && (section == Section::amps || section == Section::cabs));
    if (studio != nullptr)
        studio->setVisible (all && section == Section::studio);
    showAddButton();
}

void Editor::showAddButton()
{
    const auto changes = section == Section::amps && plugin.getAmps().get()[(size_t) rig.getShownSlot()].amp.isNotEmpty();
    addButton.setChanges (changes);
    addButton.setButtonText (section == Section::pedals ? "Add pedal" : changes ? "Change amp" : "Add amp");
    addButton.setVisible (section != Section::studio && ! live.isVisible() && ! tuner.isVisible() && ! add.isVisible());
}

void Editor::show (const juce::String& id)
{
    for (int slot = 0; slot < AmpRig::slots; ++slot)
        if (id == AmpRig::slotID (slot))
        {
            rig.showSlot (slot);
            return setSection (Section::amps);
        }

    setSection (Section::pedals);
    board.show (id);
}

void Editor::changeListenerCallback (juce::ChangeBroadcaster*)
{
    board.update();
    rig.update();
    chain.update();
    strip.presetBar.update();
    browser.update();
    add.update();

    if (plugin.isLive() != live.isVisible())
        setLive (plugin.isLive());
    else if (live.isVisible())
        live.update();
}

void Editor::refresh()
{
    // The window came onto the screen, or moved to one with another scale.
    if (! juce::approximatelyEqual (shownPixels, pixelsPerUnit (content)))
        arrange();

    plugin.history.update();
    prompt.refresh();
    settings.refresh();

    if (studio != nullptr)
        studio->refresh();

    if (live.isVisible())
        return live.refresh();

    sections.setRecording (plugin.studio.isRecording());
    strip.refresh();
    bottom.refresh (tuner.isVisible());
    board.refresh();
    rig.refresh();
    showAddButton();
    chain.refresh();
    add.refresh();
    tuner.refresh();
}
}
