#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of an Ampeg SVT with 6550 tubes, after the maker's service manual of May 1977 (docs/amps/amparo_svt.md).

    Channel 1: a tube, a cathode follower, a switch for the bass, the volume knob, a tube, tone controls, and an amplifier of three
    tubes around a coil for the midrange. Channel 2: a tube, the volume knob, a tube and tone controls. Both meet at a cathode
    follower. Two diodes keep it from driving the power amp much further than it can go. The power amp has a tube, one that splits
    the signal in two, and for each half a driver, a cathode follower and three 6550.
*/
class AmparoSVTCircuit
{
public:
    /** The last one: a guitar in the bright jack of channel 1, and a cable from its normal jack to that of channel 2. */
    enum Input { bright1, normal1, bright2, normal2, both };

    struct Channel
    {
        double volume, treble, bass;                    // 0 to 1
        bool ultraHigh;
        int bassSwitch;                                 // -1: cut, 0: off, 1: Ultra Low. Channel 2 only has the last two
    };

    struct Controls
    {
        Channel one, two;
        double middle;
        int range;                                      // of the midrange knob: 0 to 2 for 220, 800 and 3000 Hz
        int input;
        const circuit::SpeakerLoad* speaker;            // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (300.0);

    AmparoSVTCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the bass in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 6> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)
    {
        f (firstOne); f (toneOne); f (middleOne); f (firstTwo); f (mixer); f (splitter); f (sides[0]); f (sides[1]); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    struct Tube { Pair cathode, plate; };

    enum HighSupplies : size_t { anodes, between, early, preamp };      // power tubes, only a filter, first tubes of the power amp, preamp
    enum LowSupplies : size_t { screens, drivers };                     // screens and followers, drivers

    struct Pot { int upper = 0, lower = 0; };
    struct Tone { Pot bass, treble; };
    struct Jacks { int normal = 0, bright = 0, ground = 0; };

    /** What moves when a cable or a switch does. Contacts and the coil move by ratios, the rest in even steps. */
    enum Contact : size_t { brightJack1, brightJack2, through1, low1, high1, low2, high2, henries, wire, farads, coilToGround, numContacts };
    enum Way : size_t { toOne, normalSiemens1, groundSiemens1, toTwo, oneToTwo, normalSiemens2, groundSiemens2, numWays };

    void draw();
    static Tone drawTone (circuit::Netlist&, int from, int wiper);
    static Jacks drawJacks (circuit::Netlist&, int in, int grid);
    void turn (const Controls&);
    void setKnobs (const Controls&);
    void setSwitches();
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getHighDraws() const;
    circuit::Supply<2>::Volts getLowDraws() const;

    circuit::MultiSection<8, 4, 2, Triode, Triode, TriodeGrid> firstOne;            // channel 1: V1, the bass switch, volume
    circuit::MultiSection<7, 5, 3, Triode, TriodeGrid> toneOne;                     // half of V3, tone controls
    circuit::MultiSection<7, 3, 4, Triode, Triode, Triode> middleOne;               // the other half, V4, the midrange knob
    circuit::MultiSection<7, 4, 1, Triode, TriodeGrid> firstTwo;                    // channel 2: half of V2, volume
    circuit::MultiSection<9, 5, 4, Triode, Triode, circuit::DiodePair, TriodeGrid> mixer;       // its other half with tone controls, V5
    circuit::MultiSection<8, 5, 4, Triode, Triode, TriodeGrid, TriodeGrid> splitter;            // V1 of the power amp
    std::array<circuit::MultiSection<3, 4, 2, Triode, Triode, circuit::PentodeGrids>, 2> sides; // half of V2, half of V3
    circuit::OutputStage output;                                                                // V4 to V9
    circuit::Supply<4> high;
    circuit::Supply<2> low;

    Jacks jacks1, jacks2;
    Pot volume1, volume2, middle;
    Tone tone1, tone2;
    std::array<int, 2> flat1 {}, scoop1 {}, scoop2 {};                              // contacts of the bass switches
    int bright1Contact = 0, bright2Contact = 0, coil = 0, coilWire = 0, coilCapacitor = 0, coilEnd = 0;

    circuit::Glides<numContacts> contacts;
    circuit::Glides<numWays, true> ways;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v3a, v3b, v2b, v1;
        Pair junction, mixed;                                                       // what the leak of V3b and the output of channel 1 lead to
        std::array<Pair, 2> drivers;                                                // their cathodes
        Pair feedback;                                                              // what comes back from the speaker
        std::array<Pair, 2> cathodes;                                               // of the power tubes, above their 1 ohm
        circuit::StrongFeedback::State speaker {};
    };

    Memory memory, resting;
};
}
