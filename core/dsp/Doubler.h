#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <vector>

namespace barulheira::dsp
{
/** Delays one channel by a few milliseconds, which makes a mono signal sound wide.

    Changing the time blends from the old delay to the new one, so it neither clicks nor bends the pitch.
    Off is a delay of zero, which passes the signal through untouched.
*/
class Doubler
{
public:
    static constexpr float shortestMs = 1.0f, longestMs = 30.0f;
    static constexpr double fadeSeconds = 0.020;

    void prepare (double newSampleRate, bool on, float ms)
    {
        sampleRate = newSampleRate;
        history.assign ((size_t) juce::nextPowerOfTwo (delayFor (true, longestMs) + 1), 0.0f);
        step = (float) (1.0 / (fadeSeconds * sampleRate));
        reset (on, ms);
    }

    void reset (bool on, float ms)
    {
        std::fill (history.begin(), history.end(), 0.0f);
        current = next = delayFor (on, ms);
        fade = 1.0f;
    }

    void process (float* samples, int count, bool on, float ms)
    {
        const auto wanted = delayFor (on, ms);
        const auto mask = history.size() - 1;

        for (int i = 0; i < count; ++i)
        {
            if (fade >= 1.0f && wanted != current)
            {
                next = wanted;
                fade = 0.0f;
            }

            history[write] = samples[i];
            samples[i] = history[(write - (size_t) current) & mask];

            if (fade < 1.0f)
            {
                fade = juce::jmin (1.0f, fade + step);
                samples[i] += fade * (history[(write - (size_t) next) & mask] - samples[i]);

                if (fade >= 1.0f)
                    current = next;
            }

            write = (write + 1) & mask;
        }
    }

    int delayFor (bool on, float ms) const      { return on ? juce::roundToInt (0.001 * ms * sampleRate) : 0; }

private:
    std::vector<float> history { 0.0f };
    double sampleRate = 48000.0;
    size_t write = 0;
    int current = 0, next = 0;
    float fade = 1.0f, step = 1.0f;
};
}
