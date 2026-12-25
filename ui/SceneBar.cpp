#include "SceneBar.h"
#include "MidiView.h"

namespace barulheira
{
SceneBar::SceneButton::SceneButton (int n) : juce::Button ("Scene " + juce::String (n)), number (n)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
    show ({}, false, false);
}

void SceneBar::SceneButton::show (const juce::String& newName, bool isUsed, bool isCurrent)
{
    if (newName == name && isUsed == used && isCurrent == getToggleState() && getTooltip().isNotEmpty())
        return;

    name = newName;
    used = isUsed;
    setToggleState (isCurrent, juce::dontSendNotification);
    setTitle (getName() + (name.isEmpty() ? juce::String() : ", " + name));
    setTooltip (getTitle() + (used ? ". " : ", not used yet. It starts as a copy of the one you come from. ") + "Same pedals and amps, own knobs and switches. Right-click: name, copy, reset"
                + (juce::JUCEApplicationBase::isStandaloneApp() ? ". Key: " + juce::String (number) : juce::String()));
    repaint();
}

void SceneBar::SceneButton::mouseDown (const juce::MouseEvent& e)
{
    if (e.mods.isPopupMenu())
        onMenu();
    else
        juce::Button::mouseDown (e);
}

void SceneBar::SceneButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto area = getLocalBounds().toFloat().reduced (1.0f);
    const auto on = getToggleState();
    const auto height = area.getHeight();

    g.setColour ((on ? colour::accent : used ? colour::raised : colour::floor).brighter (down ? 0.2f : highlighted && ! on ? 0.08f : 0.0f));
    g.fillRoundedRectangle (area, 0.17f * height);
    g.setColour (on ? colour::accent : highlighted ? colour::dim : colour::line);
    g.drawRoundedRectangle (area, 0.17f * height, 1.0f);

    const auto ink = on ? colour::floor : used || highlighted ? colour::text : colour::dim;
    const auto numberFont = Look::label (0.62f * height), nameFont = Look::label (0.5f * height);
    const auto digit = juce::String (number);
    const auto digitWidth = juce::GlyphArrangement::getStringWidth (numberFont, digit), gap = name.isEmpty() ? 0.0f : 0.22f * height;
    const auto nameWidth = juce::jmin (juce::GlyphArrangement::getStringWidth (nameFont, name) + 1.0f, area.getWidth() - digitWidth - gap - 0.4f * height);
    auto inside = area.withSizeKeepingCentre (digitWidth + gap + (name.isEmpty() ? 0.0f : nameWidth) + 1.0f, height);

    g.setColour (ink);
    g.setFont (numberFont);
    g.drawText (digit, inside.removeFromLeft (digitWidth + 1.0f), juce::Justification::centredLeft, false);

    if (name.isNotEmpty())
    {
        g.setFont (nameFont);
        g.drawText (name, inside.withTrimmedLeft (gap), juce::Justification::centredLeft, true);
    }
}

//==============================================================================
SceneBar::SceneBar (Plugin& p) : plugin (p)
{
    for (int scene = 0; scene < Scenes::count; ++scene)
    {
        auto& button = buttons[(size_t) scene];
        button = std::make_unique<SceneButton> (scene + 1);
        button->onClick = [this, scene] { plugin.scenes.go (scene); refresh(); };
        button->onMenu = [this, scene]
        {
            auto menu = createMenu (scene);
            menu.setLookAndFeel (&getLookAndFeel());
            menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (getButton (scene)).withDeletionCheck (*this));
        };
        addAndMakeVisible (*button);
    }

    field.setJustification (juce::Justification::centred);
    field.setInputRestrictions (24);
    field.addListener (this);
    addChildComponent (field);
    refresh();
}

juce::PopupMenu SceneBar::createMenu (int scene)
{
    juce::PopupMenu menu, copy;
    menu.addSectionHeader (getButton (scene).getTitle());
    menu.addItem ("Rename", [this, scene] { startNaming (scene); });

    for (int other = 0; other < Scenes::count; ++other)
        if (other != scene)
            copy.addItem (getButton (other).getTitle(), [this, scene, other] { plugin.scenes.copy (scene, other); refresh(); });

    menu.addSubMenu ("Copy to", copy);
    addMidiItems (menu, plugin, MidiControl::sceneTarget (scene));
    menu.addItem ("Reset to the saved preset", plugin.presets.canResetScene(), false, [this, scene] { plugin.presets.resetScene (scene); refresh(); });
    return menu;
}

void SceneBar::startNaming (int scene)
{
    named = scene;
    field.setBounds (getButton (scene).getBounds());
    field.setFont (Look::label (0.5f * (float) getHeight()));
    field.setTitle ("Name of scene " + juce::String (scene + 1));
    field.setText (plugin.scenes.getName (scene), false);
    field.setVisible (true);
    field.selectAll();
    field.grabKeyboardFocus();
}

void SceneBar::finishNaming (bool keep)
{
    if (const auto scene = std::exchange (named, -1); scene >= 0)
    {
        field.setVisible (false);

        if (keep && field.getText().trim() != plugin.scenes.getName (scene))
            plugin.scenes.setName (scene, field.getText());

        refresh();
    }
}

void SceneBar::refresh()
{
    const auto current = plugin.scenes.getCurrent();

    for (int scene = 0; scene < Scenes::count; ++scene)
        getButton (scene).show (plugin.scenes.getName (scene), plugin.scenes.isUsed (scene), scene == current);
}

void SceneBar::resized()
{
    const auto gap = juce::jmax (4, getHeight() / 6);
    const auto width = (getWidth() - gap * (Scenes::count - 1)) / Scenes::count;

    for (int scene = 0; scene < Scenes::count; ++scene)
        getButton (scene).setBounds (scene * (width + gap), 0, width, getHeight());
}
}
