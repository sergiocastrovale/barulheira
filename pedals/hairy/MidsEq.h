#pragma once

#include <juce_dsp/juce_dsp.h>

#include <array>

namespace barulheira
{
/** The parametric mids section: +/-10 dB, 310 Hz to 5 kHz, two widths.

    Range, boost and the small volume lift when engaged come from the manual. It gives no
    numbers for the widths, only "broader" and "very resonant", so those two are chosen by ear.
*/
class MidsEq
{
public:
    static constexpr float maxBoostDb = 10.0f, lowestHz = 310.0f, highestHz = 5000.0f;
    static constexpr double lowQ = 0.8, highQ = 4.0;
    static constexpr double lowLiftDb = 0.8, highLiftDb = 1.5;

    void prepare (double newSampleRate)
    {
        sampleRate = newSampleRate;
        level.reset (sampleRate, 0.030);
        octave.reset (sampleRate, 0.030);
        width.reset (sampleRate, 0.030);
    }

    /** Forgets the past and jumps to these settings. */
    void reset (float db, float hz, bool resonant)
    {
        level.setCurrentAndTargetValue (db);
        octave.setCurrentAndTargetValue (std::log2 (hz));
        width.setCurrentAndTargetValue (resonant ? 1.0f : 0.0f);
        update();
        states.fill ({});
        untilUpdate = 0;
    }

    void set (float db, float hz, bool resonant)
    {
        level.setTargetValue (db);
        octave.setTargetValue (std::log2 (hz));
        width.setTargetValue (resonant ? 1.0f : 0.0f);
    }

    /** Call once per sample frame, before processing its channels. */
    void nextFrame()
    {
        if (untilUpdate == 0)
        {
            untilUpdate = interval;

            if (level.isSmoothing() || octave.isSmoothing() || width.isSmoothing())
            {
                level.skip (interval);
                octave.skip (interval);
                width.skip (interval);
                update();
            }
        }

        --untilUpdate;
    }

    float process (int channel, float input)
    {
        auto& s = states[(size_t) channel];
        const auto x = (double) input;
        const auto y = c[0] * x + s[0];
        s[0] = c[1] * x - c[3] * y + s[1];
        s[1] = c[2] * x - c[4] * y;
        return (float) (y * lift);
    }

private:
    static constexpr int interval = 16;

    void update()
    {
        const auto w = (double) width.getCurrentValue();
        const auto q = lowQ * std::pow (highQ / lowQ, w);
        const auto hz = std::exp2 ((double) octave.getCurrentValue());
        const auto gain = juce::Decibels::decibelsToGain ((double) level.getCurrentValue());
        const auto k = juce::dsp::IIR::ArrayCoefficients<double>::makePeakFilter (sampleRate, hz, q, gain);
        c = { k[0] / k[3], k[1] / k[3], k[2] / k[3], k[4] / k[3], k[5] / k[3] };
        lift = juce::Decibels::decibelsToGain (lowLiftDb + w * (highLiftDb - lowLiftDb));
    }

    double sampleRate = 48000.0, lift = 1.0;
    juce::SmoothedValue<float> level, octave, width;
    std::array<double, 5> c { 1.0, 0.0, 0.0, 0.0, 0.0 };
    std::array<std::array<double, 2>, 2> states {};
    int untilUpdate = 0;
};
}
