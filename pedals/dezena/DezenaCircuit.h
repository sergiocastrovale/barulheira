#pragma once

#include "dsp/Pair.h"

#include <complex>

namespace barulheira
{
/** The circuit of an MXR Ten Band EQ. Volts in, volts out.

    Values follow George Giblet's trace of the M-108 of 1977, and part numbers in the comments are his. Gain and Volume,
    and the supply of 18 volts, are those of today's M108S. docs/pedals/dezena.md tells what is known and what is not.

    All sliders sit around one op amp. Each one feeds a coil and a capacitor in series, whose resonance is its band, and
    the coil is another op amp that acts like one. Moved up, a slider takes away from the feedback of the first op amp at
    this frequency, so there is more. Moved down, it takes away from the input.

    Without clipping, everything between two samples is known except the voltage at the first op amp, so it can be
    calculated at once, without trying. An op amp at its limit only turns one straight line into another.
    tests/spice/dezena.py holds the same circuit for ngspice.
*/
class DezenaCircuit
{
public:
    static constexpr size_t bands = 10;
    static constexpr double wantedRate = 192000.0;

    struct Controls
    {
        double gain, volume;                    // dB
        std::array<double, bands> levels;       // dB, from 31 Hz to 16 kHz
    };

    void prepare (double rate, const Controls& c)
    {
        const auto conductance = [rate] (double farads) { return 2.0 * rate * farads; };
        input = conductance (47.0e-9);          // C2
        lift = conductance (10.0e-9);           // C3
        drop = conductance (10.0e-9);           // C5
        output = conductance (10.0e-6);         // C6

        for (size_t k = 0; k < bands; ++k)
        {
            auto& b = band[k];
            const auto& p = parts[k];
            b.series = conductance (p.series);

            if (p.coil <= 0.0)                  // 16 kHz has a resistor instead of a coil
            {
                b.coil = b.toGround = 0.0;
                b.sum = 1.0;
                b.free = b.stuck = 1.0 / follower;
                b.freeMemory = b.stuckMemory = 0.0;
                continue;
            }

            b.coil = conductance (p.coil);
            b.toGround = 1.0 / p.toGround;
            b.sum = b.coil + b.toGround;
            b.free = (b.coil + 1.0 / follower) * b.toGround / b.sum;
            b.freeMemory = (b.coil + 1.0 / follower) / b.sum - 1.0;
            b.stuck = b.coil * b.toGround / b.sum + 1.0 / follower;
            b.stuckMemory = b.coil / b.sum - 1.0;
        }

        levels.fill (1000.0);                   // not possible, so all are calculated
        reset (c);
    }

    void reset (const Controls& c)
    {
        setControls (c);
        sides = {};
    }

    void setControls (const Controls& c)
    {
        gain = decibels (c.gain);
        volume = decibels (c.volume);

        for (size_t k = 0; k < bands; ++k)
        {
            if (juce::exactlyEqual (std::exchange (levels[k], c.levels[k]), c.levels[k]))
                continue;

            auto& b = band[k];
            b.up = positionOf (k, c.levels[k]);
            b.down = 1.0 - b.up;
            const auto before = 1.0 / b.series + track * b.up * b.down;     // the wiper and the capacitor
            b.freeCurrent = 1.0 / (before + 1.0 / b.free);
            b.stuckCurrent = 1.0 / (before + 1.0 / b.stuck);
        }

        freeLoad = 1.0 / arm;
        for (const auto& b : band)
            freeLoad += b.freeCurrent * b.down;
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        std::array<double, dsp::circuit::Pair::size> v;
        volts.store (v.data());

        for (size_t i = 0; i < v.size(); ++i)
            v[i] = processSide (sides[i], v[i]);

        return dsp::circuit::Pair::load (v.data());
    }

    /** Where the slider of a band has to be, from 0 to 1, to change its own frequency by this much while the others are in
        the middle. The real one does nearly everything in the last tenth of its way. */
    static double positionOf (size_t k, double wanted)
    {
        const auto omega = juce::MathConstants<double>::twoPi * centreOf (k);
        std::complex<double> others;

        for (size_t i = 0; i < bands; ++i)
            if (i != k)
                others += 0.5 / (impedance (i, omega) + 0.25 * track);

        const auto own = impedance (k, omega);
        const auto change = [&] (double up)
        {
            const auto current = 1.0 / (own + track * up * (1.0 - up));
            return 20.0 * std::log10 (std::abs ((1.0 + arm * (others + up * current)) / (1.0 + arm * (others + (1.0 - up) * current))));
        };

        // Down is up turned over.
        auto low = 0.5, high = 1.0;
        for (int i = 0; i < 30; ++i)
        {
            const auto middle = 0.5 * (low + high);
            (change (middle) < std::abs (wanted) ? low : high) = middle;
        }

        const auto up = high > 1.0 - 1.0e-8 ? 1.0 : 0.5 * (low + high);
        return wanted < 0.0 ? 1.0 - up : juce::exactlyEqual (wanted, 0.0) ? 0.5 : up;
    }

