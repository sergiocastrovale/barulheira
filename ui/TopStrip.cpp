#include "TopStrip.h"

namespace barulheira
{
namespace
{
constexpr int nameHeight = 36, buttonHeight = 26;       // of the presets
constexpr int meterHeight = 83;
}

//==============================================================================
Dial::Dial (Plugin& plugin, const juce::String& text, const juce::String& parameterID, const juce::String& switchID, const juce::String& tooltip)
{
    auto* parameter = plugin.params.getParameter (parameterID);

    title.setButtonText (text);
    title.isSwitch = switchID.isNotEmpty();
    title.setInterceptsMouseClicks (title.isSwitch, false);
    title.setTooltip (tooltip);
    addAndMakeVisible (title);

    slider.setTitle (parameter->getName (64));
    slider.setTooltip (tooltip);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 78, 18);
    slider.setMouseDragSensitivity (220);
    slider.setVelocityModeParameters (0.4, 1, 0.09, false);
    if (parameter->getLabel().isNotEmpty())
        slider.setTextValueSuffix (" " + parameter->getLabel());
    addAndMakeVisible (slider);
    sliderAttachment = std::make_unique<ParameterState::SliderAttachment> (plugin.params, parameterID, slider);
    slider.setDoubleClickReturnValue (true, parameter->convertFrom0to1 (parameter->getDefaultValue()));

    if (title.isSwitch)
    {
        title.setTitle (plugin.params.getParameter (switchID)->getName (64));
        title.setClickingTogglesState (true);
        title.setMouseCursor (juce::MouseCursor::PointingHandCursor);
        title.onStateChange = [this] { showState(); };
        switchAttachment = std::make_unique<ParameterState::ButtonAttachment> (plugin.params, switchID, title);
        showState();
    }
}

void Dial::showState()
{
    const auto dimmed = title.isSwitch && ! title.getToggleState();

    if ((bool) slider.getProperties()["dimmed"] != dimmed)
    {
        slider.getProperties().set ("dimmed", dimmed);
        slider.repaint();
    }
}

void Dial::enablementChanged()
{
    setAlpha (isEnabled() ? 1.0f : 0.35f);
}

void Dial::resized()
{
    auto area = getLocalBounds();
    title.setBounds (area.removeFromTop (18));
    slider.setBounds (area);
}

void Dial::Title::paintButton (juce::Graphics& g, bool highlighted, bool)
{
    const auto font = Look::label (15.0f);
    const auto width = juce::GlyphArrangement::getStringWidth (font, getButtonText());
    const auto light = isSwitch ? 16.0f : 0.0f;
    auto area = getLocalBounds().toFloat().withSizeKeepingCentre (width + light + 2.0f, (float) getHeight());

    if (isSwitch)
    {
        const auto dot = area.removeFromLeft (light).withSizeKeepingCentre (9.0f, 9.0f).translated (-2.0f, 0.0f);
        g.setColour (getToggleState() ? colour::accent : colour::line);
        g.fillEllipse (dot);
        g.setColour (highlighted ? colour::text : colour::dim);
        g.drawEllipse (dot, 1.0f);
    }

    g.setColour (highlighted || (isSwitch && getToggleState()) ? colour::text : colour::dim);
    g.setFont (font);
    g.drawText (getButtonText(), area, juce::Justification::centredLeft, false);
}

//==============================================================================
MeterView::MeterView (const juce::String& name)
{
    setTitle (name);
    setTooltip (name + ", -60 to 0 dB. The light on top means clipping. Click to reset it.");
}

void MeterView::update (float peak)
{
    const auto wanted = juce::jlimit (0.0f, 1.0f, juce::Decibels::gainToDecibels (peak, -60.0f) / 60.0f + 1.0f);
    const auto now = juce::jmax (wanted, level - 0.03f);
    const auto clips = clipped || peak >= 1.0f;

    if (std::abs (now - level) > 0.001f || clips != clipped)
    {
        level = now;
        clipped = clips;
        repaint();
    }
}

