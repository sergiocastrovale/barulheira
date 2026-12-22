#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <array>
#include <cmath>

namespace barulheira::dsp
{
/** One-knob feed-forward compressor with a soft knee and a linked detector.

    The detector works in decibels and has three stages: instant peak capture with a
    short hold, a slow release, and an attack smoother. The hold spans half a cycle of
    a low B on a five-string bass, which stops the gain from following the waveform itself.

    The class only computes a gain. The caller applies it, which keeps the dry and
    compressed paths phase-identical and adds no latency.
*/
class Compressor
{
public:
    static constexpr int   maxChannels    = 2;
    static constexpr float kneeDb         = 8.0f;
    static constexpr float referenceDb    = -18.0f;  // a steady tone here keeps its level
    static constexpr float detectorCutHz  = 90.0f;
    static constexpr float attackSeconds  = 0.006f;
    static constexpr float holdSeconds    = 0.017f;
    static constexpr float holdSlackDb    = 0.1f;
    static constexpr float releaseSeconds = 0.120f;

    struct Curve
    {
        float thresholdDb, slope, makeupDb;
    };

    /** Gain reduction in dB (positive) for a steady level. */
    static float reductionDb (float levelDb, float thresholdDb, float slope)
    {
        const auto over = levelDb - thresholdDb;

        if (over <= -0.5f * kneeDb)
            return 0.0f;

        if (over >= 0.5f * kneeDb)
            return slope * over;

        const auto x = over + 0.5f * kneeDb;
        return slope * x * x / (2.0f * kneeDb);
    }

    /** Maps the 0..1 knob to a curve: 0 is 1:1 (no effect), 1 is 6:1 at -34 dB. */
    static Curve curveFor (float amount)
    {
        const auto threshold = -10.0f - 24.0f * amount;
        const auto slope     = 1.0f - 1.0f / (1.0f + 5.0f * amount);
        return { threshold, slope, reductionDb (referenceDb, threshold, slope) };
    }

    void prepare (double sampleRate)
    {
        const auto coefficient = [sampleRate] (double seconds)
        {
            return (float) (1.0 - std::exp (-1.0 / (seconds * sampleRate)));
        };

        attack      = coefficient (attackSeconds);
        release     = coefficient (releaseSeconds);
        lowCut      = coefficient (1.0 / (juce::MathConstants<double>::twoPi * detectorCutHz));
        holdSamples = (int) std::ceil (holdSeconds * sampleRate);
        reset();
    }

    void reset()
    {
        lows.fill (0.0f);
        held = envelope = 0.0f;
        holdLeft = 0;
    }

    /** Feeds one frame to the detector and returns the linear gain, make-up included. */
    float nextGain (const float* const* channels, int numChannels, int index, float amount)
    {
        auto peak = 0.0f;

        for (int ch = 0; ch < juce::jmin (numChannels, maxChannels); ++ch)
        {
            auto& low = lows[(size_t) ch];
            const auto in = channels[ch][index];
            low += lowCut * (in - low);
            peak = juce::jmax (peak, std::abs (in - low));
        }

        const auto curve  = curveFor (amount);
        const auto level  = 20.0f * std::log10 (juce::jmax (peak, 1.0e-6f));
        const auto target = reductionDb (level, curve.thresholdDb, curve.slope);

        if (target >= held - holdSlackDb)
        {
            // The slack matters: sampled peaks of a steady note are never exactly equal,
            // and missing one would let the gain sag until the next.
            held = juce::jmax (held, target);
            holdLeft = holdSamples;
        }
        else if (holdLeft > 0)
        {
            --holdLeft;
        }
        else
        {
            held += release * (target - held);
        }

        envelope += attack * (held - envelope);

        return std::pow (10.0f, (curve.makeupDb - envelope) * 0.05f);
    }

    float currentReductionDb() const    { return envelope; }

private:
    std::array<float, maxChannels> lows {};
    float attack = 1.0f, release = 1.0f, lowCut = 1.0f;
    float held = 0.0f, envelope = 0.0f;
    int holdSamples = 0, holdLeft = 0;
};
}
