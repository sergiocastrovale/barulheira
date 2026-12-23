#include "TopStrip.h"

namespace barulheira
{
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
    title.setBounds (area.removeFromTop (22));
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
MonoStereoSwitch::MonoStereoSwitch (ParameterState& params) : juce::Button ("Mono"), attachment (params, "mono", *this)
{
    setClickingTogglesState (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    setTooltip ("Mono listens to the left input only, for a guitar in input 1. Stereo keeps left and right apart.");
}

void MonoStereoSwitch::paintButton (juce::Graphics& g, bool highlighted, bool)
{
    const auto area = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (colour::floor);
    g.fillRoundedRectangle (area, 6.0f);

    const auto half = area.getHeight() * 0.5f;
    const auto chosen = area.withHeight (half).translated (0.0f, getToggleState() ? 0.0f : half).reduced (3.0f);
    g.setColour (colour::raised.brighter (highlighted ? 0.15f : 0.05f));
    g.fillRoundedRectangle (chosen, 4.0f);

    g.setFont (Look::label (15.0f));
    g.setColour (getToggleState() ? colour::accent : colour::dim);
    g.drawText ("MONO", area.withHeight (half), juce::Justification::centred);
    g.setColour (getToggleState() ? colour::dim : colour::accent);
    g.drawText ("STEREO", area.withTrimmedTop (half), juce::Justification::centred);
}

//==============================================================================
PresetBar::PresetBar (Plugin& plugin) : presets (plugin.presets)
{
    for (auto* button : std::initializer_list<juce::Button*> { &previous, &next, &name, &saveButton, &saveAsButton, &moreButton })
    {
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        addAndMakeVisible (button);
    }

    previous.setTooltip ("Previous preset");
    next.setTooltip ("Next preset");
    name.setTooltip ("Choose a preset");
    moreButton.setTooltip ("Import, export, delete, open folder");
    moreButton.setTitle ("More preset actions");

    previous.onClick     = [this] { report (presets.step (-1)); };
    next.onClick         = [this] { report (presets.step (1)); };
    name.onClick         = [this] { showList(); };
    saveButton.onClick   = [this] { save(); };
    saveAsButton.onClick = [this] { startNaming(); };
    moreButton.onClick   = [this] { showMenu(); };

    nameEditor.setFont (Look::label (21.0f));
    nameEditor.setJustification (juce::Justification::centred);
    nameEditor.setInputRestrictions (60);
    nameEditor.setTitle ("Preset name");
    nameEditor.addListener (this);
    addChildComponent (nameEditor);

    refresh();
}

void PresetBar::refresh()
{
    name.setButtonText (presets.getCurrentName() + (presets.isModified() ? " *" : ""));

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
    const auto entry = presets.find (presets.getCurrentName());

    if (entry && ! entry->isFactory())
        report (presets.save (entry->name, true), "Saved");
    else
        startNaming();
}

void PresetBar::startNaming()
{
    const auto entry = presets.find (presets.getCurrentName());
    mayReplace = false;
    nameEditor.setText (entry && entry->isFactory() ? "My " + entry->name : presets.getCurrentName(), false);
    nameEditor.setVisible (true);
    name.setVisible (false);
    nameEditor.selectAll();
    nameEditor.grabKeyboardFocus();
    showMessage ("Type a name and press Enter. Esc cancels.", false);
    messageUntil = juce::Time::getMillisecondCounter() + 60000;
}

void PresetBar::finishNaming (bool keep)
{
    if (keep)
    {
        const auto wanted = nameEditor.getText();
        const auto result = presets.save (wanted, mayReplace);

        if (result.failed())
        {
            const auto existing = presets.find (wanted.trim());
            mayReplace = existing && ! existing->isFactory();
            showMessage (result.getErrorMessage() + (mayReplace ? " Press Enter again to replace it." : ""), true);
            return;
        }

        showMessage ("Saved", false);
    }
    else
    {
        showMessage ({}, false);
    }

    nameEditor.setVisible (false);
    name.setVisible (true);
    refresh();
}

void PresetBar::showList()
{
    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
    auto mine = false;
    menu.addSectionHeader ("Factory");

    for (const auto& entry : presets.getEntries())
    {
        if (! entry.isFactory() && ! std::exchange (mine, true))
            menu.addSectionHeader ("Yours");

        menu.addItem (entry.name, true, entry.name == presets.getCurrentName(), [this, entry] { report (presets.load (entry)); });
    }

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (name).withDeletionCheck (*this).withMinimumWidth (name.getWidth()));
}

void PresetBar::showMenu()
{
    const auto current = presets.find (presets.getCurrentName());
    const auto pattern = juce::String ("*") + Presets::fileExtension;

    juce::PopupMenu menu;
    menu.setLookAndFeel (&getLookAndFeel());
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

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (moreButton).withDeletionCheck (*this));
}

