#pragma once

#include "Pair.h"

namespace barulheira::dsp::circuit
{
/** One half of an NE570: an amplifier whose gain follows the average level of a signal. In front of a delay chip it is set up to
    halve all differences in level, behind it another one doubles them again, and the noise of the chip with them.
    A capacitor averages the rectified signal through 10k inside the chip. */
class Compander
{
public:
    explicit Compander (double farads) : seconds (10.0e3 * farads) {}

    void prepare (double sampleRate)                    { perStep = 1.0 / (seconds * sampleRate); }
    void reset()                                        { level = Pair (0.0); }

    /** The louder the signal, the more gain. ohms: from the inside of the chip to its output, usually 20k.
        stolen: volts of the level that something else takes away. */
    Pair expand (Pair in, double ohms, double rail, double stolen = 0.0)
    {
        track (in);
        return ends (in * max (level - Pair (stolen), Pair (0.0)) * Pair (ohms / unityOhms), rail);
    }

    /** The other way round: the signal that comes out sets the gain. ohms: from the input to the inside of the chip, usually 20k. */
    Pair compress (Pair in, double ohms, double rail)
    {
        const auto out = ends (in * Pair (unityOhms / ohms) / max (level, Pair (lowest)), rail);
        track (out);
        return out;
    }

    /** The average level in volts. */
    Pair getLevel() const                               { return level; }

private:
    void track (Pair signal)                            { level = level + (abs (signal) - level) * Pair (perStep); }

    static Pair ends (Pair x, double rail)
    {
        const auto r = x * Pair (1.0 / rail), r2 = r * r;
        return x / sqrt (sqrt (Pair (1.0) + r2 * r2));
    }

    static constexpr double unityOhms = 10.0e3 * 20.0e3 * 140.0e-6 / 2.0;       // times the average level: R1, R2 and the bias current inside
    static constexpr double lowest = 0.001;                                     // volts

    double seconds, perStep = 0.0;
    Pair level { 0.0 };
};
}