    /** Hz of the resonance, or what is printed for the highest band, which has none. */
    static double centreOf (size_t k)
    {
        const auto& p = parts[k];
        return p.coil > 0.0 ? 1.0 / (juce::MathConstants<double>::twoPi * std::sqrt (p.series * p.coil * p.toGround * follower)) : 16000.0;
    }

    /** For the tests, like a Section: how often it had to look again which op amps are at their limit. */
    static constexpr int maxIterations = 12;
    int worstIterations = 0;

    template <typename Function>
    void forAll (Function&& f)                  { f (*this); }

private:
    struct Parts { double series, coil, toGround; };

    //                                               C7...C25  C8...C24  R10...R26
    static constexpr std::array<Parts, bands> parts { { { 4.7e-6,  100.0e-9, 100.0e3 },
                                                        { 2.2e-6,  47.0e-9,  120.0e3 },
                                                        { 1.0e-6,  33.0e-9,  100.0e3 },
                                                        { 680.0e-9, 15.0e-9, 91.0e3 },
                                                        { 330.0e-9, 10.0e-9, 68.0e3 },
                                                        { 150.0e-9, 6.8e-9,  51.0e3 },
                                                        { 68.0e-9, 4.7e-9,   43.0e3 },
                                                        { 33.0e-9, 3.3e-9,   33.0e3 },
                                                        { 22.0e-9, 1.5e-9,   27.0e3 },
                                                        { 22.0e-9, 0.0,      0.0 } } };

    static constexpr double follower = 470.0;                   // R11...R28
    static constexpr double arm = 2.4e3, track = 50.0e3;        // R5 and R6, RV1...RV10
    static constexpr double inputLoad = 1.0e6;                  // R1
    static constexpr double liftGround = 470.0, liftFeedback = 4.7e3, dropSeries = 4.7e3;       // R3, R4, R7
    static constexpr double outputSeries = 470.0, outputLoad = 10.0e3;                          // R8, R9

    /** Volts that an op amp can reach on either side. The maker says that +14 dBV at 1 kHz still get through. The first op amp
        lifts them by another 5 %. */
    static constexpr double limit = 7.45;

    struct Band
    {
        // Conductances of the capacitors and the resistor. The coil is the second capacitor, that resistor and the op amp.
        double series, coil, toGround, sum;
        // What the coil lets through, and how its past counts, with an op amp that works and with one at its limit.
        double free, freeMemory, stuck, stuckMemory;
        // The slider, and current for each volt between it and the past.
        double up, down, freeCurrent, stuckCurrent;
    };

    struct Side
    {
        double input = 0.0, lift = 0.0, drop = 0.0, output = 0.0;       // the past of the capacitors
        std::array<double, bands> series {}, coil {};
        std::array<int, bands> stuck {};                                // op amps of the coils: -1 or 1 at a limit
        bool anyStuck = false;
    };

    static double decibels (double db)          { return std::pow (10.0, 0.05 * db); }
    static double limited (double volts)        { return juce::jlimit (-limit, limit, volts); }

    static std::complex<double> impedance (size_t k, double omega)
    {
        const auto& p = parts[k];
        const std::complex<double> s { 0.0, omega };
        return 1.0 / (s * p.series) + follower * (1.0 + s * p.toGround * p.coil) / (1.0 + s * follower * p.coil);
    }

    double processSide (Side& s, double volts)
    {
        // C2 and R1
        const auto in = (volts - s.input / input) / (inputLoad + 1.0 / input);
        const auto plus = in * inputLoad;
        s.input = input * (volts - plus) + in;

        // U6A lifts the treble, and R7 with C5 takes it back at the end. So the noise of the rest gets less.
        const auto wanted = gain * plus;
        auto current = (wanted - s.lift / lift) / (liftGround + 1.0 / lift);
        auto lifted = wanted + liftFeedback * current;

        if (std::abs (lifted) > limit)
        {
            lifted = limited (lifted);
            current = (lifted - s.lift / lift) / (liftFeedback + liftGround + 1.0 / lift);
        }

        s.lift += 2.0 * current;

        const auto equalized = equalize (s, lifted);

        // R7 and C5, then U4A
        const auto charging = (equalized - s.drop / drop) / (dropSeries + 1.0 / drop);
        const auto dropped = equalized - dropSeries * charging;
        s.drop += 2.0 * charging;

        // R8, C6 and R9
        const auto driven = limited (volume * dropped);
        const auto out = (driven - s.output / output) / (outputSeries + outputLoad + 1.0 / output);
        s.output += 2.0 * out;
        return out * outputLoad;
    }

