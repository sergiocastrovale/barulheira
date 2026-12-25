#include "Editor.h"

namespace barulheira
{
Editor::Editor (Plugin& p)
    : AudioProcessorEditor (p), strip (p), sections (p), board (p), rig (p), chain (p), bottom (p), tuner (p), browser (p),
      studio (p.isApp() ? std::make_unique<StudioView> (p) : nullptr), live (p), midi (p), prompt (p), plugin (p)
{
    setOpaque (true);

    content.setSize (baseWidth, baseHeight);
    addAndMakeVisible (content);

    for (auto* part : std::initializer_list<juce::Component*> { &strip, &sections, &board, &chain, &bottom })
        content.addAndMakeVisible (part);

    content.addChildComponent (rig);
    content.addChildComponent (tuner);
    content.addChildComponent (browser);
    if (studio != nullptr)
        content.addChildComponent (*studio);
    content.addChildComponent (live);
    content.addAndMakeVisible (liveSwitch);     // above both views
    content.addChildComponent (midi);
    content.addChildComponent (prompt);

    auto area = content.getLocalBounds();
    live.setBounds (area);
    liveSwitch.setBounds (TopStrip::leftPart + 3, 6, 46, stripHeight - 12);
    strip.setBounds (area.removeFromTop (stripHeight));
    browser.setBounds (area);
    midi.setBounds (area);
    prompt.setBounds (content.getLocalBounds().withSizeKeepingCentre (660, 60).withY (stripHeight + 14));
    sections.setBounds (area.removeFromTop (sectionsHeight));
    bottom.setBounds (area.removeFromBottom (bottomHeight));
    chain.setBounds (area.removeFromBottom (chainHeight));
    board.setBounds (area);
    rig.setBounds (area);
    tuner.setBounds (area);
    if (studio != nullptr)
        studio->setBounds (area);

    setLookAndFeel (&look);     // after adding the parts, which only then hear about it

    sections.onChange = [this] (Section wanted) { setSection (wanted); };
    liveSwitch.onClick = [this] { setLive (liveSwitch.getToggleState()); };
    chain.onShow = [this] (const juce::String& id) { show (id); };
    bottom.onTuner = [this] { setTunerOpen (! tuner.isVisible()); };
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
    setWantsKeyboardFocus (juce::JUCEApplicationBase::isStandaloneApp());

    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) baseWidth / baseHeight);
    setResizeLimits (juce::roundToInt (baseWidth * minScale), juce::roundToInt (baseHeight * minScale),
                     juce::roundToInt (baseWidth * maxScale), juce::roundToInt (baseHeight * maxScale));

    const auto scale = juce::jlimit (minScale, maxScale, p.getUiScale());
    ready = true;
    setSize (juce::roundToInt (baseWidth * scale), juce::roundToInt (baseHeight * scale));
    resized();  // setResizeLimits() may have chosen this very size already, and then setSize() does nothing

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

    const auto scale = (float) getWidth() / (float) baseWidth;
    content.setTransform (juce::AffineTransform::scale (scale));
    plugin.setUiScale (scale);
}

void Editor::setTunerOpen (bool open)
{
    tuner.setOpen (open);
    bottom.refresh (open);
}

void Editor::setBrowserOpen (bool open)
{
    browser.setOpen (open);
}

void Editor::setMidiOpen (bool open)
{
    if (open)
        setBrowserOpen (false);

    midi.setOpen (open);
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
    }

    liveSwitch.setToggleState (wanted, juce::dontSendNotification);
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

    section = wanted;
    sections.setSection (section);
    if (section == Section::amps || section == Section::cabs)
        rig.setSection (section);
    showPages();
}

void Editor::showPages()
{
    const auto all = ! live.isVisible();
    for (auto* part : std::initializer_list<juce::Component*> { &strip, &sections, &chain, &bottom })
        part->setVisible (all);

    board.setVisible (all && section == Section::pedals);
    rig.setVisible (all && (section == Section::amps || section == Section::cabs));
    if (studio != nullptr)
        studio->setVisible (all && section == Section::studio);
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

    if (plugin.isLive() != live.isVisible())
        setLive (plugin.isLive());
    else if (live.isVisible())
        live.update();
}

void Editor::refresh()
{
    plugin.history.update();
    prompt.refresh();
    midi.refresh();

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
    tuner.refresh();
}
}
