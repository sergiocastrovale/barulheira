#pragma once

#include "Artwork.h"

#include <functional>
#include <optional>
#include <utility>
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

    /** The knobs of the pedals, or those of a certain make of amp or pedal. */
    enum class KnobStyle { pedal, gold, silver, skirt, dial, pointer, chicken, cream, round, metal, midget, knurled, grip, flange, ribbed, peg, hat, beak, tyre, fluted, turned, selector, rimmed,
                           magenta, teal, pearl, smallMagenta, smallTeal, smallPearl, saucer, stud, fin, ridge,
                           brassFlange, brassRibbed, frost, domed, machined, gilded, lobed, oxblood, lilac, snow, smooth, drum, bar, trimmer, lemon, chalk, cherry, pebble, lagoon, canary, azure, scarlet, amber, pewter, onyx,
                           ivory, wheel, ferrule, hoop, crown, collar, pin, nib, notched, engraved, ember, barrel, ruby, jet };

    struct Knob
    {
        juce::String control;
        juce::Point<float> centre;
        std::optional<KnobStyle> style {};  // where one looks different from the others

        /** For a knob that has several jobs, one after the other at the same place: it has this one while that control has this value. */
        juce::String selector {};
        int job = 0;

        float size = 1.0f;                  // of this one, compared to its picture
        /** Where it is at its lowest and at its highest value, for one that does not turn all the way: 0 at the left stop, 1 at the
            right one. It may go backwards. */
        std::pair<float, float> turn { 0.0f, 1.0f };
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

    /** A slider that goes up and down, like in a graphic equalizer, or from left to right. */
    struct Fader
    {
        juce::String control;
        juce::Point<float> centre;
        float travel;                       // of the cap, from the lowest value to the highest
        bool sideways = false;
    };

    /** A switch or a light that looks like the one on a real pedal or amp. The enclosure shows it switched off, and a picture of the same
        place shows it switched on. */
    struct Painted
    {
        /** A button whose parameter has three choices is a lever with three positions, and the enclosure shows it at the first.
            Its other two pictures are beside each other. A rotary is the same, but it turns from left to right.
            jacks: two, one above the other. The cable is in the upper one when off, and in the lower one when on.
            A light shows whether its control is on, and is dark while the pedal or amp is off.
            foot: comes back up by itself, so its picture only shows while it is held down.
            next: the same, and each push goes on to the next of several choices. With values: the first push sets those, and only
            the pushes after it go on. */
        enum class Kind { button, rotary, jacks, light, foot, next };

        struct Value
        {
            juce::String control;
            int value;
        };

        juce::String control;
        juce::Rectangle<float> area;
        int picture;                        // where it starts in the row of pictures, in rendered pixels
        Kind kind = Kind::button;

        /** For a switch or a light that stands for one of several choices, like one of four jacks. It is on while all these
            controls have these values, and a click sets them. */
        std::vector<Value> values {};
        /** What can be clicked, for example a part of the area, or more than a plug beside the box. Empty: all of the area. */
        juce::Rectangle<float> reach {};
        /** 0...1, polled by the editor. For a light that shows something else than its control. */
        std::function<float()> brightness {};
    };

    /** The needle of a meter. The enclosure shows the meter without it, and as if it lay flat. */
    struct Needle
    {
        juce::Point<float> axis;            // may lie below the window
        float length, swing;                // swing: radians to either side of the top
        juce::Rectangle<float> window;      // through which one sees it
        std::function<float()> position;    // 0 at the left, 1 at the right, polled by the editor
    };

    /** A window with a number of glowing segments. The enclosure shows it dark. */
    struct Readout
    {
        juce::Rectangle<float> window;
        int digits;
        juce::Colour colour;
        std::function<int()> number;        // polled by the editor. Shown with zeros in front
        int decimals = 0;                   // so many of the digits stand behind a point
    };

    /** A choice that the real unit does not have on its front, like between two versions of it. It is in the menu of the pedal. */
    struct Choice
    {
        juce::String control, title;
    };

    /** What a foot rocks, like on a wah. Its control is 0 with the heel down and 100 % with the toe down. */
    struct Treadle
    {
        juce::String control, button;           // the switch under the toe, if there is one
        juce::Rectangle<float> area, toe;       // what changes in the picture when it moves, and where to click for the switch
        Artwork colours, opacity;               // every position of the area beside each other, on black, from heel to toe
        std::vector<std::pair<juce::String, juce::Rectangle<float>>> buttons {};        // more switches that stand on it
    };

    /** A light that no switch belongs to, like a meter. */
    struct Light
    {
        juce::Point<float> centre;
        std::function<float()> brightness;  // as for a footswitch
    };

    Artwork enclosure;                      // rendered at twice this size. Its width depends on the size of the pedal
    std::vector<Knob> knobs {};
    std::vector<Footswitch> footswitches {};
    std::vector<Toggle> toggles {};
    std::vector<Light> lights {};

    /** Where the box is within the artwork. The rest is shadow. Empty for a pedal, which always has it in the same place. */
    juce::Rectangle<float> box {};
    std::vector<Fader> faders {};
    KnobStyle knobStyle = KnobStyle::pedal;
    Artwork pictures {};                    // of everything below, switched on, in a row
    std::vector<Painted> painted {};
    float knobSize = 1.0f;                  // of the knobs, compared to their pictures
    std::vector<Choice> choices {};
    std::optional<Treadle> treadle {};
    std::vector<Needle> needles {};
    std::vector<Readout> readouts {};

    /** Black, oval and ivory, or a black block. */
    enum class FaderStyle { plain, ivory, block } faderStyle = FaderStyle::plain;

    juce::Rectangle<float> body() const
    {
        return box.isEmpty() ? juce::Rectangle<float> (104.0f, 105.0f, 0.5f * (float) enclosure.getWidth() - 208.0f, 534.0f) : box;
    }
};
}