void MeterView::paint (juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    const auto light = area.removeFromTop (8.0f);
    area.removeFromTop (3.0f);

    g.setColour (clipped ? colour::bad : colour::line);
    g.fillRoundedRectangle (light, 2.0f);
    g.setColour (colour::floor);
    g.fillRoundedRectangle (area, 2.0f);

    if (level > 0.0f)
    {
        const auto bar = area.withTop (area.getBottom() - level * area.getHeight());
        juce::ColourGradient gradient (colour::good, 0.0f, area.getBottom(), colour::bad, 0.0f, area.getY(), false);
        gradient.addColour (0.70, colour::good);
        gradient.addColour (0.88, colour::accent);
        g.setGradientFill (gradient);
        g.fillRoundedRectangle (bar, 2.0f);
    }
}

void MeterView::mouseDown (const juce::MouseEvent&)
{
    clipped = false;
    repaint();
}

//==============================================================================
LimiterButton::LimiterButton (Plugin& plugin) : juce::Button ("Limiter"), attachment (plugin.params, "limiter", *this)
{
    setClickingTogglesState (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    setTooltip ("Protects ears and speakers: nothing gets louder than " + juce::String (juce::roundToInt (dsp::Limiter::ceilingDb)) + " dB. Red: it is turning the sound down. Turn OUTPUT down if that happens often.");
}

void LimiterButton::update (float gain)
{
    const auto now = juce::Time::getMillisecondCounter();

    if (gain < 0.99f)
        workingUntil = now + 250;

    if (const auto works = now < workingUntil; std::exchange (working, works) != works)
        repaint();
}

void LimiterButton::paintButton (juce::Graphics& g, bool highlighted, bool)
{
    auto area = getLocalBounds().toFloat();
    const auto light = area.removeFromTop (18.0f).withSizeKeepingCentre (10.0f, 10.0f);
    g.setColour (working ? colour::bad : getToggleState() ? colour::accent : colour::line);
    g.fillEllipse (light);
    g.setColour (highlighted ? colour::text : colour::dim);
    g.drawEllipse (light, 1.0f);

    g.setColour (highlighted || getToggleState() ? colour::text : colour::dim);
    g.setFont (Look::label (15.0f));
    g.drawText ("LIMIT", area, juce::Justification::centredTop, false);
}

//==============================================================================
void CompareButton::setSide (int wanted)
{
    if (wanted == side)
        return;

    side = wanted;
    setTooltip ("Keeps two sounds to compare. You hear " + History::sideName (side) + ". Click for " + History::sideName (1 - side) + ".");
    repaint();
}

void CompareButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto area = getLocalBounds().toFloat();
    g.setColour (colour::raised.brighter (down ? 0.15f : highlighted ? 0.07f : 0.0f));
    g.fillRoundedRectangle (area, 5.0f);
    g.setFont (Look::label (16.0f));

    for (int i = 0; i < 2; ++i)
    {
        const auto half = area.withWidth (0.5f * area.getWidth()).translated (0.5f * area.getWidth() * (float) i, 0.0f);

        if (i == side)
        {
            g.setColour (colour::accent);
            g.fillRoundedRectangle (half.reduced (3.0f), 3.5f);
        }

        g.setColour (i == side ? colour::floor : colour::dim);
        g.drawText (History::sideName (i), half, juce::Justification::centred, false);
    }
}

//==============================================================================
PresetBar::PresetBar (Plugin& plugin) : history (plugin.history), presets (plugin.presets)
{
    for (auto* button : std::initializer_list<juce::Button*> { &previous, &next, &star, &name, &undo, &redo, &saveButton, &saveAsButton, &moreButton, &compare })
    {
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        addAndMakeVisible (button);
    }

    previous.setTooltip ("Previous preset");
    next.setTooltip ("Next preset");
    name.setTooltip ("Choose a preset");
    moreButton.setTooltip ("Folders, import, export, delete, copy to the other sound");
    moreButton.setTitle ("More preset actions");

    previous.onClick     = [this] { report (presets.step (-1)); };
    next.onClick         = [this] { report (presets.step (1)); };
    name.onClick         = [this] { if (onBrowse != nullptr) onBrowse(); };
    star.onClick         = [this] { if (const auto current = presets.getCurrent()) setFavourite (*current, ! current->isFavourite); };
    undo.onClick         = [this] { history.undo(); refresh(); };
    redo.onClick         = [this] { history.redo(); refresh(); };
    compare.onClick      = [this] { history.switchSide(); refresh(); };
    saveButton.onClick   = [this] { save(); };
    saveAsButton.onClick = [this] { show (createFolderList ([this] (const juce::String& folder) { startNaming (folder); }, presets.getCurrent() && ! presets.getCurrent()->isFactory() ? presets.getCurrentFolder() : juce::String()), saveAsButton); };
    moreButton.onClick   = [this] { show (createMore(), moreButton); };

    nameEditor.setFont (Look::label (21.0f));
    nameEditor.setJustification (juce::Justification::centred);
    nameEditor.setInputRestrictions (60);
    nameEditor.addListener (this);
    addChildComponent (nameEditor);

    update();
}

