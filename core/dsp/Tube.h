#pragma once

#include "Section.h"

/** Vacuum tubes for the circuit solver. */
namespace barulheira::dsp::circuit
{
/** The law that every tube current here follows: gain * (ln (1 + exp (sharpness * volts)) / sharpness) ^ exponent.

    Nothing below zero volts, a power law above, and a soft bend between the two. That takes four slow
    functions, so it is read from a table of cubic pieces instead. Beyond the table it goes on as a straight line.
*/
class TubeCurve
{
public:
    TubeCurve (double gain, double sharpness, double exponent, double lowestVolts, double highestVolts)
        : TubeCurve (lowestVolts, highestVolts, [&] (double volts)
          {
              const auto x = sharpness * volts;
              const auto soft = (x > 30.0 ? x : std::log1p (std::exp (x))) / sharpness, share = x > 30.0 ? 1.0 : 1.0 / (1.0 + std::exp (-x));
              const auto value = gain * std::pow (soft, exponent);
              return std::pair (value, exponent * value / soft * share);
          }) {}

    /** Any other smooth curve. The function takes volts and returns the value and its slope per volt. */
    template <typename Exact>
    TubeCurve (double lowestVolts, double highestVolts, Exact&& exact)
        : lowest (lowestVolts), perVolt ((double) pieces / (highestVolts - lowestVolts))
    {
        for (size_t i = 0; i < pieces; ++i)
        {
            const auto [a, slopeA] = exact (lowest + (double) i / perVolt);
            const auto [b, slopeB] = exact (lowest + (double) (i + 1) / perVolt);
            const auto da = slopeA / perVolt, db = slopeB / perVolt;
            piece[i] = { a, da, 3.0 * (b - a) - 2.0 * da - db, 2.0 * (a - b) + da + db };
        }
    }

    struct Point { Pair value, slope; };

    forcedinline Point operator() (Pair volts) const
    {
        const auto x = (volts - Pair (lowest)) * Pair (perVolt), inside = min (max (x, Pair (0.0)), Pair ((double) pieces - 1.0e-6));

        size_t left, right;
        const auto t = inside - inside.whole (left, right), t2 = t * t;

        Pair a, b, c, d;
        Pair::loadCrossed (piece[left].data(), piece[right].data(), a, b);
        Pair::loadCrossed (piece[left].data() + 2, piece[right].data() + 2, c, d);

        const auto slope = mulAdd (Pair (3.0) * d, t2, mulAdd (Pair (2.0) * c, t, b));
        return { mulAdd (slope, x - inside, mulAdd (mulAdd (d, t, c), t2, mulAdd (b, t, a))), slope * Pair (perVolt) };
    }

private:
    static constexpr size_t pieces = 1024;

    double lowest, perVolt;
    std::array<std::array<double, 4>, pieces> piece;
};

//==============================================================================
/** A kind of triode, after Dempwolf and Zoelzer, "A physically-motivated triode model for circuit simulations" (DAFx-11). */
struct TriodeType
{
    TubeCurve cathode, grid;
    double mu, gridLeak;                    // amplification factor; the grid current that is always there, in amperes

