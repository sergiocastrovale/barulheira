#pragma once

#include "Icons.h"
#include "Plugin.h"

namespace barulheira
{
/** The tempo. In the app it shares a frame with the button of the metronome, and there is one to tap it.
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
    WithMenu<juce::TextButton> tap { "TAP" };
    IconButton metronome { Icon::metronome, "Metronome", "Switches the metronome. Right-click for beats and level" };

private:
    Plugin& plugin;
};
}
