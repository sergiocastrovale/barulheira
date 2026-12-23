#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <cmath>

namespace barulheira::dsp
{
/** Computes a gain that is 1 while the signal is louder than a threshold and 0 below it.

    The caller applies the gain, which may be to another signal than the one listened to.
*/
class NoiseGate
{
public:
    struct Timing { double hold, close; };      // seconds

    static constexpr float hysteresisDb = 4.0f;
    static constexpr double openSeconds = 0.0005, releaseSeconds = 0.025;

    explicit NoiseGate (Timing t) : timing (t) {}

    void prepare (double sampleRate)
    {
        const auto coefficient = [sampleRate] (double seconds) { return (float) (1.0 - std::exp (-1.0 / (seconds * sampleRate))); };
        open = coefficient (openSeconds);
        close = coefficient (timing.close);
        release = coefficient (releaseSeconds);
        holdSamples = juce::roundToInt (timing.hold * sampleRate);
        reset();
    }

    void reset()
    {
        level = 0.0f;
        gain = 1.0f;
        holdLeft = holdSamples;
    }

    void set (bool isOn, float thresholdDb)
    {
        enabled = isOn;

        if (! juce::exactlyEqual (thresholdDb, lastThresholdDb))
        {
            lastThresholdDb = thresholdDb;
            threshold = juce::Decibels::decibelsToGain (thresholdDb);
            lowerThreshold = threshold * juce::Decibels::decibelsToGain (-hysteresisDb);
        }
    }

    /** True while the signal is being muted. */
    bool isClosed() const       { return enabled && holdLeft == 0; }

    float next (float inputPeak)
    {
        level = inputPeak > level ? inputPeak : level + release * (inputPeak - level);

        if (level > threshold || (holdLeft > 0 && level > lowerThreshold))
            holdLeft = holdSamples;
        else if (holdLeft > 0)
            --holdLeft;

        const auto wanted = ! enabled || holdLeft > 0 ? 1.0f : 0.0f;
        gain += (wanted > gain ? open : close) * (wanted - gain);

        if (std::abs (wanted - gain) < 1.0e-5f)
            gain = wanted;

        return gain;
    }

private:
    Timing timing;
    float open = 1.0f, close = 1.0f, release = 1.0f, level = 0.0f, gain = 1.0f;
    float threshold = 0.0f, lowerThreshold = 0.0f, lastThresholdDb = -1000.0f;
    int holdSamples = 0, holdLeft = 0;
    bool enabled = false;
};
}
