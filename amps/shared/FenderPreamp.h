#pragma once

#include "core/dsp/Springs.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The reverb in all of Fender's amps of that time. Only the tube behind the springs differs: what follows it, and its cathode. */
inline SpringReverb::Parts fenderReverb (double out, double cathode, double bypass)
{
    return { &circuit::TriodeType::twoEcc81(), 0.0, 500.0e-12, 1.0e6, 2.2e3, 0.0, 100.0e3, cathode, bypass, out, 0.0, 100.0e3, false, 470.0e3 };
}

/** The Vibrato channel of Fender's amps from 1963 to 1967, up to the grid of the tube where the reverb comes in:
    input - tube - tone controls - Volume - tube - and a resistor so large that the springs can keep up. */
class FenderPreamp
{
public:
    struct Parts
    {
        double middle;                              // ohms of the resistor below Bass. 0: it is a knob
        double bassFarads, middleFarads;
        double cathode2, cathode2Farads;            // of the second tube
        double mixLeak;                             // ohms from the grid of the third tube to ground. 0: none
        double mix;                                 // ohms in front of that grid
        SpringReverb::Parts reverb;
    };

    struct Knobs { double volume, treble, middle, bass, reverb; bool bright; };

    FenderPreamp (const Parts&, const circuit::NextGrid& mixTube);

    void change (const Knobs&);
    void refresh();
    void reset (const Knobs&);
    void setTolerance (double volts)                { first.tolerance = 0.25 * volts; second.tolerance = volts; }

    using Pair = circuit::Pair;

    /** Voltages of the third tube as NextGrid makes them, and of the supplies. */
    struct Surroundings { Pair mixCathode, mixPlate, supply, reverbSupply; };

    /** Goes one step closer to the resting voltages. Returns the grid of the third tube. */
    Pair settle (double sampleRate, const Surroundings&);
    /** Call once after settling. */
    void finish (double sampleRate, const Knobs&, const Surroundings&);

    Pair process (Pair in, const Surroundings&);

    /** From the supply, without and with what drives the springs. */
    Pair current() const                            { return first.portCurrent (1) + second.portCurrent (1) + reverb.recoveryCurrent(); }
    Pair reverbCurrent() const                      { return reverb.driverCurrent(); }

    template <typename Function>
    void forAll (Function&& f)                      { f (first); f (second); reverb.forAll (f); }

private:
    enum { mixGrid, cathode, plate, send };

    Parts parts;
    circuit::MultiSection<7, 4, 1, circuit::Triode, circuit::TriodeGrid> first;
    circuit::MultiSection<5, 5, 4, circuit::Triode, circuit::TriodeGrid> second;
    SpringReverb reverb;
    int trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, volumeTop = 0, volumeBottom = 0, bright = 0;

    struct Memory { Pair cathode { 1.5 }, plate { 240.0 }; };
    Memory now, resting;                            // of the second tube, as NextGrid makes them
    Pair grid { 0.0 }, restingSend { 0.0 };         // grid of the second tube, and what goes to the springs, at rest
    Pair wet { 0.0 };                               // what comes back from them
};
}
