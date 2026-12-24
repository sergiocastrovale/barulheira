#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace barulheira::dsp
{
/** Keeps the output below a ceiling, to protect ears and speakers. What stays below passes without any change, and there
    is no delay: a peak that is too loud is turned down at once. The level comes back slowly after it. */
class Limiter
{
public:
    static constexpr float ceilingDb = -1.0f;
    static constexpr double holdSeconds = 0.050, releaseSeconds = 0.200;

    void prepare (double sampleRate)
    {
        release = (float) (1.0 - std::exp (-1.0 / (releaseSeconds * sampleRate)));
        holdSamples = juce::roundToInt (holdSeconds * sampleRate);
        reset();
    }

    void reset()
    {
        gain = 1.0f;
        holdLeft = 0;
    }

    /** Switched off while it works, it lets go as slowly as ever, so nothing clicks. */
    void set (bool isOn)        { enabled = isOn; }

    /** The gain for this sample. inputPeak: the louder one of both sides. */
    float next (float inputPeak)
    {
        const auto allowed = enabled && inputPeak > ceiling ? ceiling / inputPeak : 1.0f;

        if (allowed <= gain)
        {
            holdLeft = allowed < 1.0f ? holdSamples : 0;
            gain = allowed;
        }
        else if (enabled && holdLeft > 0)
        {
            --holdLeft;
        }
        else
        {
            gain += release * (1.0f - gain);
            gain = gain > 0.99999f ? allowed : juce::jmin (gain, allowed);
        }

        return gain;
    }

private:
    const float ceiling = juce::Decibels::decibelsToGain (ceilingDb);
    float gain = 1.0f, release = 0.0f;
    int holdSamples = 0, holdLeft = 0;
    bool enabled = false;
};
}
