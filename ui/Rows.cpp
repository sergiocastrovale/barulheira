#include "Rows.h"

namespace barulheira
{
Rows::Rows (const juce::String& title)
{
    setTitle (title);
    setModel (this);
    setRowHeight (27);
    setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    getVerticalScrollBar().setColour (juce::ScrollBar::thumbColourId, colour::dim.withAlpha (0.6f));
    setWantsKeyboardFocus (false);
    setMouseClickGrabsKeyboardFocus (false);
}

void Rows::paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool)
{
    if (row < getNumRows())
        draw (g, row, { width, height });
}
}
