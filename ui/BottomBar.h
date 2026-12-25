#pragma once

#include "Icons.h"
#include "Plugin.h"
#include "TempoBar.h"

namespace barulheira
{
/** The last row of the window: tuner, mono/stereo, the two sounds to compare, the name, undo/redo and the tempo. */
class BottomBar final : public juce::Component
{
public:
    explicit BottomBar (Plugin&);

    std::function<void()> onTuner;

    void refresh (bool tunerIsOpen);
    void paint (juce::Graphics&) override;
    void resized() override;

    IconButton tuner  { Icon::tuner,  "Tuner",  "Open the tuner. The output is silent while it is open." };
    IconButton mono   { Icon::mono,   "Mono",   "Mono: listens to the left input only, for a guitar in input 1. Two amps play one after the other" };
    IconButton stereo { Icon::stereo, "Stereo", "Stereo: keeps left and right apart. Of two amps, the first plays left and the second right" };
    IconButton sideA  { Icon::letterA, "A", {} };
    IconButton sideB  { Icon::letterB, "B", {} };
    IconButton undo   { Icon::undo,   "Undo", {} };
    IconButton redo   { Icon::redo,   "Redo", {} };
    TempoBar tempo;

private:
    void refreshHistory();

    Plugin& plugin;
    juce::ParameterAttachment attachment;                       // of the parameter "mono"
};
}
