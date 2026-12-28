#include "NameBar.h"

namespace barulheira
{
NameBar::NameBar()
{
    github.setBare (true);
    github.onClick = [] { juce::URL (address).launchInDefaultBrowser(); };
    addAndMakeVisible (github);
}

void NameBar::resized()
{
    // The corner that changes the size of the window is at the right of it.
    github.setBounds (getLocalBounds().withTrimmedRight (20).removeFromRight (getHeight()));
}

void NameBar::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, 0, getWidth(), 1);
    g.setColour (colour::dim.withAlpha (0.8f));
    g.setFont (Look::brand (15.0f));
    g.drawText ("barulheira", getLocalBounds().withTrimmedLeft (20), juce::Justification::centredLeft);
}
}
