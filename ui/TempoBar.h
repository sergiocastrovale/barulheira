#pragma once

#include "Icons.h"
#include "Plugin.h"

namespace barulheira
{
/** The tempo, with a dot that blinks on each beat. The app also has a button to tap it, and a metronome.
    In a DAW the tempo is that of the song and cannot be changed here. */
class TempoBar final : public juce::Component
{
public:
    explicit TempoBar (Plugin&);

    /** Of this height. */
    static int widthFor (int height, bool inApp);

    void refresh();
    void paint (juce::Graphics&) override;
    void resized() override;

    /** Beats in a bar and level of the click. */
    juce::PopupMenu createMenu();

    /** A click opens it for typing, dragging up and down or the mouse wheel change it. */
    class Number final : public juce::Label
    {
    public:
        explicit Number (Tempo&);
        void refresh();
        void mouseDown (const juce::MouseEvent&) override;
        void mouseDrag (const juce::MouseEvent&) override;
        void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    private:
        Tempo& tempo;
        double atMouseDown = 0.0;
        juce::uint32 lastWheel = 0;
    };

    Number number;
    juce::TextButton tap { "TAP" };
    IconButton metronome { Icon::metronome, "Metronome", "Switches the metronome. Right-click for beats and level" };

private:
    juce::Rectangle<float> dotBounds() const;

    Plugin& plugin;
    int beats = 0;
    juce::uint32 litUntil = 0;
    bool lit = false;
};
}
