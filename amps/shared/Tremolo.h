#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The slow oscillator in Fender's tremolo circuits: a triode that feeds itself through three capacitors. Speed is the
    resistor behind the first of them. States: .02, .01 and .01 microfarads, cathode. */
struct TremoloOscillator
{
    /** Returns the plate and what the grid of a following tube can be connected to. The input lifts the grid, to start the oscillation. */
    struct Nodes { int plate, second; };
    static Nodes draw (circuit::Netlist&, int supply, int start, double cathodeOhms, bool returnToCathode, int& speed, double firstFarads = 0.02e-6);

    /** Ohms of the 3 megohm reverse audio pot and the resistor behind it, for a knob from 0 to 1. */
    static double speedOhms (double knob)       { return 100.0e3 + 3.0e6 * circuit::audioTaper (1.0 - knob); }
};

/** Lights up at a certain voltage, and then keeps it. */
struct NeonLamp
{
    static constexpr size_t ports = 1;
    static constexpr double ohms = 2.0e3;
    double volts = 65.0;

    void evaluate (const circuit::Pair* v, circuit::Slopes<1>& s) const
    {
        using circuit::Pair;
        const auto beyond = max (v[0] - Pair (volts), Pair (0.0));
        s.current[0] = beyond * Pair (1.0 / ohms) + v[0] * Pair (1.0e-9);
        s.slope[0][0] = max (withSign (Pair (1.0 / ohms), v[0] - Pair (volts)), Pair (0.0)) + Pair (1.0e-9);
    }

    void limit (circuit::Pair*, const circuit::Pair*) const {}
};

/** The tremolo of the larger Fender amps from 1963 on. The oscillator lets a second tube light a neon lamp, and a light
    dependent resistor next to it takes away some of the signal. Neither lamp nor resistor have a data sheet, so their
    values are estimates. */
class OpticalTremolo
{
public:
    struct Parts
    {
        double lampCathode = 100.0e3;                               // ohms under the cathode of the tube that lights the lamp
        double firstFarads = 0.02e-6;                               // of the oscillator
        double (*speedOhms) (double knob) = &TremoloOscillator::speedOhms;
    };

    explicit OpticalTremolo (const Parts&);
    OpticalTremolo() : OpticalTremolo (Parts()) {}

    void prepare (double sampleRate, double speed, circuit::Pair supply);
    void reset();
    void setSpeed (double knob);

    /** True when the resistor has changed. Call once per sample. */
    bool process (circuit::Pair supply);

    /** Of the light dependent resistor. */
    double getSiemens() const                   { return siemens; }

    /** What flows through both tubes at rest, in amperes. That it moves with the oscillation is left out: with Intensity
        at zero the amp should be silent. */
    circuit::Pair current() const               { return amperes; }

private:
    using Pair = circuit::Pair;

    static constexpr int lampInterval = 8, slowdown = 64;

    circuit::MultiSection<5, 2, 1, circuit::Triode, circuit::Triode, NeonLamp> section;
    double (*speedOhms) (double);
    int speedResistor = 0, untilStep = 0, steps = 0;
    double siemens = 0.0, target = 0.0, rising = 0.0, falling = 0.0;
    Pair amperes { 0.0 };
};

/** The tremolo of the smaller ones: the same oscillator moves the bias of the power tubes. */
class BiasTremolo
{
public:
    BiasTremolo();

    void prepare (double sampleRate, double speed, double intensity, circuit::Pair supply);
    void reset();
    void setKnobs (double speed, double intensity);

    /** Volts to add to the bias. */
    circuit::Pair process (circuit::Pair supply);

    /** At rest, like that of OpticalTremolo. */
    circuit::Pair current() const               { return amperes; }

private:
    using Pair = circuit::Pair;
    static constexpr int slowdown = 64;

    void turn (double speed, double intensity);

    circuit::MultiSection<6, 2, 1, circuit::Triode> section;
    int speedResistor = 0, knobTop = 0, knobBottom = 0, untilStep = 0, steps = 0;
    Pair amperes { 0.0 }, now { 0.0 }, step { 0.0 };
};
}
