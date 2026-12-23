#pragma once

#include <juce_dsp/juce_dsp.h>

#include <array>
#include <cmath>
#include <optional>
#include <vector>

namespace barulheira::dsp
{
/** Finds the pitch of a single string, from below a low B on a bass to high up the guitar neck.

    Compares the signal with delayed copies of itself (McLeod's method). The first good match gives
    the period, and matches many periods later make it precise. Not for the audio thread.
*/
class PitchDetector
{
public:
    static constexpr double lowestHz = 26.0, highestHz = 1500.0;
    static constexpr float quietestDb = -72.0f;

    struct Pitch { double hz, clarity; };       // clarity: 1 is a perfectly periodic sound

    void prepare (double sampleRate)
    {
        // Work at about 12 kHz. Everything a tuner needs lies far below that.
        reduction = juce::jmax (1, juce::roundToInt (sampleRate / 12000.0));
        rate = sampleRate / reduction;

        const auto design = [&] (double q) { return juce::dsp::IIR::Coefficients<double>::makeLowPass (sampleRate, 2200.0, q); };
        for (size_t i = 0; i < filters.size(); ++i)
        {
            filters[i].coefficients = design (std::array { 0.5177, 0.7071, 1.9319 }[i]);     // Butterworth, 6th order
            filters[i].reset();
        }

        window.assign ((size_t) (0.18 * rate), 0.0);
        filled = 0;
        phase = 0;
    }

    void push (const float* samples, int count)
    {
        for (int i = 0; i < count; ++i)
        {
            auto x = (double) samples[i];

            for (auto& filter : filters)
                x = filter.processSample (x);

            if (++phase < reduction)
                continue;

            phase = 0;
            window[filled % window.size()] = x;
            ++filled;
        }
    }

    /** Pitch of the last fifth of a second, or nothing if it is too quiet or has no clear pitch. */
    std::optional<Pitch> detect() const
    {
        const auto size = window.size();

        if (filled < size)
            return {};

        std::vector<double> x (size);
        auto energy = 0.0;

        for (size_t i = 0; i < size; ++i)
        {
            x[i] = window[(filled + i) % size];
            energy += x[i] * x[i];
        }

        if (10.0 * std::log10 (energy / (double) size + 1.0e-20) < quietestDb)
            return {};

        // Similarity to the copy delayed by "lag": 1 is identical, -1 is inverted.
        const auto lags = juce::jmin (size * 2 / 3, (size_t) (rate / lowestHz * 3.0));
        std::vector<double> similarity (lags + 1);

        for (size_t lag = 0; lag <= lags; ++lag)
        {
            auto product = 0.0, power = 0.0;

            for (size_t i = 0; i + lag < size; ++i)
            {
                product += x[i] * x[i + lag];
                power += x[i] * x[i] + x[i + lag] * x[i + lag];
            }

            similarity[lag] = 2.0 * product / (power + 1.0e-20);
        }

        const auto first = firstPeriod (similarity);

        if (first <= 0.0)
            return {};

        // The same peak repeats at every multiple of the period. A late one pins it down more finely.
        auto period = first;

        for (auto multiple = 2.0; period * multiple < (double) lags - 2.0; ++multiple)
        {
            const auto expected = period * multiple;
            const auto reach = juce::jmax (1.0, 0.15 * period);
            const auto peak = highestPeak (similarity, expected - reach, expected + reach);

            if (peak <= 0.0 || valueAt (similarity, peak) < 0.7 * valueAt (similarity, first))
                break;

            period = peak / multiple;
        }

        return Pitch { rate / period, valueAt (similarity, first) };
    }

private:
    double firstPeriod (const std::vector<double>& s) const
    {
        const auto shortest = (size_t) (rate / highestHz), longest = juce::jmin (s.size() - 2, (size_t) (rate / lowestHz));
        size_t start = 1;

        // Skip the hill around zero lag.
        while (start < longest && s[start] > 0.0)
            ++start;

        // High notes last only a few samples per period, so look at the true tops between samples.
        const auto isPeak = [&s] (size_t lag) { return s[lag] >= s[lag - 1] && s[lag] >= s[lag + 1]; };
        const auto from = juce::jmax (start, shortest, size_t { 2 });
        auto best = 0.0;

        for (auto lag = from; lag <= longest; ++lag)
            if (isPeak (lag))
                best = juce::jmax (best, height (s, lag));

        if (best < 0.80)
            return 0.0;

        // The first peak that is nearly as high as the highest. Later ones are multiples of it.
        for (auto lag = from; lag <= longest; ++lag)
            if (isPeak (lag) && height (s, lag) > 0.93 * best)
                return refined (s, lag);

        return 0.0;
    }

    static double highestPeak (const std::vector<double>& s, double from, double to)
    {
        const auto low = (size_t) juce::jmax (1.0, std::floor (from)), high = juce::jmin (s.size() - 2, (size_t) std::ceil (to));
        size_t best = 0;

        for (auto lag = low; lag <= high; ++lag)
            if (s[lag] >= s[lag - 1] && s[lag] >= s[lag + 1] && (best == 0 || s[lag] > s[best]))
                best = lag;

        return best == 0 ? 0.0 : refined (s, best);
    }

    /** Top of the parabola through a peak and its neighbours. */
    static double refined (const std::vector<double>& s, size_t lag)
    {
        const auto a = s[lag - 1], b = s[lag], c = s[lag + 1], bend = a - 2.0 * b + c;
        return (double) lag + (std::abs (bend) < 1.0e-12 ? 0.0 : 0.5 * (a - c) / bend);
    }

    static double height (const std::vector<double>& s, size_t lag)
    {
        const auto a = s[lag - 1], b = s[lag], c = s[lag + 1], bend = a - 2.0 * b + c;
        return std::abs (bend) < 1.0e-12 ? b : b - 0.125 * (a - c) * (a - c) / bend;
    }

    static double valueAt (const std::vector<double>& s, double lag)    { return height (s, (size_t) std::lround (lag)); }

    std::array<juce::dsp::IIR::Filter<double>, 3> filters;
    std::vector<double> window;
    double rate = 12000.0;
    size_t filled = 0;
    int reduction = 4, phase = 0;
};
}
