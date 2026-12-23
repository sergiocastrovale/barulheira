#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace barulheira::dsp
{
/** One compressor in the style of the UREI 1176: a FET turns the signal down, a detector watches the result.

    The threshold is fixed, so the input level decides how much is compressed. The detector follows
    the waveform itself and not an average. It fills a capacitor quickly, which then empties slowly.
    With a fast release the gain therefore moves within each cycle of a low note, and distorts it, as
    in the original. Run it at 170 kHz or more.

    The original listens to its own output. That loop is solved here in advance: seen from the input
    it is a slope of 1 - 1/ratio, and an attack that is faster by the ratio. The attack times below
    are the ones that can be measured from outside.
*/
class FetCompressor
{
public:
    static constexpr double thresholdDb = -10.0;            // 0 dB is 1 volt
    static constexpr double ratio = 4.0;
    static constexpr double kneeDb = 12.0;
    static constexpr double fastestAttack = 20.0e-6, slowestAttack = 800.0e-6;
    /** Of the capacitor alone. The memory below stretches the slowest to the published 1.1 s. */
    static constexpr double fastestRelease = 0.050, slowestRelease = 0.80;

    /** A part of the gain reduction stays longer after a long loud passage. */
    static constexpr double memoryShare = 0.3, memorySeconds = 0.25;

    /** Second harmonic of the FET, relative to its output in volts, when it turns the signal down completely. */
    static constexpr double fetCurve = 0.008;

    /** From fast attack with slow release to slow attack with fast release, for a knob from 0 to 1. */
    static double attackSeconds (double knob)       { return fastestAttack * std::pow (slowestAttack / fastestAttack, knob); }
    static double releaseSeconds (double knob)      { return slowestRelease * std::pow (fastestRelease / slowestRelease, knob); }

    /** Gain reduction in dB, as a positive number, for a steady peak level. */
    static double reductionDb (double levelDb)
    {
        constexpr auto slope = 1.0 - 1.0 / ratio;
        const auto x = std::clamp (levelDb - thresholdDb + 0.5 * kneeDb, 0.0, kneeDb);
        return slope * (x * x / (2.0 * kneeDb) + std::max (0.0, levelDb - thresholdDb - 0.5 * kneeDb));
    }

    void prepare (double newSampleRate)
    {
        sampleRate = newSampleRate;
        memorySpeed = speed (memorySeconds);
        reset();
    }

    void reset()                                    { reduction = memory = 0.0; }

    void setTimes (double knob)
    {
        attack = speed (attackSeconds (knob));
        release = speed (releaseSeconds (knob));
    }

    /** One sample of each side. Both get the same gain, so the stereo image does not move. */
    void process (double& left, double& right)
    {
        const auto peak = std::max (std::abs (left), std::abs (right));
        const auto target = peak > lowestPeak ? reductionDb (20.0 * std::log10 (peak)) : 0.0;

        if (target > reduction)
            reduction += attack * (target - reduction);
        else
            reduction += release * (std::min (memory, reduction) - reduction);

        memory += memorySpeed * (memoryShare * reduction - memory);

        const auto gain = std::exp (-0.05 * std::numbers::ln10 * reduction);
        const auto curve = fetCurve * (1.0 - gain);
        for (auto* side : { &left, &right })
        {
            const auto out = gain * *side;
            *side = out + curve * out * out;
        }
    }

    double currentReductionDb() const               { return reduction; }

private:
    static inline const double lowestPeak = std::pow (10.0, 0.05 * (thresholdDb - 0.5 * kneeDb));

    double speed (double seconds) const             { return 1.0 - std::exp (-1.0 / (seconds * sampleRate)); }

    double sampleRate = 192000.0;
    double attack = 1.0, release = 1.0, memorySpeed = 1.0;
    double reduction = 0.0, memory = 0.0;           // dB
};
}
