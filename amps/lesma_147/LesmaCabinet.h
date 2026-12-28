#pragma once

#include "core/dsp/Pair.h"

#include <array>

namespace barulheira::dsp
{
/** What a Leslie 147 does behind its amplifier (docs/amps/lesma_147.md): a crossover at 800 Hz, a horn and a drum that turn, its walls, and
    the microphones in front of it.

    The horn is a source on a circle. So its way to a microphone gets longer and shorter, which bends the pitch, and its mouth
    points there or away, as measured for three ranges. A wall is another microphone, behind it. The drum only gets louder and
    softer. The two channels are the two microphones.
*/
class LesmaCabinet
{
public:
    struct Controls { bool fast, oneMicrophone; };

    LesmaCabinet();

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls& c)                { wanted = c; }

    /** Volts at the crossover in, and what the microphones hear out, as loud as that. */
    circuit::Pair process (circuit::Pair);

    /** For tests: turns per second of the horn and of the drum. */
    std::array<double, 2> getSpeeds() const             { return { horn.speed, drum.speed }; }

    /** And how many seconds the sound of the horn needs to the first microphone, on the straight way. Without what it always needs. */
    double getDelay() const                             { return (now[0][0].delay - 1.0) / rate; }

private:
    using Pair = circuit::Pair;

    /** Two poles and two zeros. */
    struct Filter
    {
        void set (std::array<double, 3> above, std::array<double, 3> below);      // of the analog one, for s, highest power first. Its frequency is 1 / rate
        forcedinline Pair process (Pair x)
        {
            const auto y = x * Pair (b[0]) + one;
            one = x * Pair (b[1]) - y * Pair (a[0]) + two;
            two = x * Pair (b[2]) - y * Pair (a[1]);
            return y;
        }
        void reset()                                    { one = two = Pair (0.0); }

        std::array<double, 3> b {};
        std::array<double, 2> a {};
        Pair one { 0.0 }, two { 0.0 };
    };

    /** A low-pass with one pole. */
    struct Smoother
    {
        forcedinline Pair process (Pair x)              { return state = state + (x - state) * Pair (share); }
        double share = 0.0;
        Pair state { 0.0 };
    };

    struct Rotor
    {
        double slow, fast, rise, fall;                  // turns per second, and seconds until it is there
        double speed = 0.0, turn = 0.0;                 // turn: 0 to 1
        void move (bool toFast, double seconds);
    };

    static constexpr size_t microphones = 2, ways = 4, ranges = 3, ofDrum = ranges, length = 4096;
    static constexpr int interval = 32;                 // steps between two looks at where everything is

    struct Way { double delay = 0.0; std::array<double, ranges> gain {}; };     // samples
    using Ways = std::array<std::array<Way, ways>, microphones>;

    void turnRotors (bool jump);

    double rate = 48000.0;
    Controls wanted {};

    std::array<Filter, 2> toDrum;
    std::array<Filter, 5> toHorn;                       // the last four are its response
    Filter crossover;
    Smoother lows, mids, omni;

    Rotor horn, drum;
    std::array<double, microphones> bearing {}, drumGain {}, drumStep {};
    Ways now {}, step {};
    std::array<std::array<std::array<double, microphones>, ranges + 1>, length> line {};
    size_t at = 0, drumDelay = 0;
    int untilLook = 0;
};
}
