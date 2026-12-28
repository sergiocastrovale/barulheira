#include "Editor.h"

namespace barulheira
{
Editor::Editor (Plugin& p)
    : AudioProcessorEditor (p), strip (p), sections (p), board (p), rig (p), chain (p), bottom (p), tuner (p), add (p), browser (p),
      studio (p.isApp() ? std::make_unique<StudioView> (p) : nullptr), live (p), settings (p), prompt (p), plugin (p)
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
        rig.showSlot (leaves && ! plugin.getAmps().isEmpty() ? 1 - slot : slot);
    };
    bottom.onTuner = [this] { setTunerOpen (! tuner.isVisible()); };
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

    setResizable (true, ! p.isApp());           // the window of the app has the corner
    setResizeLimits (juce::roundToInt (baseWidth * minScale), juce::roundToInt (baseHeight * minScale), largestWidth, largestHeight);

    auto size = p.getWindowSize().value_or (juce::Point<int> (baseWidth, baseHeight));

    // A project may come from a computer with a larger screen. The host needs some room for its own title and buttons.
    if (p.wrapperType == juce::AudioProcessor::wrapperType_VST3)
    {
        juce::Point<int> room;
        for (const auto& display : juce::Desktop::getInstance().getDisplays().displays)
            room = { juce::jmax (room.x, juce::roundToInt (display.userBounds.getWidth()) - 20), juce::jmax (room.y, juce::roundToInt (display.userBounds.getHeight()) - 80) };
        if (room.x > 0 && room.y > 0)
            size = { juce::jmin (size.x, room.x), juce::jmin (size.y, room.y) };
    }

    ready = true;
    setSize (juce::jlimit (juce::roundToInt (baseWidth * minScale), largestWidth, size.x), juce::jlimit (juce::roundToInt (baseHeight * minScale), largestHeight, size.y));
    resized();  // setResizeLimits() may have chosen this very size already, and then setSize() does nothing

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

    // As large as it fits. What is left then belongs to the content.
    const auto scale = juce::jlimit (minScale, maxScale, juce::jmin ((float) getWidth() / (float) baseWidth, (float) getHeight() / (float) baseHeight));
    const auto cover = [scale] (int size) { return (int) std::ceil ((float) size / scale - 0.01f); };
    content.setTransform (juce::AffineTransform::scale (scale));
    content.setSize (cover (getWidth()), cover (getHeight()));
    arrange();
    plugin.setWindowSize ({ getWidth(), getHeight() });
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
    addButton.setButtonText (section == Section::pedals ? "Add a pedal" : "Add an amp");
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
    chain.refresh();
    add.refresh();
    tuner.refresh();
}
}
