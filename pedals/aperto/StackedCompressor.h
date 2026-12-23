#pragma once

#include "dsp/FetCompressor.h"

#include <array>

namespace barulheira
{
/** Preamp and two compressors in a row, with the untouched signal beside them. Volts in, volts out. */
class StackedCompressor
{
public:
    /** Gains as factors, times as knob positions from 0 to 1. */
    struct Levels { double in = 1.0, thru = 1.0, dry = 0.0, out = 1.0; };

    static double inGain (double knob)              { return juce::Decibels::decibelsToGain (36.0 * knob); }
    static double thruGain (double knob)            { return juce::Decibels::decibelsToGain (40.0 * knob - 20.0); }
    static double outGain (double knob)             { return 16.0 * std::pow (knob, 4.0); }     // silent, 0 dB in the middle, +24 dB

    /** The input amplifier: nearly clean, then the end of its supply of 24 volts. */
    static double preamp (double volts)
    {
        const auto x = std::clamp (volts, -40.0, 40.0) / railVolts;
        const auto x2 = x * x, x8 = (x2 * x2) * (x2 * x2);
        return railVolts * x / std::sqrt (std::sqrt (std::sqrt (1.0 + x8))) * (1.0 - cubic * railVolts * railVolts * x2 / (1.0 + x2 * x2));
    }

    void prepare (double newSampleRate)
    {
        sampleRate = newSampleRate;
        blocking = 1.0 - std::exp (-juce::MathConstants<double>::twoPi * couplingHz / sampleRate);
        for (auto& stage : stages)
            stage.prepare (sampleRate);
        reset();
    }

    void reset()
    {
        for (auto& stage : stages)
            stage.reset();
        offset.fill (0.0);
    }

    void setTimes (double first, double second)
    {
        stages[0].setTimes (first);
        stages[1].setTimes (second);
    }

    void process (double& left, double& right, const Levels& levels)
    {
        auto l = preamp (left * levels.in), r = preamp (right * levels.in);
        stages[0].process (l, r);
        l *= levels.thru;
        r *= levels.thru;
        stages[1].process (l, r);

        // Capacitors at the output keep back what the curves of the FETs add at 0 Hz.
        offset[0] += blocking * (l - offset[0]);
        offset[1] += blocking * (r - offset[1]);
        left  = levels.dry * left  + levels.out * (l - offset[0]);
        right = levels.dry * right + levels.out * (r - offset[1]);
    }

    double reductionDb (size_t stage) const         { return stages[stage].currentReductionDb(); }

private:
    static constexpr double railVolts = 11.0, cubic = 2.1e-4, couplingHz = 2.0;

    double sampleRate = 192000.0, blocking = 0.0;
    std::array<dsp::FetCompressor, 2> stages;
    std::array<double, 2> offset {};
};
}
