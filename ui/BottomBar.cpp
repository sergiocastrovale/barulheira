#include "BottomBar.h"

namespace barulheira
{
BottomBar::BottomBar (Plugin& p)
    : tempo (p), plugin (p), attachment (*p.params.getParameter ("mono"), [this] (float value)
      {
          mono.setToggleState (value > 0.5f, juce::dontSendNotification);
          stereo.setToggleState (value <= 0.5f, juce::dontSendNotification);
      })
{
    for (auto* button : { &tuner, &mono, &stereo, &sideA, &sideB, &undo, &redo, &size })
        addAndMakeVisible (button);
    addAndMakeVisible (tempo);
    addChildComponent (settings);
    settings.setVisible (p.isApp());
    size.onClick = [this] { if (onSize) onSize(); };
    settings.onClick = [this] { if (onSettings) onSettings(); };
    setProblem ({});

    // The app has one guitar, which is on both sides in any case.
    mono.setTooltip (p.isApp() ? "Mono: several amps play one after the other. Everything else sounds the same as in stereo"
                               : "Mono: listens to the left input only, for a guitar in input 1. Several amps play one after the other");
    stereo.setTooltip (p.isApp() ? "Stereo: several amps play side by side, the first left, the second right, a third in the middle. Everything else sounds the same as in mono"
                                 : "Stereo: keeps left and right apart. Of several amps, the first plays left, the second right, a third in the middle");
    undo.setBare (true);
    redo.setBare (true);

    setTarget (tuner, "tuner");
    setTarget (mono, "parameter:mono");
    setTarget (stereo, "parameter:mono");
    tuner.onClick  = [this] { if (onTuner) onTuner(); };
    mono.onClick   = [this] { attachment.setValueAsCompleteGesture (1.0f); };
    stereo.onClick = [this] { attachment.setValueAsCompleteGesture (0.0f); };
    for (const auto side : { 0, 1 })
        (side == 0 ? sideA : sideB).onClick = [this, side]
        {
            if (plugin.history.getSide() != side)
                plugin.history.switchSide();
            refreshHistory();
        };
    undo.onClick = [this] { plugin.history.undo(); refreshHistory(); };
    redo.onClick = [this] { plugin.history.redo(); refreshHistory(); };
    attachment.sendInitialUpdate();
}

void BottomBar::setProblem (const juce::String& problem)
{
    settings.setAlert (problem.isNotEmpty());
    settings.setTooltip (problem.isEmpty() ? juce::String ("Audio settings and MIDI") : problem + " Click for the audio settings");
}

void BottomBar::refresh (bool tunerIsOpen)
{
    tuner.setToggleState (tunerIsOpen, juce::dontSendNotification);
    tempo.refresh();
    refreshHistory();

    // The choice makes no sense on a mono track.
    const auto possible = plugin.getTotalNumOutputChannels() > 1;
    for (auto* button : { &mono, &stereo })
    {
        button->setEnabled (possible);
        button->setAlpha (possible ? 1.0f : 0.35f);
    }
}

void BottomBar::refreshHistory()
{
    auto& history = plugin.history;

    // In a DAW these keys belong to the DAW.
    const auto show = [] (juce::Button& button, bool possible, const juce::String& what, const juce::String& step, const juce::KeyPress& key)
    {
        button.setEnabled (possible);
        button.setTooltip (! possible ? "Nothing to " + what.toLowerCase()
                                      : what + ": " + step + (juce::JUCEApplicationBase::isStandaloneApp() ? " (" + key.getTextDescription() + ")" : juce::String()));
    };
    show (undo, history.canUndo(), "Undo", history.getUndoText(), { 'z', juce::ModifierKeys::commandModifier, 0 });
    show (redo, history.canRedo(), "Redo", history.getRedoText(), { 'z', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier, 0 });

    for (const auto side : { 0, 1 })
    {
        auto& button = side == 0 ? sideA : sideB;
        const auto heard = history.getSide() == side;
        button.setToggleState (heard, juce::dontSendNotification);
        button.setTooltip ("Keeps two sounds to compare. " + (heard ? "You hear " + History::sideName (side) : "Click for " + History::sideName (side)) + ".");
    }
}

void BottomBar::resized()
{
    constexpr auto width = 28, height = 26, space = 10;
    auto row = getLocalBounds().reduced (20, (getHeight() - height) / 2);
    tuner.setBounds (row.removeFromLeft (width));
    row.removeFromLeft (space);
    mono.setBounds (row.removeFromLeft (width));
    stereo.setBounds (row.removeFromLeft (width));
    row.removeFromLeft (space);
    sideA.setBounds (row.removeFromLeft (width));
    sideB.setBounds (row.removeFromLeft (width));
    if (settings.isVisible())
    {
        settings.setBounds (row.removeFromRight (width));
        row.removeFromRight (space / 2);
    }
    size.setBounds (row.removeFromRight (width));
    row.removeFromRight (2 * space);
    tempo.setBounds (row.removeFromRight (TempoBar::widthFor (row.getHeight(), plugin.isApp())));
    row.removeFromRight (space);
    redo.setBounds (row.removeFromRight (height));
    undo.setBounds (row.removeFromRight (height));
}

void BottomBar::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, 0, getWidth(), 1);

    // One frame around both shows that they belong together.
    for (const auto& [left, right] : { std::pair (&mono, &stereo), { &sideA, &sideB } })
    {
        const auto group = left->getBounds().getUnion (right->getBounds()).toFloat();
        g.setColour (colour::floor);
        g.fillRoundedRectangle (group, 6.0f);
        g.setColour (colour::line);
        g.drawRoundedRectangle (group.reduced (0.5f), 6.0f, 1.0f);
    }

    g.drawRoundedRectangle (tuner.getBounds().toFloat().reduced (0.5f), 6.0f, 1.0f);

    g.fillRect ((tempo.getRight() + size.getX()) / 2, size.getY(), 1, size.getHeight());
}
}
