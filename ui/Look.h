#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace barulheira
{
namespace colour
{
const juce::Colour floor  { 0xff1a1b1e }, strip { 0xff202125 }, raised { 0xff2b2d32 }, line { 0xff34363c },
                   text   { 0xffe9e8e4 }, dim   { 0xff94979e }, accent { 0xffff8a3c }, good { 0xff74d190 }, bad { 0xffff5a4a };
}

/** What pedals and amps stand on: a pool of light in the middle of the dark. */
juce::Image makeBackdrop (int width, int height);
/** Fills an area with it. Makes a new one only if the size has changed. */
void drawBackdrop (juce::Graphics&, juce::Image& backdrop, juce::Rectangle<int> area);

/** Fonts and flat controls. Everything photographic is in Controls.h. */
class Look : public juce::LookAndFeel_V4
{
public:
    Look();

    static juce::Font label (float height);     // Barlow Condensed
    static juce::Font brand (float height);     // Righteous
    static juce::Font buttonFont (int height)   { return label (height > 50 ? 30.0f : height > 34 ? 21.0f : height > 26 ? 15.0f : 13.5f); }

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height, float position, float startAngle, float endAngle, juce::Slider&) override;
    juce::Label* createSliderTextBox (juce::Slider&) override;
    juce::Font getSliderPopupFont (juce::Slider&) override      { return label (17.0f); }
    juce::Font getPopupMenuFont() override                      { return label (17.0f); }
    juce::Font getTextButtonFont (juce::TextButton&, int height) override { return buttonFont (height); }
    /** How wide a button with this text is. All of them are, unless they share a row. */
    static int widthFor (const juce::String& text, int height);
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool highlighted, bool down) override;
    /** For a text field that looks like the buttons beside it: round corners, and grey instead of orange while typing. */
    static void makeRound (juce::TextEditor&);
    void fillTextEditorBackground (juce::Graphics&, int width, int height, juce::TextEditor&) override;
    void drawTextEditorOutline (juce::Graphics&, int width, int height, juce::TextEditor&) override;
    void drawPopupMenuSectionHeader (juce::Graphics&, const juce::Rectangle<int>&, const juce::String&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool highlighted, bool down) override;
    juce::Rectangle<int> getTooltipBounds (const juce::String&, juce::Point<int> position, juce::Rectangle<int> parentArea) override;
    void drawTooltip (juce::Graphics&, const juce::String&, int width, int height) override;
};

/** For a menu of which one row is the chosen one: it is light grey with dark text, and has no tick. */
class ChosenRowLook final : public Look
{
public:
    void drawPopupMenuItem (juce::Graphics&, const juce::Rectangle<int>&, bool isSeparator, bool isActive, bool isHighlighted, bool isTicked,
                            bool hasSubMenu, const juce::String& text, const juce::String& shortcut, const juce::Drawable* icon, const juce::Colour* textColour) override;
};
}
