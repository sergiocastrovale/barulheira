#pragma once

#include "dsp/Ring.h"

#include <juce_dsp/juce_dsp.h>

namespace barulheira
{
/** One moment of stereo sound that goes on for ever.

    Nothing is looped. The last 170 ms are split into their overtones, and each of them goes on with the pitch and
    the level that it had. So there is no seam, and a chord keeps its tuning.

    How: two windows, a quarter of a window apart, tell how far each overtone turns in that time. Every further
    window turns them by the same angle once more, and the windows are overlapped. Bins between two peaks turn with
    the nearer peak, which keeps overtones pure.

    A transform takes long compared to a small audio block. They are spread out, so the sound starts 13 ms late.
*/
class HeldSound
{
public:
    using Complex = juce::dsp::Complex<float>;

    /** What all held sounds of a pedal share. */
    struct Tools
    {
        explicit Tools (double sampleRate)
            : fft (13 + juce::jmax (0, juce::roundToInt (std::log2 (sampleRate / 48000.0)))), size (fft.getSize()), window ((size_t) size), before ((size_t) size), after ((size_t) size)
        {
            for (int i = 0; i < size; ++i)
                window[(size_t) i] = (float) (0.5 - 0.5 * std::cos (juce::MathConstants<double>::twoPi * i / size));
        }

        /** Samples that a HeldSound looks back. */
        int memory() const                      { return size + size / hops; }

        juce::dsp::FFT fft;
        const int size;
        std::vector<float> window;
        std::vector<Complex> before, after;     // of the transform
    };

    void prepare (Tools& t)
    {
        tools = &t;
        const auto size = (size_t) t.size;
        history.assign ((size_t) t.memory(), {});
        overlap.assign (size, {});
        for (auto& side : sides)
        {
            side.bins.assign (size / 2, {});
            side.turns.assign (size / 2, {});
        }
        stop();
    }

    void stop()                                 { busy = false; gain = step = 0.0f; }
    bool isBusy() const                         { return busy; }
    bool isLeaving() const                      { return step < 0.0f; }
    float getGain() const                       { return gain; }

    /** Holds what was heard last, and fades it in. Only while not busy. */
    void hold (const std::array<dsp::Ring, 2>& past, float fadeSamples)
    {
        const auto last = tools->memory() - 1;
        for (int i = 0; i <= last; ++i)
            history[(size_t) i] = { past[0].read (last - i), past[1].read (last - i) };

        std::fill (overlap.begin(), overlap.end(), Complex {});
        busy = true;
        clock = 0;
        gain = 0.0f;
        step = 1.0f / fadeSamples;
    }

    /** Fades out. A second call can only make it faster. */
    void leave (float fadeSamples)              { step = isLeaving() ? juce::jmin (step, -1.0f / fadeSamples) : -1.0f / fadeSamples; }

    /** The next sample, left and right. Only while busy. */
    std::array<float, 2> next()
    {
        const auto size = tools->size, hop = size / hops, pause = size / 64;

        // First both windows, then the four that overlap the present, then one for every quarter.
        if (clock < 6 * pause)
        {
            if (clock % pause == 0)
            {
                if (const auto job = (int) (clock / pause); job < 2)
                    analyse (job);
                else
                    synthesise ((job - 5) * hop);
            }
        }
        else if (clock % hop == 0)
            synthesise ((int) (clock % size));

        auto& slot = overlap[(size_t) (clock % size)];
        const auto out = std::exchange (slot, {});

        if (++clock > 5 * pause)
            gain = juce::jlimit (0.0f, 1.0f, gain + step);
        if (isLeaving() && gain <= 0.0f)
            stop();

        return { gain * out.real(), gain * out.imag() };
    }

private:
    static constexpr int hops = 4;              // windows that overlap

    struct Side { std::vector<Complex> bins, turns; };

    /** Left and right share a transform, as real and imaginary part. */
    void analyse (int which)
    {
        const auto size = tools->size;
        for (int i = 0; i < size; ++i)
            tools->before[(size_t) i] = tools->window[(size_t) i] * history[(size_t) (i + which * size / hops)];
        tools->fft.perform (tools->before.data(), tools->after.data(), false);

        for (int k = 1; k < size / 2; ++k)
        {
            const auto here = tools->after[(size_t) k], mirrored = std::conj (tools->after[(size_t) (size - k)]), difference = here - mirrored;
            const std::array<Complex, 2> now { 0.5f * (here + mirrored), 0.5f * Complex (difference.imag(), -difference.real()) };

            for (size_t s = 0; s < 2; ++s)
            {
                auto& [bins, turns] = sides[s];
                if (which == 1)
                    turns[(size_t) k] = now[s] * std::conj (bins[(size_t) k]);
                bins[(size_t) k] = now[s];
            }
        }

        if (which == 1)
            for (auto& side : sides)
                follow (side);
    }

    /** Lets every bin turn with the nearest peak. */
    static void follow (Side& side)
    {
        auto& [bins, turns] = side;
        const auto last = bins.size() - 1;
        const auto level = [&bins] (size_t k) { return std::norm (bins[k]); };

        // Nobody hears what is below 15 Hz, and an offset must not be held.
        for (size_t k = 0; k < 3; ++k)
            bins[k] = {};

        size_t from = 0, peak = 0;
        const auto finish = [&] (size_t to)
        {
            const auto length = std::abs (turns[peak]);
            const auto turn = length > 1.0e-30f ? turns[peak] / length : Complex (1.0f);
            std::fill (turns.begin() + (std::ptrdiff_t) from, turns.begin() + (std::ptrdiff_t) to, turn);
            from = to;
        };

        for (size_t k = 2; k + 2 <= last; ++k)
        {
            if (level (k) <= level (k - 1) || level (k) < level (k + 1) || level (k) <= level (k - 2) || level (k) < level (k + 2))
                continue;

            if (peak != 0)
            {
                auto valley = peak;
                for (auto i = peak; i <= k; ++i)
                    if (level (i) < level (valley))
                        valley = i;
                finish (valley);
            }
            peak = k;
        }

        finish (last + 1);
    }

    /** Turns all bins once more and adds the window that starts at this time. What is in the past is left out. */
    void synthesise (int start)
    {
        const auto size = tools->size;
        auto& spectrum = tools->before;
        spectrum[0] = spectrum[(size_t) size / 2] = {};

        for (size_t k = 1; k < (size_t) size / 2; ++k)
        {
            const auto left = sides[0].bins[k] = sides[0].bins[k] * sides[0].turns[k];
            const auto right = sides[1].bins[k] = sides[1].bins[k] * sides[1].turns[k];
            spectrum[k] = { left.real() - right.imag(), left.imag() + right.real() };
            spectrum[(size_t) size - k] = { left.real() + right.imag(), right.real() - left.imag() };
        }

        tools->fft.perform (spectrum.data(), tools->after.data(), true);

        const auto now = clock < size ? (int) clock : start;
        for (int i = juce::jmax (0, now - start); i < size; ++i)
            overlap[(size_t) ((start + i) % size)] += (tools->window[(size_t) i] / 1.5f) * tools->after[(size_t) i];
    }

    Tools* tools = nullptr;
    std::vector<Complex> history, overlap;      // left and right
    std::array<Side, 2> sides;
    juce::int64 clock = 0;
    bool busy = false;
    float gain = 0.0f, step = 0.0f;
};
}
