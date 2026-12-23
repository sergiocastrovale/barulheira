#pragma once

#include "Pair.h"

#include <vector>

namespace barulheira::dsp::circuit
{
/** Bends towards the limit without a corner: a clean middle, 1 % distortion at two thirds of the limit. */
inline Pair saturate (Pair x, double limit)
{
    const auto r = x * Pair (1.0 / limit), r2 = r * r;
    return x / sqrt (sqrt (Pair (1.0) + r2 * r2));
}

/** A bucket brigade delay chip, or several in a row on the same clock.

    The chip samples its input at the moments of its clock, not at ours, and holds every value at its
    output until the next one. So it aliases, darkens and bends the pitch like the real one does while
    the clock moves. Compare Holters and Parker, "A Combined Model for a Bucket Brigade Device and
    its Input and Output Filters", DAFx 2018. The filters stay separate here.
*/
class BucketBrigade
{
public:
    /** samples: half the number of stages, because two stages hold one sample.
        lostCharge: what stays behind on the way through all stages and arrives with the next samples. */
    BucketBrigade (int samples, double lostCharge)
        : buckets ((size_t) juce::nextPowerOfTwo (samples + 3), Pair (0.0)), mask (buckets.size() - 1), length ((size_t) samples),
          arriving { Pair (std::exp (-lostCharge)), Pair (std::exp (-lostCharge) * lostCharge), Pair (1.0 - std::exp (-lostCharge) * (1.0 + lostCharge)) } {}

    void reset()
    {
        std::fill (buckets.begin(), buckets.end(), Pair (0.0));
        recent.fill (Pair (0.0));
        held = Pair (0.0);
        phase = 0.0;
    }

    /** Runs for one step of the circuit. ticks: how many samples the chip takes in that time, usually a fraction. */
    forcedinline Pair process (Pair input, double ticks)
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
            tick (juce::jmin (1.0, now));
        }

        phase += ticks * (1.0 - now);
        return average + held * Pair (1.0 - now);
    }

private:
    /** Takes a sample of the input, a fraction of a step after the last but one value. */
    void tick (double at)
    {
        const Pair u (at), half (0.5);
        const auto& [a, b, c, d] = recent;
        const auto sample = b + half * u * (c - a + u * (Pair (2.0) * a - Pair (5.0) * b + Pair (4.0) * c - d + u * (Pair (3.0) * (b - c) + d - a)));

        buckets[position & mask] = sample;
        const auto oldest = position + buckets.size() - length;
        held = buckets[oldest & mask] * arriving[0] + buckets[(oldest - 1) & mask] * arriving[1] + buckets[(oldest - 2) & mask] * arriving[2];
        ++position;
    }

    std::vector<Pair> buckets;
    size_t mask, length, position = 0;
    std::array<Pair, 3> arriving;
    std::array<Pair, 4> recent { Pair (0.0), Pair (0.0), Pair (0.0), Pair (0.0) };
    Pair held { 0.0 };
    double phase = 0.0;         // of the clock, 0...1
};
}
