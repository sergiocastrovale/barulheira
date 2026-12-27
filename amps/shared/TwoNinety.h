#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** One side of a Mesa/Boogie 2:90 power amp after Mesa's own drawing: a tube, the phase inverter, four 6L6GC. Level is fully up.
    For the preamps in a rack, which have a supply of their own. */
class TwoNinety
{
public:
    static constexpr double fullScaleOutput = circuit::fullScaleFor (90.0);

    TwoNinety();

    /** Works out the resting voltages for the volts that the preamp leaves at the first grid. Slow. */
    void prepare (double sampleRate, circuit::Pair grid);
    void reset();

    /** Presence is the turn of the knob. A null speaker is the one it was built with. */
    void setControls (double presence, const circuit::SpeakerLoad*);

    /** Volts at the first grid in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair grid);

    /** Ends the section of the preamp in front of the first grid, whose volts it has to give out. */
    static void drawGrid (circuit::Netlist&, int grid, int cathode, int plate);
    static circuit::TriodeGrid gridDevice();

    /** What that section has to know of the first tube, one step late. */
    struct Tube { circuit::Pair cathode, plate; };
    const Tube& getFirstTube() const        { return now.v1; }

    /** For tests: the three supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 3> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)              { f (entry); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;

    void draw();
    void change (double presence, const circuit::SpeakerLoad*);
    void setTolerance (double signal, double power);
    circuit::Supply<3>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2;                  // A, B, C

    circuit::MultiSection<4, 5, 3, circuit::Triode, circuit::TriodeGrid> entry; // V1a
    circuit::LongTail<8> inverter;                                              // V3
    circuit::OutputStage output;
    circuit::Supply<3> supply;

    int presenceOhms = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    struct Memory
    {
        Tube v1, v3;
        Pair tail, feedback;
        circuit::StrongFeedback::State speaker;
    };
    Memory now {}, resting {};
};
}
