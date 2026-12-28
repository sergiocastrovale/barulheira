#include "SettingsView.h"

namespace barulheira
{
SettingsView::SettingsView (Plugin& p) : midi (p)
{
    setTitle ("Settings");
    audioButton.onClick = [this] { setOpen (true, Tab::audio); };
    midiButton.onClick = [this] { setOpen (true, Tab::midi); };
    close.onClick = [this] { setOpen (false); };

    for (auto* button : { &audioButton, &midiButton, &close })
    {
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        addAndMakeVisible (button);
    }

    addChildComponent (midi);
}

void SettingsView::setOpen (bool open, Tab wanted)
{
    tab = createAudioPage != nullptr ? wanted : Tab::midi;
    const auto showsAudio = open && tab == Tab::audio;

    // Only there while somebody looks at it, because it asks the sound card all the time.
    if (! showsAudio)
    {
        audio.reset();
    }
    else if (audio == nullptr)
    {
        audio = createAudioPage();
        addAndMakeVisible (*audio);
    }

    audioButton.setVisible (createAudioPage != nullptr);
    audioButton.setToggleState (tab == Tab::audio, juce::dontSendNotification);
    midiButton.setToggleState (tab == Tab::midi, juce::dontSendNotification);
    midi.setOpen (open && tab == Tab::midi);
    setVisible (open);
    resized();
    repaint();
}

void SettingsView::refresh()                                    { midi.refresh(); }

void SettingsView::mouseDown (const juce::MouseEvent& e)
{
    if (! panel.contains (e.getPosition()))
        setOpen (false);
}

void SettingsView::resized()
{
    panel = getLocalBounds().withTrimmedTop (6).withSizeKeepingCentre (juce::jlimit (820, 1100, getWidth() * 6 / 10), juce::jmin (juce::jmax (640, getHeight() - 138), getHeight() - 12)).withY (6);
    auto area = panel.reduced (18);
    auto top = area.removeFromTop (30);
    close.setBounds (top.removeFromRight (Look::widthFor (close.getButtonText(), top.getHeight())));

    for (auto* button : { &audioButton, &midiButton })
    {
        if (! button->isVisible())
            continue;

        button->setBounds (top.removeFromLeft (Look::widthFor (button->getButtonText(), top.getHeight())));
        top.removeFromLeft (6);
    }

    area.removeFromTop (12);
    midi.setBounds (area);
    if (audio != nullptr)
        audio->setBounds (area);
}

void SettingsView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor.withAlpha (0.72f));
    g.setColour (colour::raised);
    g.fillRoundedRectangle (panel.toFloat(), 9.0f);
    g.setColour (colour::line.brighter (0.15f));
    g.drawRoundedRectangle (panel.toFloat().reduced (0.5f), 9.0f, 1.0f);
}
}