void PresetBar::update()
{
    const auto current = presets.getCurrent();
    star.setEnabled (current.has_value());
    star.setToggleState (current && current->isFavourite, juce::dontSendNotification);
    star.setTooltip (star.getToggleState() ? "Take this preset out of the favourites" : "Add this preset to the favourites");
    refresh();
}

void PresetBar::load (const Presets::Entry& entry)
{
    report (presets.load (entry));
}

void PresetBar::setFavourite (const Presets::Entry& entry, bool wanted)
{
    report (presets.setFavourite (entry, wanted));
}

void PresetBar::refresh()
{
    // In a DAW these keys belong to the DAW.
    const auto show = [] (juce::Button& button, bool possible, const juce::String& what, const juce::String& step, const juce::KeyPress& key)
    {
        button.setEnabled (possible);
        button.setTooltip (! possible ? "Nothing to " + what.toLowerCase()
                                      : what + ": " + step + (juce::JUCEApplicationBase::isStandaloneApp() ? " (" + key.getTextDescription() + ")" : juce::String()));
    };
    show (undo, history.canUndo(), "Undo", history.getUndoText(), { 'z', juce::ModifierKeys::commandModifier, 0 });
    show (redo, history.canRedo(), "Redo", history.getRedoText(), { 'z', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier, 0 });
    compare.setSide (history.getSide());

    const auto folder = presets.getCurrentFolder();
    name.setButtonText ((folder.isEmpty() ? juce::String() : folder + " / ") + presets.getCurrentName() + (presets.isModified() ? " *" : ""));

    if (message.isNotEmpty() && juce::Time::getMillisecondCounter() > messageUntil)
    {
        message.clear();
        repaint();
    }
}

void PresetBar::report (const juce::Result& result, const juce::String& success)
{
    showMessage (result.wasOk() ? success : result.getErrorMessage(), result.failed());
    refresh();
}

void PresetBar::showMessage (const juce::String& text, bool isError)
{
    message = text;
    messageIsError = isError;
    messageUntil = juce::Time::getMillisecondCounter() + (isError ? 9000 : 3000);
    repaint();
}

void PresetBar::save()
{
    const auto entry = presets.getCurrent();

    if (entry && ! entry->isFactory())
        report (presets.save (entry->name, true, entry->folder), "Saved");
    else
        saveAsButton.onClick();
}

void PresetBar::ask (const juce::String& title, const juce::String& text, std::function<bool (const juce::String&)> done)
{
    whenNamed = std::move (done);
    mayReplace = false;
    nameEditor.setTitle (title);
    nameEditor.setText (text, false);
    nameEditor.setVisible (true);
    name.setVisible (false);
    nameEditor.selectAll();
    nameEditor.grabKeyboardFocus();
    showMessage (title + ": type and press Enter. Esc cancels.", false);
    messageUntil = juce::Time::getMillisecondCounter() + 60000;
}

void PresetBar::startNaming (const juce::String& inFolder)
{
    const auto entry = presets.getCurrent();
    const auto suggestion = entry && entry->isFactory() ? "My " + entry->name : presets.getCurrentName();

    ask (inFolder.isEmpty() ? juce::String ("Name of the preset") : "Name of the preset in \"" + inFolder + "\"", suggestion, [this, inFolder] (const juce::String& wanted)
    {
        const auto result = presets.save (wanted, mayReplace, inFolder);

        if (result.failed())
        {
            const auto path = Presets::Entry { Presets::legalName (wanted), {}, inFolder, {} }.path();
            const auto existing = presets.find (path);
            mayReplace = existing && ! existing->isFactory() && existing->path().equalsIgnoreCase (path);
            showMessage (result.getErrorMessage() + (mayReplace ? " Press Enter again to replace it." : ""), true);
            return false;
        }

        showMessage ("Saved", false);
        return true;
    });
}

