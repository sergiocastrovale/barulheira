#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

namespace barulheira::dsp
{
/** Moves everything up or down by semitones, chords too, with little enough delay to play through.

    Reads the past faster or slower than it is written. Before the reader gets too far away it jumps to a place where the
    sound looks the same, and blends from one to the other. For one note that place is a period away, for a chord a few of
    them. So the delay is never the same for long: "averageDelay" is what it is on average.

    Zero semitones pass the signal through untouched and without delay.
*/
class Transposer
{
public:
    static constexpr int furthest = 12;                         // semitones, up and down
    static constexpr double averageDelay = 0.012;               // seconds

    void prepare (double newSampleRate, int newChannels, int newSemitones)
    {
        sampleRate = newSampleRate;
        reduction = std::max (1, (int) std::lround (sampleRate / 12000.0));
        coarseRate = sampleRate / reduction;

        history.assign ((size_t) newChannels, {});
        for (auto& ring : history)
            ring.prepare ((int) (sampleRate * 0.080) + taps);

        coarse.prepare ((int) (coarseRate * 0.110));
        scores.assign ((size_t) (coarseRate * longestJump) + 2, 0.0f);
        makeKernels();
        designFilter();
        mixStep = (float) (1.0 / (switchSeconds * sampleRate));
        glide = 1.0 - std::exp (-1.0 / (glideSeconds * sampleRate));
        reset (newSemitones);
    }

    void reset (int newSemitones)
    {
        for (auto& ring : history)
            ring.clear();

        coarse.clear();
        filter = {};
        phase = 0;
        wanted = newSemitones;
        mix = wanted == 0 ? 0.0f : 1.0f;
        start();
    }

    /** Samples, for whoever has to line something up with the result. */
    int getAverageLatency() const       { return (int) std::lround (averageDelay * sampleRate); }

    /** How much of the result is transposed: 0, 1, or in between just after a switch from or to zero semitones. */
    float getMix() const                { return mix; }

    /** All channels jump together, so what is the same on both sides stays the same. */
    void process (float* const* samples, int channels, int count, int newSemitones)
    {
        if (newSemitones != wanted)
        {
            const auto wasSilent = mix <= 0.0f;
            wanted = newSemitones;

            if (wasSilent)
                start();
        }

        for (int i = 0; i < count; ++i)
        {
            for (int ch = 0; ch < channels; ++ch)
                history[(size_t) ch].push (samples[ch][i]);

            // Not the plain sum, in which two opposite sides would vanish.
            listen (channels > 1 ? samples[0][i] + 0.7f * samples[1][i] : samples[0][i]);

            if (wanted == 0 && mix <= 0.0f)
                continue;

            move();
            mix = wanted == 0 ? std::max (0.0f, mix - mixStep) : std::min (1.0f, mix + mixStep);

            for (int ch = 0; ch < channels; ++ch)
            {
                auto& x = samples[ch][i];
                const auto& ring = history[(size_t) ch];
                auto y = gain * read (ring, delay);

                if (blend < 1.0)
                    y += otherGain * read (ring, otherDelay);

                x = mix >= 1.0f ? y : x + mix * (y - x);
            }
        }
    }

private:
    static constexpr int taps = 24, phases = 128;
    static constexpr double switchSeconds = 0.015, glideSeconds = 0.012;
    static constexpr double shortestJump = 0.004, longestJump = 0.034;      // a low B of a bass takes 32 ms
    static constexpr double compared = 0.014, ahead = 0.002, reach = 0.004, checkSeconds = 0.0015;

    /** The last samples, always in one piece. */
    struct Ring
    {
        void prepare (int length)
        {
            size = 1;
            while (size < length)
                size *= 2;
            data.assign ((size_t) (2 * size), 0.0f);
            at = 0;
        }

        void clear()                    { std::fill (data.begin(), data.end(), 0.0f); }

        void push (float x)
        {
            at = (at + 1) & (size - 1);
            data[(size_t) at] = data[(size_t) (at + size)] = x;
        }

        /** The sample that came so long ago. Those before it are in front of it. */
        const float* ago (int samples) const    { return data.data() + at + size - samples; }

        std::vector<float> data;
        int size = 1, at = 0;
    };

