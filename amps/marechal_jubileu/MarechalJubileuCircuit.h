#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 2555 "Silver Jubilee", 100 watts, after the factory drawings of 1987 and 1988
    (docs/amps/marechal_jubileu.md).

    One input, two tubes, then a relay: Lead cuts the signal with diodes and LEDs and has its own volume, Rhythm goes around
    them. V2a is where both meet, V2b drives the tone controls, and Output Master sits behind those, in front of the phase inverter.
    A switch joins the screens of the four power tubes to their anodes, for half the power.
    It is cut in front of V2a, V2b, V3 and the power tubes. Part names are those of the drawing.
*/
class MarechalJubileuCircuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double presence, bass, middle, treble, master, leadMaster, gain;
        bool lead, clip, low;                                       // the other channel is Rhythm, clip is only heard there
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    MarechalJubileuCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the five supply voltages, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (first); f (meeting); f (tone); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, second, early };        // power tubes, their screens, V3, V2, V1

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    /** What the screens hang on. */
    Pair screenSupply() const                   { return supply.volts[low ? anodes : screens]; }

    circuit::MultiSection<13, 5, 1, Triode, Triode, circuit::Diode, circuit::Diode, circuit::DiodePair, TriodeGrid> first;    // V1, the relay and all diodes
    circuit::MultiSection<3, 4, 4, Triode, TriodeGrid> meeting;     // V2a
    circuit::MultiSection<9, 5, 3, Triode, TriodeGrid> tone;        // V2b, tone controls and Output Master
    circuit::LongTail<5> inverter;                                  // V3
    circuit::TappedOutputStage output;                              // V4 to V7
    circuit::Supply<5> supply;

    int gainTop = 0, gainBottom = 0, leadTop = 0, leadBottom = 0, toLead = 0, toRhythm = 0, clip = 0;
    int trebleTop = 0, trebleBottom = 0, middleTop = 0, middleBottom = 0, bassTop = 0, bassBottom = 0, bassFoot = 0, masterTop = 0, masterBottom = 0;
    int presence = 0;
    bool low = false;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the sections know of each other, one step late. The tubes as NextGrid makes them. */
    struct Memory
    {
        Tube v2a, v2b, v3;
        Pair around, tail, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
};
}
