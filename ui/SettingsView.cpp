#include "SettingsView.h"

namespace barulheira
{
namespace
{
constexpr int tabsHeight = 40, tabWidth = 110, padding = 18;
}

SettingsView::SettingsView (Plugin& p) : midi (p)
{
    setTitle ("Settings");
    audioButton.onClick = [this] { setOpen (true, Tab::audio); };
    midiButton.onClick = [this] { setOpen (true, Tab::midi); };
    close.onClick = [this] { setOpen (false); };

    for (auto* button : std::initializer_list<juce::Button*> { &audioButton, &midiButton, &close })
        addAndMakeVisible (button);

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
    const auto most = getHeight() - 12;
    auto height = juce::jmin (juce::jmax (640, getHeight() - 138), most);

    // As high as the page for the sound card needs, if it tells.
    if (audio != nullptr && audio->getProperties().contains ("height"))
        height = juce::jmin (tabsHeight + 12 + (int) audio->getProperties()["height"] + padding, most);

    panel = getLocalBounds().withSizeKeepingCentre (juce::jlimit (820, 1100, getWidth() * 6 / 10), height).withY (6);
    auto area = panel;
    auto top = area.removeFromTop (tabsHeight).reduced (padding, 0);
    close.setBounds (top.removeFromRight (30).withSizeKeepingCentre (30, 30));

    for (auto* button : { &audioButton, &midiButton })
    {
        if (! button->isVisible())
            continue;

        button->setBounds (top.removeFromLeft (tabWidth).withTrimmedTop (6));
        top.removeFromLeft (4);
    }

    area = area.withTrimmedTop (12).withTrimmedBottom (padding).reduced (padding, 0);
    midi.setBounds (area);
    if (audio != nullptr)
        audio->setBounds (area);
}

void SettingsView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor.withAlpha (0.72f));
    g.setColour (colour::raised);
    g.fillRoundedRectangle (panel.toFloat(), 9.0f);

    // The row of the tabs, darker, so that the one in front belongs to what is below.
    const auto row = panel.withHeight (tabsHeight).toFloat();
    juce::Path shape;
    shape.addRoundedRectangle (row.getX(), row.getY(), row.getWidth(), row.getHeight(), 9.0f, 9.0f, true, true, false, false);
    g.setColour (colour::floor);
    g.fillPath (shape);

    g.setColour (colour::line.brighter (0.15f));
    g.drawRoundedRectangle (panel.toFloat().reduced (0.5f), 9.0f, 1.0f);
}
}
