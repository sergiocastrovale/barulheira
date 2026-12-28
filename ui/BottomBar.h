#pragma once

#include "Icons.h"
#include "Plugin.h"
#include "TempoBar.h"

namespace barulheira
{
/** Below the row of gear: tuner, mono/stereo, the two sounds to compare, undo/redo and the tempo. The size of the window, and in the app
    also the settings. */
class BottomBar final : public juce::Component
{
public:
    explicit BottomBar (Plugin&);

    std::function<void()> onTuner, onSize, onSettings;

    /** What keeps the sound card from working, or nothing. The cog is red then. */
    void setProblem (const juce::String&);

    void refresh (bool tunerIsOpen);
    void paint (juce::Graphics&) override;
    void resized() override;

    IconButton tuner  { Icon::tuner,  "Tuner",  "Open the tuner. The output is silent while it is open." };
    IconButton mono   { Icon::mono,   "Mono",   {} };
    IconButton stereo { Icon::stereo, "Stereo", {} };
    IconButton sideA  { Icon::letterA, "A", {} };
    IconButton sideB  { Icon::letterB, "B", {} };
    IconButton undo   { Icon::undo,   "Undo", {} };
    IconButton redo   { Icon::redo,   "Redo", {} };
    TempoBar tempo;
    IconButton size { Icon::resize, "Window size", "Size of the window" };
    IconButton settings { Icon::cog, "Settings", {} };

private:
    void refreshHistory();

    Plugin& plugin;
    juce::ParameterAttachment attachment;                       // of the parameter "mono"
};
}
