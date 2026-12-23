#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>
#include <vector>

namespace barulheira
{
/** Everything needed to draw one pedal, or the front of an amp.

    Positions are in unscaled artwork pixels. They come from the render script, so the
    controls always line up with the enclosure. Controls go by their ID within the pedal or amp.
*/
struct PedalLayout
{
    /** The power switch of an amp belongs to its slot, not to the amp. */
    static constexpr auto powerControl = "power";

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

    /** A slider that goes up and down, like in a graphic equalizer. */
    struct Fader
    {
        juce::String control;
        juce::Point<float> centre;
        float travel;                       // of the cap, from the bottom to the top
    };

    /** A light that no switch belongs to, like a meter. */
    struct Light
    {
        juce::Point<float> centre;
        std::function<float()> brightness;  // as for a footswitch
    };

    juce::Image enclosure;                  // rendered at twice this size. Its width depends on the size of the pedal
    std::vector<Knob> knobs;
    std::vector<Footswitch> footswitches;
    std::vector<Toggle> toggles {};
    std::vector<Light> lights {};

    /** Where the box is within the artwork. The rest is shadow. Empty for a pedal, which always has it in the same place. */
    juce::Rectangle<float> box {};
    std::vector<Fader> faders {};

    juce::Rectangle<float> body() const
    {
        return box.isEmpty() ? juce::Rectangle<float> (104.0f, 105.0f, 0.5f * (float) enclosure.getWidth() - 208.0f, 534.0f) : box;
    }
};
}
