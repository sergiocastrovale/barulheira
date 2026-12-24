#pragma once

#include "TopBoostPower.h"

namespace barulheira::dsp
{
/** The circuit of a Matchless DC-30, 30 watts, after a drawing traced from an amp (docs/amps/sem_igual_30.md).

    Two channels: the first is like the Top Boost channel of a Vox AC30. The second has a pentode, and a switch with six
    capacitors as its only tone control. They drive the two grids of the phase inverter, see TopBoostPower.
    The channel that is not in use sleeps.
*/
class SemIgual30Circuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, bass, treble, volume2;
        int tone;                                       // 0 to 5
        double cut, master;
        bool second, half;                              // the second channel; two power tubes instead of four
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (30.0);

    SemIgual30Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    TopBoostPower::Rest getRest() const                 { return power.getRest(); }

    /** For tests: volts at anode and screen of the pentode at rest. */
    std::array<double, 2> getPentode() const            { return { restingAnode.largest(), restingScreen.largest() }; }

    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (pentode); power.forAll (f); }

private:
    using Pair = circuit::Pair;

    /** Lets a channel in and out without a click, and tells when it has nothing left to say. */
    struct Door
    {
        double level = 0.0;
        int stillAwake = 0;

        bool isAwake() const                            { return stillAwake > 0; }
    };

    void change (const Controls&);
    static TopBoostPower::Knobs knobs (const Controls& c)   { return { c.treble, c.bass, c.cut, c.master, c.half }; }
    Pair processPentode (Pair in);
    void rest();                                                        // of the pentode
    void setScreen (Pair cathode);
    circuit::MultiSection<5, 6, 3, circuit::SignalPentode, circuit::TriodeGrid>::Inputs pentodeInputs (Pair in, Pair cathode) const;

    circuit::MultiSection<5, 4, 1, circuit::Triode, circuit::TriodeGrid> first;
    circuit::MultiSection<5, 6, 3, circuit::SignalPentode, circuit::TriodeGrid> pentode;
    TopBoostPower power;

    int volumeTop = 0, volumeBottom = 0, volume2Top = 0, volume2Bottom = 0, tone = 0;
    std::array<Door, 2> doors;
    size_t open = 0;
    double doorStep = 0.0, screenStep = 0.0;
    int awakeFor = 0, untilScreen = 0;
    Pair restingGrid { 0.0 }, restingGridB { 0.0 }, farPlate { 0.0 };   // of the second tube, of the inverter, and what NextGrid makes of its plate
    Pair screen { 80.0 }, restingScreen { 80.0 }, restingAnode { 0.0 }, restingCathode { 0.0 }, screenAmperes { 0.0 }, restingScreenAmperes { 0.0 };
};
}
