#pragma once

#include "Look.h"

namespace barulheira
{
/** A list that asks functions what to do. It never takes the keyboard. */
class Rows final : public juce::ListBox,
                   private juce::ListBoxModel
{
public:
    explicit Rows (const juce::String& title);

    std::function<int()> count;
    std::function<void (juce::Graphics&, int row, juce::Rectangle<int>)> draw;
    std::function<juce::String (int row)> nameOf;
    std::function<void (int row, juce::Point<int>)> onClick;
    std::function<void (int row)> onMenu;                       // a right-click. Without it, that is a click
    std::function<void()> onDoubleClick;

private:
    int getNumRows() override                                                   { return count != nullptr ? count() : 0; }
    juce::String getNameForRow (int row) override                               { return nameOf (row); }
    void paintListBoxItem (int row, juce::Graphics&, int width, int height, bool) override;
    void listBoxItemClicked (int row, const juce::MouseEvent& e) override       { if (onMenu != nullptr && e.mods.isPopupMenu()) onMenu (row); else onClick (row, e.getPosition()); }
    void listBoxItemDoubleClicked (int, const juce::MouseEvent&) override       { if (onDoubleClick != nullptr) onDoubleClick(); }
};
}
