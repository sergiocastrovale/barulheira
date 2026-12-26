#pragma once

#include "Pair.h"

namespace barulheira::dsp::circuit
{
/** Takes samples of a signal at the moments of a clock that is not ours, and holds a value at its output until the next moment.

    For delay chips and converters. They alias, darken and bend the pitch like the real ones while the clock moves.
*/
class SampleAndHold
{
public:
    void reset()
    {
        recent.fill (Pair (0.0));
        held = Pair (0.0);
        phase = 0.0;
    }

    /** Runs for one step of the circuit. ticks: how many samples are taken in that time, usually a fraction.
        exchange: is given each sample, and returns the value to hold from then on. */
    template <typename Exchange>
    forcedinline Pair process (Pair input, double ticks, Exchange&& exchange)
    {
        recent = { recent[1], recent[2], recent[3], input };

        // The average of the output during the step. A sample of it would alias more.
        auto average = Pair (0.0);
        auto now = 0.0;

        for (auto left = ticks; phase + left >= 1.0;)
        {
            const auto until = (1.0 - phase) / ticks;
            average = average + held * Pair (until);
            now += until;
            left -= 1.0 - phase;
            phase = 0.0;
            held = exchange (sampleAt (juce::jmin (1.0, now)));
        }

        phase += ticks * (1.0 - now);
        return average + held * Pair (1.0 - now);
    }

private:
    /** The input, a fraction of a step after the last but one value. */
    Pair sampleAt (double at) const
    {
        const Pair u (at), half (0.5);
        const auto& [a, b, c, d] = recent;
        return b + half * u * (c - a + u * (Pair (2.0) * a - Pair (5.0) * b + Pair (4.0) * c - d + u * (Pair (3.0) * (b - c) + d - a)));
    }

    std::array<Pair, 4> recent { Pair (0.0), Pair (0.0), Pair (0.0), Pair (0.0) };
    Pair held { 0.0 };
    double phase = 0.0;         // of the clock, 0...1
};
}
