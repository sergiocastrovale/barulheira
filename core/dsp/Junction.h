#pragma once

#include "Pair.h"

namespace barulheira::dsp::circuit
{
constexpr double thermalVoltage = 0.025852;     // 27 degrees C

/** Limits how far a junction may move in one Newton iteration (the classic SPICE rule). */
struct JunctionLimit
{
    JunctionLimit (double emission, double saturation)
        : vt (emission * thermalVoltage), critical (vt * std::log (vt / (juce::MathConstants<double>::sqrt2 * saturation))) {}

    double operator() (double next, double last) const
    {
        if (next <= critical || std::abs (next - last) <= 2.0 * vt)
            return next;

        if (last <= 0.0)
            return vt * std::log (std::max (next / vt, 1.0e-10));

        const auto step = 1.0 + (next - last) / vt;
        return step > 0.0 ? last + vt * std::log (step) : critical;
    }

    double vt, critical;
};
}