    void makeKernels()
    {
        // Going up, what would pass half of the sample rate has to go.
        const auto pi = 3.14159265358979323846;

        for (int up = 0; up <= furthest; ++up)
        {
            const auto cutoff = 0.92 / std::exp2 (up / 12.0);

            for (int p = 0; p <= phases; ++p)
            {
                auto& kernel = kernels[(size_t) up][(size_t) p];
                auto sum = 0.0;

                for (int t = 0; t < taps; ++t)
                {
                    const auto x = t - (taps / 2 - 1) - (double) p / phases, w = x / (taps / 2);
                    const auto sinc = std::abs (x) < 1.0e-9 ? cutoff : std::sin (pi * cutoff * x) / (pi * x);
                    const auto window = std::abs (w) >= 1.0 ? 0.0 : 0.42 + 0.5 * std::cos (pi * w) + 0.08 * std::cos (2.0 * pi * w);
                    kernel[(size_t) t] = (float) (sinc * window);
                    sum += sinc * window;
                }

                for (auto& k : kernel)
                    k = (float) (k / sum);
            }
        }
    }

    float read (const Ring& ring, double samplesAgo) const
    {
        const auto whole = (int) std::ceil (samplesAgo);
        const auto position = (float) (whole - samplesAgo) * phases;
        const auto p = std::min ((int) position, phases - 1);
        const auto between = position - (float) p;
        const auto& set = kernels[(size_t) std::max (0, wanted)];
        const auto &a = set[(size_t) p], &b = set[(size_t) p + 1];
        const auto* x = ring.ago (whole) - (taps / 2 - 1);
        std::array<float, 8> sums {};

        for (size_t t = 0; t < taps; t += 8)
            for (size_t k = 0; k < 8; ++k)
                sums[k] += x[t + k] * (a[t + k] + between * (b[t + k] - a[t + k]));

        auto sum = 0.0f;
        for (const auto s : sums)
            sum += s;
        return sum;
    }

    //==============================================================================
    /** Two second-order low-passes, for the reduced copy in which we look for places to jump to. */
    struct Filter { std::array<double, 2> x1 {}, x2 {}, y1 {}, y2 {}; };

    void designFilter()
    {
        const auto w = std::tan (3.14159265358979323846 * 2500.0 / sampleRate);

        for (size_t i = 0; i < 2; ++i)
        {
            const auto k = i == 0 ? 1.8477590650225735 : 0.7653668647301796, norm = 1.0 / (1.0 + k * w + w * w);
            b0[i] = w * w * norm;
            a1[i] = 2.0 * (w * w - 1.0) * norm;
            a2[i] = (1.0 - k * w + w * w) * norm;
        }
    }

    void listen (float input)
    {
        auto x = (double) input + 1.0e-18;

        for (size_t i = 0; i < 2; ++i)
        {
            const auto y = b0[i] * (x + 2.0 * filter.x1[i] + filter.x2[i]) - a1[i] * filter.y1[i] - a2[i] * filter.y2[i];
            filter.x2[i] = filter.x1[i];
            filter.x1[i] = x;
            filter.y2[i] = filter.y1[i];
            filter.y1[i] = y;
            x = y;
        }

        if (++phase == reduction)
        {
            phase = 0;
            coarse.push ((float) x);
        }
    }

    //==============================================================================
    double samplesOf (double seconds) const     { return seconds * sampleRate; }

    double blendSeconds() const                 { return wanted > 0 ? 0.006 : 0.008; }

    /** Closer than this the reader must not come, or it would need the future. */
    double closest() const
    {
        const auto kernel = taps / 2 + 1.0;
        return kernel + samplesOf (ahead) + (wanted > 0 ? (std::exp2 (wanted / 12.0) - 1.0) * samplesOf (blendSeconds()) : 0.0);
    }

    void start()
    {
        semitones = wanted;
        ratio = std::exp2 (semitones / 12.0);
        delay = closest() + (wanted > 0 ? samplesOf (reach + shortestJump) : 0.0);
        blend = 1.0;
        gain = 1.0f;
        untilCheck = 0;
    }

    /** One sample further. */
    void move()
    {
        if (wanted != 0 && std::abs (wanted - semitones) > 0.0)
        {
            semitones += glide * (wanted - semitones);

            if (std::abs (wanted - semitones) < 1.0e-4)
                semitones = wanted;

            ratio = std::exp2 (semitones / 12.0);
        }

        const auto nearest = taps / 2 + 1.0;
        delay = std::max (nearest, delay + 1.0 - ratio);

        if (blend < 1.0)
        {
            otherDelay = std::max (nearest, otherDelay + 1.0 - ratio);
            blend = std::min (1.0, blend + 1.0 / samplesOf (blendSeconds()));

            // As loud in the middle as at both ends, however alike the two are.
            const auto in = 0.5 - 0.5 * std::cos (3.14159265358979323846 * blend), out = 1.0 - in;
            const auto level = 1.0 / std::sqrt (in * in + out * out + 2.0 * likeness * in * out);
            gain = (float) (in * level);
            otherGain = (float) (out * level);
        }
        else if (--untilCheck <= 0)
        {
            untilCheck = (int) samplesOf (checkSeconds);
            look();
        }
    }

