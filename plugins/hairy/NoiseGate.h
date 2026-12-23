#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <cmath>

namespace barulheira
{
/** Listens to the clean input and mutes the pedal below a threshold. Closes fast, like the original.

    The knob is fully off at 0, as in the manual. The threshold range and timing are not
    published, so they are chosen by ear.
*/
class NoiseGate
{
public:
    static constexpr float lowestDb = -75.0f, highestDb = -25.0f, hysteresisDb = 4.0f;
    static constexpr double openSeconds = 0.0005, holdSeconds = 0.030, closeSeconds = 0.006, releaseSeconds = 0.025;

    void prepare (double sampleRate)
    {
        const auto coefficient = [sampleRate] (double seconds) { return (float) (1.0 - std::exp (-1.0 / (seconds * sampleRate))); };
        open = coefficient (openSeconds);
        close = coefficient (closeSeconds);
        release = coefficient (releaseSeconds);
        holdSamples = juce::roundToInt (holdSeconds * sampleRate);
        reset();
    }

    void reset()
    {
        level = 0.0f;
        gain = 1.0f;
        holdLeft = holdSamples;
    }

    /** knob: 0..1 */
    void set (float knob)
    {
        enabled = knob > 0.001f;
        threshold = juce::Decibels::decibelsToGain (lowestDb + knob * (highestDb - lowestDb));
        lowerThreshold = threshold * juce::Decibels::decibelsToGain (-hysteresisDb);
    }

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
    float open = 1.0f, close = 1.0f, release = 1.0f, level = 0.0f, gain = 1.0f, threshold = 0.0f, lowerThreshold = 0.0f;
    int holdSamples = 0, holdLeft = 0;
    bool enabled = false;
};
}
