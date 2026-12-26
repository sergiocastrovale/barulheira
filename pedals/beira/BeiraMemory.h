#pragma once

#include "dsp/SampleAndHold.h"

#include <vector>

namespace barulheira
{
/** The converters and the memory of a digital delay: 65536 numbers, one for each tick of a clock of about 64 kHz.

    Another delay is another address, so the pitch does not bend. The original jumps there, ours fades within 10 ms.
    The numbers themselves are not rounded: with 13 bits that is noise 85 dB below the loudest signal.
*/
class BeiraMemory
{
public:
    using Pair = dsp::circuit::Pair;

    static constexpr double hertz = 64000.0;            // service manual: KLM-801, TP2
    static constexpr int longest = 1023 * 64;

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

    static constexpr size_t mask = 65535;
    static constexpr double step = 1.0 / 640.0;

    std::vector<Pair> words = std::vector<Pair> (mask + 1, Pair (0.0));
    size_t position = 0;
    int length = 1, before = 1, wanted = 1;
    double fade = 1.0, round = 0.0;                     // round: how much of what is written comes from the memory itself
    bool holding = false;
    dsp::circuit::SampleAndHold clocked;
};
}
