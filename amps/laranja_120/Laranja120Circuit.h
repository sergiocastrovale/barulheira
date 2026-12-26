#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of an Orange OR120 Graphic Mk II of 1974, after the maker's drawing of that January (docs/amps/laranja_120.md).

    One tube with both tone controls behind it, the gain knob, a second tube, the F.A.C. switch, and a phase inverter that has
    the same resistor above and below and a triode in front. That one gets the feedback, and H.F. Drive takes treble out of it.
    Then four EL34. It is cut in front of V1B, V2A and the power tubes.
*/
class Laranja120Circuit
{
public:
    enum Input { low, high };

    struct Controls
    {
        double bass, treble, drive, gain;               // 0 to 1
        int fac;                                        // 0 to 5, from full bass to none
        int input;
        const circuit::SpeakerLoad* speaker;            // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (120.0);

    Laranja120Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (inverter); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, early };            // power tubes, their screens, V2, V1
    static constexpr size_t positions = 6;                              // of the F.A.C.

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    circuit::MultiSection<9, 4, 1, Triode, circuit::TriodeGrid> first;              // V1A, tone controls, gain
    circuit::MultiSection<8, 4, 3, Triode, circuit::TriodeGrid> second;             // V1B and the F.A.C.
    circuit::MultiSection<7, 4, 4, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> inverter;        // V2
    circuit::OutputStage output;                                                    // V3 to V6
    circuit::Supply<4> supply;

    int fromJack = 0, toGround = 0, bassTop = 0, bassBottom = 0, trebleTop = 0, trebleBottom = 0, gainTop = 0, gainBottom = 0,
        driveTop = 0, driveBottom = 0;
    std::array<int, positions> taps {};
    circuit::Glides<2, true> jacks;                                                 // conductances
    circuit::Glides<positions, true> fac;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v1, v2;
        Pair g3, feedback;                                          // the grid of V2A, and what comes back from the speaker
        circuit::StrongFeedback::State speaker;
    };

    Memory memory, resting;
};
}
