#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace barulheira::dsp
{
/** Counts beats and plays a short click on each, a higher one on the first of a bar. It counts even while it is silent. */
class Metronome
{
public:
    static constexpr double clickHz = 1000.0, firstHz = 1500.0, clickSeconds = 0.030;

    void prepare (double newSampleRate)
    {
        sampleRate = newSampleRate;
        fade = (float) std::exp (-6.9 / (clickSeconds * sampleRate));       // down by 60 dB
        restart();
    }

    /** The next sample is the first beat of a bar. */
    void restart()
    {
        beat = 0.0;
        next = barStart = 0;
        level = 0.0f;
    }

    /** Beats since the start, at the next sample. */
    double getBeat() const                      { return beat; }

    /** Adds the clicks to all channels, if there is a gain. With another number of beats, a new bar starts with the next beat.
        Returns true if a beat began. */
    bool process (float* const* data, int channels, int length, double beatsPerMinute, int beatsPerBar, float gain)
    {
        const auto perSample = beatsPerMinute / (60.0 * sampleRate);
        const auto first = next;

        if (std::exchange (bar, beatsPerBar) != beatsPerBar)
            barStart = next;

        for (int i = 0; i < length; ++i)
        {
            if (beat >= (double) next - 1.0e-9)
            {
                const auto isFirst = beatsPerBar > 1 && (next - barStart) % beatsPerBar == 0;
                step = juce::MathConstants<double>::twoPi * (isFirst ? firstHz : clickHz) / sampleRate;
                phase = 0.0;
                level = 1.0f;
                ++next;
            }

            if (level > 0.001f)
            {
                const auto click = gain * level * (float) std::sin (phase);
                phase += step;
                level *= fade;

                if (gain > 0.0f)
                    for (int ch = 0; ch < channels; ++ch)
                        data[ch][i] += click;
            }

            beat += perSample;
        }

        return next != first;
    }

private:
    double sampleRate = 48000.0, beat = 0.0, phase = 0.0, step = 0.0;
    juce::int64 next = 0, barStart = 0;         // the beat that comes next, and one with which a bar started
    int bar = 0;                                // beats in it
    float level = 0.0f, fade = 0.0f;
};
}
