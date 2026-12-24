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
    for (auto* button : { &tuner, &mono, &stereo })
        addAndMakeVisible (button);
    addAndMakeVisible (tempo);

    tuner.onClick  = [this] { if (onTuner) onTuner(); };
    mono.onClick   = [this] { attachment.setValueAsCompleteGesture (1.0f); };
    stereo.onClick = [this] { attachment.setValueAsCompleteGesture (0.0f); };
    attachment.sendInitialUpdate();
}

void BottomBar::refresh (bool tunerIsOpen)
{
    tuner.setToggleState (tunerIsOpen, juce::dontSendNotification);
    tempo.refresh();

    // The choice makes no sense on a mono track.
    const auto possible = plugin.getTotalNumOutputChannels() > 1;
    for (auto* button : { &mono, &stereo })
    {
        button->setEnabled (possible);
        button->setAlpha (possible ? 1.0f : 0.35f);
    }
}

void BottomBar::resized()
{
    auto row = getLocalBounds().reduced (20, (getHeight() - 34) / 2);
    tuner.setBounds (row.removeFromLeft (44));
    row.removeFromLeft (12);
    mono.setBounds (row.removeFromLeft (44));
    stereo.setBounds (row.removeFromLeft (44));
    tempo.setBounds (row.removeFromRight (TempoBar::widthFor (row.getHeight(), plugin.isApp())));
}

void BottomBar::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, 0, getWidth(), 1);

    // One frame around both shows that they belong together.
    g.setColour (colour::floor);
    g.fillRoundedRectangle (group().toFloat(), 6.0f);
    g.setColour (colour::line);
    g.drawRoundedRectangle (group().toFloat().reduced (0.5f), 6.0f, 1.0f);
    g.drawRoundedRectangle (tuner.getBounds().toFloat().reduced (0.5f), 6.0f, 1.0f);

    g.setColour (colour::dim.withAlpha (0.8f));
    g.setFont (Look::brand (18.0f));
    g.drawText ("barulheira", getLocalBounds(), juce::Justification::centred);
}
}