void PresetBar::startFolder (std::function<void (const juce::String&)> then)
{
    ask ("Name of the new folder", {}, [this, then] (const juce::String& wanted)
    {
        const auto result = presets.createFolder (wanted);
        showMessage (result.wasOk() ? juce::String ("Folder made") : result.getErrorMessage(), result.failed());

        if (result.wasOk() && then != nullptr)
            afterwards = [then, folder = Presets::legalName (wanted)] { then (folder); };         // may ask for a name again

        return result.wasOk();
    });
}

void PresetBar::finishNaming (bool keep)
{
    if (! nameEditor.isVisible() || (keep && ! whenNamed (nameEditor.getText())))
        return;

    if (! keep)
        showMessage ({}, false);

    nameEditor.setVisible (false);
    name.setVisible (true);
    refresh();

    if (const auto then = std::exchange (afterwards, nullptr))
        then();
}

void PresetBar::show (juce::PopupMenu menu, juce::Component& below)
{
    menu.setLookAndFeel (&getLookAndFeel());
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (below).withDeletionCheck (*this).withMinimumWidth (below.getWidth()));
}

juce::PopupMenu PresetBar::createFolderList (std::function<void (const juce::String&)> choose, const juce::String& ticked)
{
    juce::PopupMenu menu;
    menu.addItem ("No folder", true, ticked.isEmpty(), [choose] { choose ({}); });

    for (const auto& folder : presets.getFolders())
        menu.addItem (folder, true, folder == ticked, [choose, folder] { choose (folder); });

    menu.addSeparator();
    menu.addItem ("New folder...", [this, choose] { startFolder (choose); });
    return menu;
}

juce::PopupMenu PresetBar::createMore()
{
    const auto current = presets.getCurrent();
    const auto pattern = juce::String ("*") + Presets::fileExtension;

    juce::PopupMenu menu;
    menu.addItem ("New folder...", [this] { startFolder(); });

    if (current && ! current->isFactory())
        menu.addSubMenu ("Move \"" + current->name + "\" to", createFolderList ([this, entry = *current] (const juce::String& folder) { report (presets.move (entry, folder), "Moved"); }, current->folder));

    menu.addSeparator();
    menu.addItem ("Copy " + History::sideName (history.getSide()) + " to " + History::sideName (1 - history.getSide()), [this]
    {
        history.copyToOtherSide();
        showMessage ("Copied to " + History::sideName (1 - history.getSide()), false);
    });
    menu.addSeparator();
    menu.addItem ("Import...", [this, pattern]
    {
        chooser = std::make_unique<juce::FileChooser> ("Import a preset", juce::File::getSpecialLocation (juce::File::userHomeDirectory), pattern);
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this] (const juce::FileChooser& c)
        {
            if (c.getResult() != juce::File())
                report (presets.import (c.getResult()), "Imported");
        });
    });
    menu.addItem ("Export...", [this, pattern]
    {
        const auto suggested = juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile (presets.getCurrentName() + Presets::fileExtension);
        chooser = std::make_unique<juce::FileChooser> ("Export this preset", suggested, pattern);
        chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting,
                              [this] (const juce::FileChooser& c)
        {
            if (c.getResult() != juce::File())
                report (presets.exportTo (c.getResult()), "Exported");
        });
    });
    menu.addItem ("Open preset folder", [this]
    {
        presets.getFolder().createDirectory();
        presets.getFolder().revealToUser();
    });
    menu.addSeparator();

    if (current && ! current->isFactory())
    {
        juce::PopupMenu confirm;
        confirm.addItem ("Yes, delete it", [this, entry = *current] { report (presets.remove (entry), "Deleted"); });
        menu.addSubMenu ("Delete \"" + current->name + "\"", confirm);
    }
    else
    {
        menu.addItem ("Delete (not possible for factory presets)", false, false, nullptr);
    }

    if (const auto folders = presets.getFolders(); ! folders.isEmpty())
    {
        juce::PopupMenu choice;

        for (const auto& folder : folders)
        {
            auto count = 0;
            for (const auto& entry : presets.getEntries())
                count += ! entry.isFactory() && entry.folder == folder ? 1 : 0;

            juce::PopupMenu confirm;
            confirm.addItem (count == 0 ? juce::String ("Yes, delete it") : "Yes, delete it with " + juce::String (count) + (count == 1 ? " preset" : " presets"),
                             [this, folder] { report (presets.removeFolder (folder), "Deleted"); });
            choice.addSubMenu (folder, confirm);
        }

        menu.addSubMenu ("Delete a folder", choice);
    }

    return menu;
}