    /** ECC83 / 12AX7, a tube they measured. */
    static const TriodeType& ecc83()
    {
        static const TriodeType type { { 2.242e-3, 3.4, 1.26, -12.0, 20.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 103.2, 8.025e-8 };
        return type;
    }

    /** ECC81 / 12AT7, fitted to the curves in the Philips data sheet of January 1969. Those do not show the grid current,
        so that is the one of the ECC83. With two, both halves of the tube are in parallel. */
    static const TriodeType& ecc81()        { static const TriodeType type = ecc81 (1.0); return type; }
    static const TriodeType& twoEcc81()     { static const TriodeType type = ecc81 (2.0); return type; }

    /** Both halves of an ECC83 in parallel. */
    static const TriodeType& twoEcc83()
    {
        static const TriodeType type { { 2.0 * 2.242e-3, 3.4, 1.26, -12.0, 20.0 }, { 2.0 * 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 103.2, 2.0 * 8.025e-8 };
        return type;
    }

    /** 5751, a 12AX7 with less gain, fitted to the curves in General Electric's data sheet ETX-245A of 1952. Those do not show the
        grid current, so that is the one of the ECC83. With two, both halves of the tube are in parallel. */
    static const TriodeType& tube5751()     { static const TriodeType type = tube5751 (1.0); return type; }
    static const TriodeType& two5751()      { static const TriodeType type = tube5751 (2.0); return type; }

    /** 12AY7, with less than half the gain of a 12AX7, fitted to the curves in General Electric's data sheet of July 1963. Its grid
        current is that of the ECC83. */
    static const TriodeType& tube12AY7()
    {
        static const TriodeType type { { 1.544e-3, 1.902, 1.112, -15.0, 25.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 43.03, 8.025e-8 };
        return type;
    }

    /** 6SL7GT, fitted to the curves in General Electric's data sheet ET-T1450 of 1956, most of all to those below 2 mA. Its grid
        current is that of the ECC83. */
    static const TriodeType& tube6SL7()
    {
        static const TriodeType type { { 1.951e-3, 3.206, 0.8535, -12.0, 20.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 77.83, 8.025e-8 };
        return type;
    }

    /** Half of a 12AU7: the larger half of a 12DW7 (whose other half is a 12AX7), and a 6C4. Fitted to the curves in Tung-Sol's
        data sheet of the 12DW7, 1960, for what an Ampeg SVT asks of it. Its grid current is that of the ECC83. */
    static const TriodeType& tube12AU7()
    {
        static const TriodeType type { { 1.3238e-3, 0.7927, 1.2158, -40.0, 40.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 17.49, 8.025e-8 };
        return type;
    }

    /** Half of a 12BH7, fitted to the curves in Tung-Sol's data sheet of 1950. Its grid current is that of the ECC83. */
    static const TriodeType& tube12BH7()
    {
        static const TriodeType type { { 2.4159e-3, 0.6849, 1.1735, -60.0, 60.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 17.62, 8.025e-8 };
        return type;
    }

    /** Half of a 6CG7 or 6FQ7, fitted to the curves in General Electric's data sheet ET-T941B. Its grid current is that of the ECC83. */
    static const TriodeType& tube6CG7()
    {
        static const TriodeType type { { 1.292e-3, 0.663, 1.38, -60.0, 60.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 20.85, 8.025e-8 };
        return type;
    }

    /** The triode in a 6AN8, fitted to the curves in RCA's data sheet of 1961. Its grid current is that of the ECC83. */
    static const TriodeType& tube6AN8()
    {
        static const TriodeType type { { 1.697e-3, 0.8761, 1.38, -60.0, 60.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 19.13, 8.025e-8 };
        return type;
    }

private:
    static TriodeType tube5751 (double count)
    {
        return { { count * 2.17e-3, 2.329, 1.147, -12.0, 20.0 }, { count * 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 76.94, count * 8.025e-8 };
    }

    static TriodeType ecc81 (double count)
    {
        return { { count * 2.1e-3, 0.7384, 1.605, -30.0, 30.0 }, { count * 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 56.62, count * 8.025e-8 };
    }
};

/** Ports: grid to cathode, and plate to cathode. */
struct Triode
{
    static constexpr size_t ports = 2;

    explicit Triode (const TriodeType& t) : type (&t) {}

    forcedinline void evaluate (const Pair* v, Slopes<2>& s) const
    {
        const auto perPlateVolt = Pair (1.0 / type->mu);
        const auto all = type->cathode (v[0] + v[1] * perPlateVolt), grid = type->grid (v[0]);
        s.current[0] = grid.value + Pair (type->gridLeak);
        s.current[1] = all.value - s.current[0];
        s.slope[0][0] = grid.slope;
        s.slope[0][1] = Pair (0.0);
        s.slope[1][0] = all.slope - grid.slope;
        s.slope[1][1] = all.slope * perPlateVolt;
    }

    void limit (Pair*, const Pair*) const {}

    const TriodeType* type;
};

/** Only the grid of a triode, as the load of the stage before it. See NextGrid. */
struct TriodeGrid
{
    static constexpr size_t ports = 1;

    forcedinline void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto grid = type->grid (v[0] * Pair (share));
        s.current[0] = grid.value + Pair (type->gridLeak);
        s.slope[0][0] = grid.slope * Pair (share);
    }

    void limit (Pair*, const Pair*) const {}

    const TriodeType* type;
    double share;
};

/** What a stage has to know about the tube that it drives, when that tube belongs to the next section.

    Its cathode and its plate move along with its grid. Both are known from the last step only, and using them
    as they were would make the circuit oscillate. So most of the movement is predicted from the grid itself,
    and only the rest comes one step late.
*/
struct NextGrid
{
    double follow, gain;                    // expected movement of the cathode and, downwards, of the plate per volt at the grid

    TriodeGrid device (const TriodeType& type) const            { return { &type, 1.0 - follow }; }

    /** The node that the grid current flows to. The other end of the port. */
    Pair cathode (Pair grid, Pair actual) const                 { return (actual - grid * Pair (follow)) * Pair (1.0 / (1.0 - follow)); }

    /** The node at the far end of the capacitance between grid and plate, which has to be made larger. */
    Pair plate (Pair grid, Pair actual) const                   { return (actual + grid * Pair (gain)) * Pair (1.0 / (1.0 + gain)); }
    double capacitance (double farads) const                    { return farads * (1.0 + gain); }

    /** Belongs in series with that capacitance where the grid is driven through many ohms. While the next tube is cut off, the
        step of delay makes the capacitance a negative resistance, enough to ring on its own near the highest frequencies.
        This cancels it. A part of it is often enough, and changes the sound of the highest octave less. */
    double calmingOhms (double farads, double rate) const       { return 1.0 / (rate * capacitance (farads)); }
};

//==============================================================================
/** A kind of power pentode. The current that leaves the cathode follows the voltages of both grids and a little of
    the anode, and an anode at low voltage leaves more of it to the screen. Fitted to data sheets. */
struct PentodeType
{
    TubeCurve cathode, grid;
    double muScreen, muAnode;               // how much weaker than the control grid they act
    double share;                           // of the current that reaches the anode at most
    double kneePerDrive, knee;              // how fast the anode gets it, per volt: with much current, and always

    /** Philips data sheet of January 1969. Its grid current is not in there, so that part is an estimate. */
    static const PentodeType& el34()
    {
        static const PentodeType type { { 1.535e-3, 0.1324, 1.664, -80.0, 100.0 }, { 6.0e-4, 6.0, 1.5, -6.0, 40.0 }, 11.39, 155.2, 0.916, 2.123e-3, 0.01251 };
        return type;
    }

    /** General Electric data sheet ET-T1515A, 1959, with its grid current. */
    static const PentodeType& tube6L6GC()
    {
        static const PentodeType type { { 7.604e-4, 0.09882, 1.603, -100.0, 120.0 }, { 1.0e-3, 6.0, 1.1, -6.0, 40.0 }, 8.396, 310.1, 0.9384, 0.0, 0.03128 };
        return type;
    }

    /** 5881, a 6L6 in a smaller and stronger bulb. Tung-Sol data sheet of June 1962. Its grid current is that of the 6L6GC. */
    static const PentodeType& tube5881()
    {
        static const PentodeType type { { 6.439e-4, 0.1446, 1.638, -100.0, 120.0 }, { 1.0e-3, 6.0, 1.1, -6.0, 40.0 }, 8.159, 187.9, 0.9558, 0.0, 0.07899 };
        return type;
    }

    /** Tung-Sol data sheet of 1963. Its grid current is that of the 6L6GC. */
    static const PentodeType& tube6550()
    {
        static const PentodeType type { { 1.238e-3, 0.1418, 1.638, -120.0, 140.0 }, { 1.0e-3, 6.0, 1.1, -6.0, 40.0 }, 8.003, 265.8, 0.9422, 4.038e-3, 0.01262 };
        return type;
    }

    /** GEC data sheet, with its curves for screens on taps of the transformer. Its grid current is that of the 6L6GC. */
    static const PentodeType& kt88()
    {
        static const PentodeType type { { 8.247e-4, 0.3, 1.641, -120.0, 160.0 }, { 1.0e-3, 6.0, 1.1, -6.0, 40.0 }, 6.814, 101.9, 0.8934, 0.0, 0.04827 };
        return type;
    }

    /** General Electric data sheet ET-T914, 1955, with its grid current. */
    static const PentodeType& tube6V6GT()
    {
        static const PentodeType type { { 6.895e-4, 0.2118, 1.55, -80.0, 80.0 }, { 5.5e-4, 6.0, 1.1, -6.0, 40.0 }, 9.32, 206.3, 0.933, 5.484e-3, 0.01889 };
        return type;
    }

    /** Philips data sheet of January 1969. The grid current is an estimate. */
    static const PentodeType& el84()
    {
        static const PentodeType type { { 4.714e-3, 0.4986, 1.41, -50.0, 60.0 }, { 6.0e-4, 6.0, 1.5, -6.0, 40.0 }, 20.59, 399.0, 0.9331, 4.087e-3, 0.01714 };
        return type;
    }

    /** KT66 of GEC, fitted to the curves in the data sheet of The M-O Valve Company of April 1977. Its grid current is that of a 6L6GC. */
    static const PentodeType& kt66()
    {
        static const PentodeType type { { 7.868e-4, 0.1188, 1.646, -120.0, 140.0 }, { 1.0e-3, 6.0, 1.1, -6.0, 40.0 }, 8.209, 194.7, 0.946, 0.0, 0.05157 };
        return type;
    }

    /** 6973, a small power tube with nine pins, fitted to the curves in RCA's data sheet. The grid current is an estimate. */
    static const PentodeType& tube6973()
    {
        static const PentodeType type { { 2.456e-3, 0.1752, 1.286, -80.0, 80.0 }, { 6.0e-4, 6.0, 1.5, -6.0, 40.0 }, 10.78, 212.5, 0.9415, 0.01015, 0.02078 };
        return type;
    }

    /** The pentode in a 6AN8, for small currents: fitted to RCA's curves below 16 mA, and to the voltages that Sunn prints for one with
        1 mA. Its grid current is that of an ECC83. */
    static const PentodeType& tube6AN8()
    {
        static const PentodeType type { { 1.191e-3, 0.9623, 2.113, -30.0, 30.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 32.37, 493.3, 0.827, 1.0, 1.0 };
        return type;
    }

    /** Philips data sheets of 1956 and 1970. Its grid current is that of an ECC83. */
    static const PentodeType& ef86()
    {
        static const PentodeType type { { 1.84e-3, 2.168, 1.187, -15.0, 20.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 37.5, 3060.0, 0.8297, 1.0e-3, 0.1587 };
        return type;
    }
};

/** Any number of equal pentodes in parallel, with their cathodes at ground. Ports: anode and screen, both to ground.
    The section before knows the voltage of the control grid, so that is no port. */
struct Pentodes
{
    static constexpr size_t ports = 2;

    Pentodes (const PentodeType& t, double number) : type (&t), count (number) {}

    forcedinline void evaluate (const Pair* v, Slopes<2>& s) const
    {
        const auto zero = Pair (0.0), one = Pair (1.0);
        const auto perAnode = Pair (1.0 / type->muAnode), perScreen = Pair (1.0 / type->muScreen);
        const auto drive = grid + v[1] * perScreen + v[0] * perAnode;
        const auto all = type->cathode (drive);

        const auto anode = max (v[0], zero), slow = anode * Pair (type->knee * type->knee), fast = max (drive * Pair (type->kneePerDrive), zero);
        const auto open = anode * (fast + slow), below = one / (one + open), part = Pair (type->share) * open * below;
        const auto partPerOpen = Pair (type->share) * below * below, partPerDrive = partPerOpen * anode * Pair (type->kneePerDrive);

        // The transformer can push an anode far below zero. There it gets nothing, however far that is.
        const auto positive = max (withSign (one, v[0]), zero);

        const auto scale = Pair (count), perDrive = scale * (all.slope * part + all.value * partPerDrive);
        const auto current = scale * all.value, total = scale * all.slope;
        s.current[0] = current * part;
        s.current[1] = current - s.current[0];
        s.slope[0][0] = perDrive * perAnode + current * partPerOpen * (fast + slow + slow) * positive;
        s.slope[0][1] = perDrive * perScreen;
        s.slope[1][0] = total * perAnode - s.slope[0][0];
        s.slope[1][1] = total * perScreen - s.slope[0][1];

        s.current[0] = s.current[0] + min (v[0], zero) * diode;
        s.slope[0][0] = s.slope[0][0] + (one - positive) * diode;
    }

    /** At zero volts the current of the anode starts with a sharp bend. Steps across it can jump back and forth for ever, so they
        end there first. From the bend itself they may go either way. */
    void limit (Pair* next, const Pair* last) const
    {
        const auto one = Pair (1.0), near = Pair (1.0e-6), far = Pair (0.5e9);
        const auto lowest = (withSign (one, last[0] - near) - one) * far, highest = (withSign (one, last[0] + near) + one) * far;
        next[0] = min (max (next[0], lowest), highest);
    }

    const PentodeType* type;
    double count;
    Pair grid { 0.0 };
    Pair diode { 0.0 };                             // siemens of a diode from ground to the anode, which some amps have against voltage spikes
};

/** Two groups of power tubes on the same side of a transformer, each with a grid voltage of its own, as in Mesa's Simul-Class amps.
    The outer group can have its screens at the anodes, which makes triodes. Ports as for Pentodes. */
struct PentodeGroups : Pentodes
{
    PentodeGroups (const PentodeType& t, double number) : Pentodes (t, 0.5 * number), outer (t, 0.5 * number) {}

    forcedinline void evaluate (const Pair* v, Slopes<2>& s) const
    {
        Slopes<2> o;
        const auto part = Pair (triode ? 1.0 : 0.0);
        const std::array<Pair, 2> at { v[0], v[1] + (v[0] - v[1]) * part };
        Pentodes::evaluate (v, s);
        outer.evaluate (at.data(), o);

        // As triodes, the current of their screens flows at the anodes, and depends on nothing but the volts there.
        const auto rest = Pair (1.0) - part;
        s.current[0] = s.current[0] + o.current[0] + o.current[1] * part;
        s.current[1] = s.current[1] + o.current[1] * rest;
        s.slope[0][0] = s.slope[0][0] + o.slope[0][0] + (o.slope[0][1] + o.slope[1][0] + o.slope[1][1]) * part;
        s.slope[0][1] = s.slope[0][1] + o.slope[0][1] * rest;
        s.slope[1][0] = s.slope[1][0] + o.slope[1][0] * rest;
        s.slope[1][1] = s.slope[1][1] + o.slope[1][1] * rest;
    }

    Pentodes outer;                                 // the inner group is this one itself
    bool triode = false;
};

/** A single pentode with its control grid as a port as well. Ports: grid to cathode, and anode to cathode. The voltage of its screen
    is known from outside, because the capacitor there changes it slowly. */
struct SignalPentode
{
    static constexpr size_t ports = 2;

    explicit SignalPentode (const PentodeType& t) : type (&t) {}

    forcedinline void evaluate (const Pair* v, Slopes<2>& s) const
    {
        Pentodes pentode (*type, 1.0);
        pentode.grid = v[0];
        const std::array<Pair, 2> others { v[1], screen };
        Slopes<2> inside;
        pentode.evaluate (others.data(), inside);

        const auto first = type->grid (v[0]);
        s.current[0] = first.value;
        s.slope[0][0] = first.slope;
        s.slope[0][1] = Pair (0.0);
        s.current[1] = inside.current[0];
        s.slope[1][0] = inside.slope[0][1] * Pair (type->muScreen);     // both grids act in the same way
        s.slope[1][1] = inside.slope[0][0];
    }

    void limit (Pair* next, const Pair* last) const         { Pentodes (*type, 1.0).limit (next + 1, last + 1); }

    /** What flows into the screen. */
    Pair screenCurrent (Pair grid, Pair anode) const
    {
        Pentodes pentode (*type, 1.0);
        pentode.grid = grid;
        const std::array<Pair, 2> others { anode, screen };
        Slopes<2> inside;
        pentode.evaluate (others.data(), inside);
        return inside.current[1];
    }

    const PentodeType* type;
    Pair screen { 100.0 };                          // volts above the cathode
};

/** The control grids of those pentodes, as the load of the stage before. Port: grid to cathode. */
struct PentodeGrids
{
    static constexpr size_t ports = 1;

    forcedinline void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto grid = type->grid (v[0]);
        s.current[0] = grid.value * Pair (count);
        s.slope[0][0] = grid.slope * Pair (count);
    }

    void limit (Pair*, const Pair*) const {}

    const PentodeType* type;
    double count;
};
}
