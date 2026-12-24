#include "SectionBar.h"

namespace barulheira
{
SectionBar::SectionBar (bool withStudio)
{
    buttons.push_back (std::make_unique<IconButton> (Icon::pedals, "Pedals", "Pedals"));
    buttons.push_back (std::make_unique<IconButton> (Icon::amps, "Amps", "Amps"));
    buttons.push_back (std::make_unique<IconButton> (Icon::cabs, "Cabinets", "Cabinets"));
    if (withStudio)
        buttons.push_back (std::make_unique<IconButton> (Icon::studio, "Studio", "Studio: record, and play along to a track"));

    for (size_t i = 0; i < buttons.size(); ++i)
    {
        addAndMakeVisible (*buttons[i]);
        buttons[i]->onClick = [this, i] { if (onChange) onChange ((Section) i); };
    }

    setSection (Section::pedals);
}

void SectionBar::setSection (Section section)
{
    for (size_t i = 0; i < buttons.size(); ++i)
        buttons[i]->setToggleState (i == (size_t) section, juce::dontSendNotification);
}

void SectionBar::setRecording (bool recording)
{
    if (hasStudio())
        buttons.back()->setAlert (recording);
}

void SectionBar::resized()
{
    const auto width = 56;
    auto row = getLocalBounds().withSizeKeepingCentre (width * (int) buttons.size(), getHeight() - 6);
    for (auto& button : buttons)
        button->setBounds (row.removeFromLeft (width));
}

void SectionBar::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);
    g.setColour (colour::line);
    g.fillRect (0, getHeight() - 1, getWidth(), 1);
}
}
