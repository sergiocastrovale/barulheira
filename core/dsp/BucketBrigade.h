#pragma once

#include "SampleAndHold.h"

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
        clocked.reset();
    }

    /** Runs for one step of the circuit. ticks: how many samples the chip takes in that time, usually a fraction. */
    forcedinline Pair process (Pair input, double ticks)
    {
        return clocked.process (input, ticks, [this] (Pair sample)
        {
            buckets[position & mask] = sample;
            const auto oldest = position + buckets.size() - length;
            ++position;
            return buckets[oldest & mask] * arriving[0] + buckets[(oldest - 1) & mask] * arriving[1] + buckets[(oldest - 2) & mask] * arriving[2];
        });
    }

private:
    std::vector<Pair> buckets;
    size_t mask, length, position = 0;
    std::array<Pair, 3> arriving;
    SampleAndHold clocked;
};
}