void PresetBar::resized()
{
    auto top = getLocalBounds().removeFromTop (40);
    previous.setBounds (top.removeFromLeft (40).reduced (12, 11));
    next.setBounds (top.removeFromRight (40).reduced (12, 11));
    name.setBounds (top);
    nameEditor.setBounds (top.reduced (0, 4));

    auto row = getLocalBounds().withTrimmedTop (46).removeFromTop (28).withSizeKeepingCentre (76 + 88 + 48, 28);
    saveButton.setBounds (row.removeFromLeft (76).reduced (4, 0));
    saveAsButton.setBounds (row.removeFromLeft (88).reduced (4, 0));
    moreButton.setBounds (row.reduced (4, 0));
}

void PresetBar::paint (juce::Graphics& g)
{
    g.setColour (colour::floor);
    g.fillRoundedRectangle (getLocalBounds().removeFromTop (40).toFloat(), 7.0f);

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
        g.drawFittedText (message, getLocalBounds().withTrimmedTop (76), juce::Justification::centred, 1);
    }
}

//==============================================================================
TopStrip::TopStrip (Plugin& p)
    : presetBar (p), plugin (p), inputMeter ("Input level"), outputMeter ("Output level"),
      input   (p, "INPUT",   "input",   {}, "Level of your guitar before everything else. Also sets how hard the pedals are driven."),
      gate    (p, "GATE",    "gate",    "gate_on", "Silences hiss below this level, before the pedals."),
      doubler (p, "DOUBLER", "doubler", "doubler_on", "Delays the right side by this much, which sounds like two guitars."),
      output  (p, "OUTPUT",  "output",  {}, "Level after everything else."),
      monoStereo (p.params)
{
    for (auto* child : std::initializer_list<juce::Component*> { &inputMeter, &outputMeter, &input, &gate, &doubler, &output, &monoStereo, &tunerButton, &presetBar })
        addAndMakeVisible (child);

    tunerButton.setTooltip ("Open the tuner. The output is silent while it is open.");
    tunerButton.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    tunerButton.onClick = [this] { if (onTuner) onTuner(); };
}

void TopStrip::refresh (bool tunerIsOpen)
{
    inputMeter.update (plugin.inputMeter.take());
    outputMeter.update (plugin.outputMeter.take());
    tunerButton.setToggleState (tunerIsOpen, juce::dontSendNotification);
    presetBar.refresh();

    // Neither makes sense on a mono track.
    const auto stereo = plugin.getTotalNumOutputChannels() > 1;
    doubler.setEnabled (stereo);
    monoStereo.setEnabled (stereo);
    monoStereo.setAlpha (stereo ? 1.0f : 0.35f);
}

void TopStrip::resized()
{
    auto area = getLocalBounds().reduced (20, 12);
    inputMeter.setBounds (area.removeFromLeft (10));
    outputMeter.setBounds (area.removeFromRight (10));
    area.reduce (10, 0);

    input.setBounds (area.removeFromLeft (92));
    gate.setBounds (area.removeFromLeft (92));
    area.removeFromLeft (10);
    monoStereo.setBounds (area.removeFromLeft (76).withSizeKeepingCentre (76, 62));

    output.setBounds (area.removeFromRight (92));
    doubler.setBounds (area.removeFromRight (92));
    area.removeFromRight (10);
    tunerButton.setBounds (area.removeFromRight (76).withSizeKeepingCentre (76, 36));

    presetBar.setBounds (area.withSizeKeepingCentre (460, area.getHeight()).withTrimmedTop (4));
}

void TopStrip::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, getHeight() - 1, getWidth(), 1);
}
}
