#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 1959 Super Lead with the "3-in-1" modification of Jose Arredondo (docs/amps/marechal_tres.md).

    One more tube, V0, sits in front of a Super Lead, with a gain knob where one of the four jacks was. The guitar goes through
    it or straight to V1. A second switch joins both halves of V1. A master volume follows the tone controls. No diodes.
    The parts are those of Richard Baines' drawing of 2005; the master is ours. The amp is cut in front of V2, V3 and the power tubes.
*/
class MarechalTresCircuit
{
public:
    struct Controls
    {
        double gain, loudness1, loudness2, bass, middle, treble, presence, master;      // 0 to 1
        bool boost, jump;                                                   // V0 is in use, and both halves of V1 are
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    MarechalTresCircuit();

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, middle, early };        // power tubes, their screens, V3, V2, V1 and V0

    void draw();
    void turn (const Controls&);
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    circuit::MultiSection<11, 4, 1, Triode, Triode, Triode, circuit::TriodeGrid> first;     // V0 and V1, up to the grid of V2
    circuit::MultiSection<5, 5, 3, Triode, Triode, circuit::TriodeGrid> second;             // V2, tone controls, master
    circuit::LongTail<5> inverter;                                                          // V3
    circuit::OutputStage output;                                                            // V4 to V7
    circuit::Supply<5> supply;

    /** From the guitar to both grids of V1, from the gain knob to both, and from the second grid to ground. Conductances. */
    static constexpr size_t contacts = 5;
    void connect();
    circuit::Glides<contacts, true> routes;
    std::array<int, contacts> contact {};

    int gainTop = 0, gainBottom = 0, masterTop = 0, masterBottom = 0, upper1 = 0, lower1 = 0, upper2 = 0, lower2 = 0, trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleTop = 0, middleBottom = 0,
        presenceTop = 0, presenceBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v2, v3;
        Pair tail, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory memory, resting;
};
}