void PresetBar::resized()
{
    auto top = getLocalBounds().removeFromTop (nameHeight);
    previous.setBounds (top.removeFromLeft (40).reduced (12, 9));
    next.setBounds (top.removeFromRight (40).reduced (12, 9));
    star.setBounds (top.removeFromLeft (30).withSizeKeepingCentre (30, 30));
    top.removeFromRight (6);
    name.setBounds (top);
    nameEditor.setBounds (top.reduced (0, 2));

    const auto below = getLocalBounds().withTrimmedTop (nameHeight + 5).removeFromTop (buttonHeight);
    undo.setBounds (below.withWidth (32).translated (28, 0));
    redo.setBounds (below.withWidth (32).translated (62, 0));
    compare.setBounds (below.withLeft (below.getRight() - 94).withWidth (64));

    auto row = below.withSizeKeepingCentre (76 + 88 + 48, buttonHeight);
    saveButton.setBounds (row.removeFromLeft (76).reduced (4, 0));
    saveAsButton.setBounds (row.removeFromLeft (88).reduced (4, 0));
    moreButton.setBounds (row.reduced (4, 0));
}

void PresetBar::paint (juce::Graphics& g)
{
    g.setColour (colour::floor);
    g.fillRoundedRectangle (getLocalBounds().removeFromTop (nameHeight).toFloat(), 7.0f);

    if (name.isVisible())
    {
        // Says that the name opens a list.
        const auto at = name.getBounds().toFloat().getRight() - 22.0f, middle = name.getBounds().toFloat().getCentreY();
        juce::Path arrow;
        arrow.startNewSubPath (at - 5.0f, middle - 2.0f);
        arrow.lineTo (at, middle + 3.0f);
        arrow.lineTo (at + 5.0f, middle - 2.0f);
        g.setColour (colour::dim);
        g.strokePath (arrow, juce::PathStrokeType (1.6f));
    }

    if (message.isNotEmpty())
    {
        g.setColour (messageIsError ? colour::accent : colour::dim);
        g.setFont (Look::label (14.0f));
        g.drawFittedText (message, getLocalBounds().withTrimmedTop (nameHeight + 5 + buttonHeight), juce::Justification::centred, 1);
    }
}

//==============================================================================
TopStrip::TopStrip (Plugin& p)
    : presetBar (p), plugin (p), inputMeter ("Input level"), outputMeter ("Output level"),
      input   (p, "INPUT",   "input",   {}, "Level of your guitar before everything else. Also sets how hard the pedals are driven."),
      gate    (p, "GATE",    "gate",    "gate_on", "Silences hiss below this level, before the pedals."),
      doubler (p, "DOUBLER", "doubler", "doubler_on", "Delays the right side by this much, which sounds like two guitars."),
      output  (p, "OUTPUT",  "output",  {}, "Level after everything else."),
      limiter (p)
{
    for (auto* child : std::initializer_list<juce::Component*> { &inputMeter, &outputMeter, &input, &gate, &doubler, &output, &limiter, &presetBar })
        addAndMakeVisible (child);
}

void TopStrip::refresh()
{
    inputMeter.update (plugin.inputMeter.take());
    outputMeter.update (plugin.outputMeter.take());
    limiter.update (plugin.limiterLight.take());
    presetBar.refresh();

    // Makes no sense on a mono track.
    doubler.setEnabled (plugin.getTotalNumOutputChannels() > 1);
}

void TopStrip::resized()
{
    auto area = getLocalBounds().reduced (20, 6);
    inputMeter.setBounds (area.removeFromLeft (10).withSizeKeepingCentre (10, meterHeight));
    outputMeter.setBounds (area.removeFromRight (10).withSizeKeepingCentre (10, meterHeight));
    area.reduce (10, 0);

    input.setBounds (area.removeFromLeft (92));
    gate.setBounds (area.removeFromLeft (92));

    limiter.setBounds (area.removeFromRight (46).withSizeKeepingCentre (46, 38));
    output.setBounds (area.removeFromRight (92));
    doubler.setBounds (area.removeFromRight (92));

    presetBar.setBounds (getLocalBounds().withSizeKeepingCentre (460, area.getHeight()));
}

void TopStrip::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, getHeight() - 1, getWidth(), 1);
}
}
