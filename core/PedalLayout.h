#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>
#include <vector>

namespace barulheira
{
/** Everything the shared editor needs to draw one pedal.

    Positions are in unscaled UI pixels. They come from the render script, so the
    controls always line up with the enclosure artwork.
*/
struct PedalLayout
{
    struct Knob
    {
        juce::String parameterID;
        juce::Point<float> centre;
    };

    struct Footswitch
    {
        juce::String parameterID;
        juce::Point<float> centre, led;
        std::function<float()> brightness;  // 0..1, polled by the editor
    };

    struct Toggle
    {
        juce::String parameterID;           // up = on
        juce::Point<float> centre;
    };

    juce::Image enclosure;                  // rendered at twice the UI size
    std::vector<Knob> knobs;
    std::vector<Footswitch> footswitches;
    std::vector<Toggle> toggles {};
};
}