    /** U5A with all bands. */
    double equalize (Side& s, double volts)
    {
        std::array<double, bands> past, currents;
        double result = 0.0;

        for (int round = 1;; ++round)
        {
            worstIterations = juce::jmax (worstIterations, round);

            if (! s.anyStuck)
            {
                for (size_t k = 0; k < bands; ++k)
                    past[k] = band[k].freeMemory * s.coil[k] / band[k].free - s.series[k] / band[k].series;

                result = solveFree (volts, past, currents);
            }

            if (s.anyStuck || std::abs (result) > limit)
                result = solve (s, volts, past, currents);

            if (! changeStuck (s, currents) || round == maxIterations)
                break;
        }

        for (size_t k = 0; k < bands; ++k)
        {
            const auto& b = band[k];
            const auto top = topOfCoil (s, k, currents[k]), plus = (b.coil * top - s.coil[k]) / b.sum;
            s.coil[k] += 2.0 * (b.coil * (top - plus) - s.coil[k]);
            s.series[k] += 2.0 * currents[k];
        }

        return result;
    }

    /** With every op amp below its limit: both inputs of U5A have the same voltage. Returns its output, which may turn out to be
        above the limit. */
    double solveFree (double volts, const std::array<double, bands>& past, std::array<double, bands>& currents) const
    {
        auto drawn = volts / arm;
        for (size_t k = 0; k < bands; ++k)
            drawn -= band[k].freeCurrent * band[k].down * past[k];

        const auto both = drawn / freeLoad;
        auto feedback = 0.0;

        for (size_t k = 0; k < bands; ++k)
        {
            currents[k] = band[k].freeCurrent * (both + past[k]);
            feedback += band[k].up * currents[k];
        }

        return both + arm * feedback;
    }

    double solve (const Side& s, double volts, std::array<double, bands>& past, std::array<double, bands>& currents) const
    {
        std::array<double, bands> perVolt;
        double upUp = 0.0, upDown = 0.0, downDown = 0.0, upPast = 0.0, downPast = 0.0;

        for (size_t k = 0; k < bands; ++k)
        {
            const auto& b = band[k];
            const auto stuck = s.stuck[k] != 0;
            perVolt[k] = stuck ? b.stuckCurrent : b.freeCurrent;
            past[k] = memory (s, k) / (stuck ? b.stuck : b.free) - s.series[k] / b.series;
            upUp += perVolt[k] * b.up * b.up;
            upDown += perVolt[k] * b.up * b.down;
            downDown += perVolt[k] * b.down * b.down;
            upPast += perVolt[k] * b.up * past[k];
            downPast += perVolt[k] * b.down * past[k];
        }

        auto minus = (volts / arm - downPast) / (1.0 / arm + upDown + downDown), plus = minus;
        auto result = minus + arm * ((upUp + upDown) * minus + upPast);

        // Its inputs now have different voltages, and the sliders connect them.
        if (std::abs (result) > limit)
        {
            result = limited (result);
            constexpr auto across = (double) bands / track;
            const auto a = 1.0 / arm + across + downDown, b = upDown - across, d = 1.0 / arm + across + upUp;
            const auto first = volts / arm - downPast, second = result / arm - upPast, scale = 1.0 / (a * d - b * b);
            plus = (first * d - second * b) * scale;
            minus = (second * a - first * b) * scale;
        }

        for (size_t k = 0; k < bands; ++k)
            currents[k] = perVolt[k] * (minus * band[k].up + plus * band[k].down + past[k]);

        return result;
    }

    /** Current that comes from the past of a coil. */
    double memory (const Side& s, size_t k) const
    {
        const auto& b = band[k];
        return s.stuck[k] != 0 ? b.stuckMemory * s.coil[k] - s.stuck[k] * limit / follower : b.freeMemory * s.coil[k];
    }

    double topOfCoil (const Side& s, size_t k, double current) const
    {
        return (current - memory (s, k)) / (s.stuck[k] != 0 ? band[k].stuck : band[k].free);
    }

    /** Looks which op amps of the coils are at their limit now. True if that is new. */
    bool changeStuck (Side& s, const std::array<double, bands>& currents) const
    {
        auto changed = false;
        s.anyStuck = false;

        for (size_t k = 0; k + 1 < bands; ++k)
        {
            const auto plus = (band[k].coil * topOfCoil (s, k, currents[k]) - s.coil[k]) / band[k].sum;
            const auto now = plus > limit ? 1 : plus < -limit ? -1 : 0;
            changed = changed || now != s.stuck[k];
            s.stuck[k] = now;
            s.anyStuck = s.anyStuck || now != 0;
        }

        return changed;
    }

    double input = 1.0, lift = 1.0, drop = 1.0, output = 1.0;           // conductances of the capacitors
    double gain = 1.0, volume = 1.0, freeLoad = 1.0;
    std::array<Band, bands> band {};
    std::array<double, bands> levels {};
    std::array<Side, dsp::circuit::Pair::size> sides {};
};
}
