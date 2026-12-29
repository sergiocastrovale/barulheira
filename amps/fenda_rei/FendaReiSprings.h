#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The reverb of a Fender Vibro-King, from the grid of the first tube to the capacitor behind the last one. A whole 6V6GT with a
    transformer of its own drives the springs, much harder than the small tube in other amps does.

    Runs at a quarter of the rate it is called with, like SpringReverb. */
class FendaReiSprings
{
public:
    using Pair = circuit::Pair;

    /** middle: the tap between both halves of the first filter, for the screen of the 6V6GT. */
    struct Volts { Pair early, screens, middle; };

    /** What the output seems to have in series: the last tube beside its resistor. */
    static constexpr double sourceOhms = 40.0e3;

    FendaReiSprings();

    /** Goes one step closer to the resting voltages. */
    void settle (double sampleRate, const Volts&, double dwell);
    /** Call once after settling. */
    void finish (double sampleRate);
    void reset();
    void setDwell (double);

    Pair process (Pair in, const Volts&);

    /** In amperes, from each supply. */
    Volts getDraws() const                          { return draws; }

    template <typename Function>
    void forAll (Function&& f)                      { f (driver); f (recovery); }

private:
    static constexpr int slowdown = 4;

    enum DriverOutputs : size_t { coil, plate, powerGrid, primary };
    using Driver = circuit::MultiSection<4, 4, 4, circuit::Triode, circuit::SignalPentode>;        // V1b, Dwell, V3 and its transformer
    using Recovery = circuit::MultiSection<3, 2, 2, circuit::Triode>;                              // V2a

    void turn (double dwell);
    void setTolerance (double driving, double small);
    Driver::Inputs toDriver (Pair in, const Volts&) const;
    void setScreen();
    void finishDriver (const Driver::Outputs&, Pair anodeSupply);

    Driver driver;
    Recovery recovery;
    SpringTank tank;
    circuit::CathodeBias bias;

    int dwellTop = 0, dwellBottom = 0, phase = 0;
    double seconds = 0.0;
    Pair collected { 0.0 }, now { 0.0 }, step { 0.0 }, screenAmperes { 0.0 }, screenNode { 220.0 }, tap { 232.0 }, restingScreenAmperes { 0.0 }, restingScreenNode { 0.0 }, restingTap { 0.0 };
    Volts draws {}, restingDraws {};
};
}