    static float product (const float* a, const float* b, int count)
    {
        std::array<float, 8> sums {};

        for (int i = 0; i + 8 <= count; i += 8)
            for (int k = 0; k < 8; ++k)
                sums[(size_t) k] += a[i + k] * b[i + k];

        auto sum = 0.0f;
        for (const auto s : sums)
            sum += s;
        return sum;
    }

    /** Jumps if it is time to and there is a good place, or if there is no time left. */
    void look()
    {
        const auto up = ratio > 1.0;
        const auto spare = delay - closest();                               // samples until it is too close
        const auto here = (int) ((delay - phase) / reduction - ahead * coarseRate);
        // Going up, the reader comes closer while it blends, and must not have to jump again before that is done.
        const auto shortest = (int) (std::max (shortestJump, (ratio - 1.0) * (blendSeconds() + 2.0 * checkSeconds)) * coarseRate);
        auto longest = (int) (longestJump * coarseRate);

        if (up ? spare > samplesOf (reach) : spare < samplesOf (shortestJump))
            return;

        if (! up)
            longest = std::min ({ longest, here, (int) (spare / reduction) });

        if (longest < shortest + 2)
            return;

        // How alike the sound is there: 1 is the same.
        const auto length = (int) (compared * coarseRate) / 8 * 8;
        const auto* mine = coarse.ago (std::max (0, here) + length - 1);
        const auto power = product (mine, mine, length);
        const auto quiet = 1.0e-9f * (float) length;                        // -90 dB
        auto best = shortest;

        for (int jump = shortest; jump <= longest; ++jump)
        {
            const auto* there = up ? mine - jump : mine + jump;
            const auto both = power + product (there, there, length);
            scores[(size_t) jump] = both < quiet ? 1.0f : 2.0f * product (mine, there, length) / both;

            if (scores[(size_t) jump] > scores[(size_t) best])
                best = jump;
        }

        // Of places that are nearly as good, take the one that leaves the least delay: up the first, down the last.
        const auto enough = scores[(size_t) best] - 0.01f;

        for (int i = shortest + 1; i < longest; ++i)
        {
            const auto jump = up ? i : longest + shortest - i;

            if (const auto s = scores[(size_t) jump]; s > enough && s >= scores[(size_t) jump - 1] && s >= scores[(size_t) jump + 1])
            {
                best = jump;
                break;
            }
        }

        // The longer it takes the less it asks for.
        const auto urgency = up ? 1.0 - spare / samplesOf (reach) : (spare / sampleRate - shortestJump) / (longestJump - shortestJump);
        const auto isPeak = best > shortest && best < longest;
        const auto score = scores[(size_t) best];

        if (urgency < 1.0 && score < 1.0f && ! (isPeak && score > strictest - (strictest - laxest) * urgency * urgency))
            return;

        auto exact = (double) best;

        if (isPeak)
        {
            const double a = scores[(size_t) best - 1], c = scores[(size_t) best + 1], bend = a - 2.0 * score + c;
            if (bend < -1.0e-9)
                exact += std::clamp (0.5 * (a - c) / bend, -0.5, 0.5);
        }

        otherDelay = delay;
        delay += (up ? 1.0 : -1.0) * exact * reduction;
        likeness = std::clamp ((double) score, 0.0, 1.0);
        blend = 0.0;
        gain = 0.0f;
        otherGain = 1.0f;
    }

    static constexpr double strictest = 0.985, laxest = 0.85;

    std::vector<Ring> history;
    Ring coarse;                                                // about 12 kHz, one channel
    std::vector<float> scores;
    using KernelSet = std::array<std::array<float, taps>, phases + 1>;
    std::vector<KernelSet> kernels = std::vector<KernelSet> (furthest + 1);     // for 0, 1, 2... semitones up
    std::array<double, 2> b0 {}, a1 {}, a2 {};
    Filter filter;

    double sampleRate = 48000.0, coarseRate = 12000.0;
    int reduction = 4, phase = 0;

    int wanted = 0;
    double semitones = 0.0, ratio = 1.0, glide = 1.0;
    float mix = 0.0f, mixStep = 1.0f;

    double delay = 0.0, otherDelay = 0.0;                       // samples, of the reader and of the one it left
    double blend = 1.0, likeness = 1.0;                         // 1: arrived
    float gain = 1.0f, otherGain = 0.0f;
    int untilCheck = 0;
};
}
