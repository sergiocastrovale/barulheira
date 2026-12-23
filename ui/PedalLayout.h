#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>
#include <vector>

namespace barulheira
{
/** Everything needed to draw one pedal.

    Positions are in unscaled artwork pixels. They come from the render script, so the
    controls always line up with the enclosure. Controls go by their ID within the pedal.
*/
struct PedalLayout
{
    struct Knob
    {
        juce::String control;
        juce::Point<float> centre;
    };

    struct Footswitch
    {
        juce::String control;
        juce::Point<float> centre, led;
        std::function<float()> brightness;  // 0..1, polled by the editor. The light is always dark while the pedal is off
    };

    struct Toggle
    {
        juce::String control;               // up = on. A parameter with three choices gets a lever with three positions
        juce::Point<float> centre;
    };

    /** Where the box is within the artwork. The rest is shadow. */
    static juce::Rectangle<float> body()    { return { 104.0f, 105.0f, 432.0f, 534.0f }; }

    juce::Image enclosure;                  // rendered at twice this size
    std::vector<Knob> knobs;
    std::vector<Footswitch> footswitches;
    std::vector<Toggle> toggles {};
};
}
