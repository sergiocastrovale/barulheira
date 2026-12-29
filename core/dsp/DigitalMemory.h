#pragma once

#include "SampleAndHold.h"

#include <vector>

namespace barulheira::dsp::circuit
{
/** The converters and the memory of a digital delay: one number for each tick of its clock.

    Another delay is another address, so the pitch does not bend. The originals jump there, ours fades within 640 ticks.
    The numbers themselves are not rounded.
*/
class DigitalMemory
{
public:
    /** longestDelay: in samples. While it holds, all of them go round. */
    explicit DigitalMemory (int longestDelay)
        : longest (longestDelay), words ((size_t) juce::nextPowerOfTwo (longestDelay + 1), Pair (0.0)), mask (words.size() - 1) {}

    void reset (int samples, bool hold)
    {
        std::fill (words.begin(), words.end(), Pair (0.0));
        clocked.reset();
        length = before = wanted = samples;
        fade = 1.0;
        holding = hold;
        round = hold ? 1.0 : 0.0;
    }

    /** While it holds, the length does not count: all of the memory goes round. */
    void set (int samples, bool hold)
    {
        wanted = juce::jlimit (1, longest, samples);
        holding = hold;
    }

    /** ticks: how many samples are taken during this step of the circuit. */
    forcedinline Pair process (Pair input, double ticks)
    {
        return clocked.process (input, ticks, [this] (Pair sample) { return exchange (sample); });
    }

private:
    Pair exchange (Pair sample)
    {
        // The last sample fades into the oldest one, so that the loop has no seam.
        round = holding ? juce::jmin (1.0, round + step) : juce::jmax (0.0, round - step);
        words[position & mask] = sample * Pair (1.0 - round) + read (longest) * Pair (round);

        const auto next = holding ? longest : wanted;
        if (fade >= 1.0 && next != length)
        {
            before = std::exchange (length, next);
            fade = 0.0;
        }

        auto out = read (length);
        if (fade < 1.0)
        {
            fade = juce::jmin (1.0, fade + step);
            out = out * Pair (fade) + read (before) * Pair (1.0 - fade);
        }

        ++position;
        return out;
    }

    Pair read (int samplesAgo) const                    { return words[(position - (size_t) samplesAgo) & mask]; }

    static constexpr double step = 1.0 / 640.0;

    int longest;
    std::vector<Pair> words;
    size_t mask;
    size_t position = 0;
    int length = 1, before = 1, wanted = 1;
    double fade = 1.0, round = 0.0;                     // round: how much of what is written comes from the memory itself
    bool holding = false;
    SampleAndHold clocked;
};
}
