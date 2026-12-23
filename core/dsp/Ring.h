#pragma once

#include <juce_core/juce_core.h>

#include <concepts>
#include <vector>

namespace barulheira::dsp
{
/** Memory for delays. The newest value is 0 samples old.

    reset() takes no time, however long the memory is: values from before it read as silence.
*/
class Ring
{
public:
    void prepare (int longestDelay)
    {
        data.assign ((size_t) juce::nextPowerOfTwo (longestDelay + 4), 0.0f);
        mask = data.size() - 1;
        reset();
    }

    void reset()                                { newest = 0; filled = 0; }

    forcedinline void push (float x)
    {
        newest = (newest + 1) & mask;
        data[newest] = x;
        filled = juce::jmin (filled + 1, data.size());
    }

    forcedinline float read (int age) const
    {
        return (size_t) age < filled ? data[(newest - (size_t) age) & mask] : 0.0f;
    }

    /** Between two samples. age must be at least 1. */
    template <std::floating_point Number>
    forcedinline float read (Number age) const
    {
        const auto whole = (int) age;
        return between (read (whole - 1), read (whole), read (whole + 1), read (whole + 2), (float) (age - (Number) whole));
    }

    /** Lets the newest values fade to silence. */
    void fadeEnd (int samples)
    {
        for (int age = 0; age < samples; ++age)
            data[(newest - (size_t) age) & mask] *= (float) age / (float) samples;
    }

    /** The cubic curve through four neighbours, u of the way from b to c. */
    static forcedinline float between (float a, float b, float c, float d, float u)
    {
        return b + 0.5f * u * (c - a + u * (2.0f * a - 5.0f * b + 4.0f * c - d + u * (3.0f * (b - c) + d - a)));
    }

private:
    std::vector<float> data;
    size_t mask = 0, newest = 0, filled = 0;
};

/** Smears a signal without colouring it. */
struct Diffuser
{
    Ring ring;
    int samples = 1;

    forcedinline float process (float x, float amount)
    {
        const auto delayed = ring.read (samples - 1);
        const auto inside = x - amount * delayed;
        ring.push (inside);
        return delayed + amount * inside;
    }
};
}
