#pragma once

#include <juce_core/juce_core.h>

namespace barulheira::dsp::circuit
{
/** The parts of a circuit that switches and relays change. Each glides to its new value within 10 ms, so that nothing clicks.
    They move by ratios, so no value may be 0. Or in even steps, for contacts given by their conductance: then a grid that
    changes from one resistor to another is never left without both. */
template <size_t count, bool evenly = false>
class Glides
{
public:
    using Values = std::array<double, count>;

    void prepare (double rate)                      { steps = juce::jmax (1, juce::roundToInt (0.01 * rate / interval)); }

    /** Starts to move if one of them is new. */
    void aim (const Values& values)
    {
        if (std::exchange (wanted, values) == values)
            return;

        left = steps;
        for (size_t i = 0; i < count; ++i)
            factors[i] = evenly ? (wanted[i] - now[i]) / steps : std::pow (wanted[i] / now[i], 1.0 / steps);
    }

    void jump()
    {
        now = wanted;
        left = wait = 0;
    }

    /** Call once per step. True when the values have changed. */
    bool process()
    {
        if (left == 0 || wait-- > 0)
            return false;

        wait = interval - 1;
        --left;
        for (size_t i = 0; i < count; ++i)
            now[i] = left == 0 ? wanted[i] : evenly ? now[i] + factors[i] : now[i] * factors[i];

        return true;
    }

    double operator[] (size_t i) const              { return now[i]; }

private:
    static constexpr int interval = 64;             // steps between two updates

    static constexpr Values ones()                  { Values v {}; for (auto& x : v) x = 1.0; return v; }

    Values now = ones(), wanted = ones(), factors = ones();
    int left = 0, wait = 0, steps = 1;
};
}
