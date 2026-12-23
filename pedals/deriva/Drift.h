#pragma once

#include "dsp/Netlist.h"

namespace barulheira
{
/** What moves the delay of a Fairfield Shallow Water: a small processor puts out random voltages after random
    times, two slow filters round the steps off, and an oscillator turns the result into a clock.

    The program in the processor is unknown, so the times are ours. The rest follows the drawing.
*/
class Drift
{
public:
    struct Controls { double rate, damp, depth; };      // knobs 0...1

    void prepare (double sampleRate)                    { stepsPerSecond = sampleRate; }

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        const auto slew = 1.0e6 * audioTaper (c.damp), feedback = 220.0e3 + 470.0e3 * slew / (470.0e3 + slew);
        perStep = 1.0 / (longest * std::pow (shortest / longest, c.rate) * stepsPerSecond);
        first = 1.0 - std::exp (-1.0 / ((slew + 3.3e3) * 1.0e-6 * stepsPerSecond));             // SLEW.1, R63, C36
        second = 1.0 - std::exp (-1.0 / (feedback * 100.0e-9 * stepsPerSecond));                // SLEW.2, R39, R40, C38
        gain = feedback / 220.0e3;
        depth = audioTaper (c.depth);
    }

    void reset()
    {
        state = 1;
        wanted = rounded = reference;
        moved = 0.0;
        left = 0.0;
    }

    /** Takes one step and returns the frequency of the clock. */
    double next()
    {
        left -= perStep;
        if (left <= 0.0)
        {
            wanted = 5.0 * random();
            left = 0.25 + 1.5 * random();
        }

        rounded += (wanted - rounded) * first;
        moved = juce::jlimit (-reference, 5.0 - reference, moved + ((reference - rounded) * gain - moved) * second);
        return hertz (resting + depth * (reference + moved - resting));
    }

    /** A CD4046 with 220 pF, 10k and 100k on 5 V. */
    static double hertz (double volts)
    {
        constexpr auto farads = 220.0e-12 + 32.0e-12, slowest = 1.0 / (100.0e3 * farads), range = 1.0 / (10.0e3 * farads);
        return slowest + range * juce::jlimit (0.0, 1.0, (volts - 1.0) / 4.0);
    }

    static constexpr double resting = 5.0 * 1.8 / 5.1;                  // R36, R37: where the clock stays without DEPTH
    static constexpr double longest = 2.0, shortest = 0.03;             // seconds between two steps on average

private:
    /** 0...1, the same row of numbers after every reset. */
    double random()
    {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        return (double) (state >> 11) * 0x1.0p-53;
    }

    static constexpr double reference = 5.0 * 6.8 / 15.9;               // R41, R42

    juce::uint64 state = 1;
    double stepsPerSecond = 192000.0, perStep = 0.0, first = 1.0, second = 1.0, gain = 1.0, depth = 0.0;
    double wanted = reference, rounded = reference, moved = 0.0, left = 0.0;
};
}
