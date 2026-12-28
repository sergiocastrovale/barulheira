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
    for (auto* button : { &tuner, &mono, &stereo, &sideA, &sideB, &undo, &redo })
        addAndMakeVisible (button);
    addAndMakeVisible (tempo);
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
    constexpr auto width = 34, height = 26, space = 10;
    auto row = getLocalBounds().reduced (20, (getHeight() - height) / 2);
    tuner.setBounds (row.removeFromLeft (width));
    row.removeFromLeft (space);
    mono.setBounds (row.removeFromLeft (width));
    stereo.setBounds (row.removeFromLeft (width));
    row.removeFromLeft (space);
    sideA.setBounds (row.removeFromLeft (width));
    sideB.setBounds (row.removeFromLeft (width));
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

    g.setColour (colour::dim.withAlpha (0.8f));
    g.setFont (Look::brand (15.0f));
    g.drawText ("barulheira", getLocalBounds(), juce::Justification::centred);
}
}
