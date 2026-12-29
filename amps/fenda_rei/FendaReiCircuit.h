#pragma once

#include "FendaReiSprings.h"
#include "amps/shared/Tremolo.h"
#include "core/dsp/Glides.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Vibro-King, after Fender's drawing 041253, revision F (docs/amps/fenda_rei.md).

    The guitar meets the springs in front of everything else, as with the separate reverb units of the sixties. Behind them two
    triodes with the Fat switch and Volume, one that drives the tone controls, the tremolo, a phase inverter without any
    feedback from the speaker, and two 6L6GC. It is cut in front of every tube but the first.
*/
class FendaReiCircuit
{
public:
    enum Input { full, half };                                              // jack 1 and jack 2

    struct Controls
    {
        double dwell, mix, tone, volume, treble, bass, middle, speed, intensity;        // 0 to 1
        bool fat;
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr bool neverRests = true;                                // for the tremolo
    static constexpr double fullScaleOutput = circuit::fullScaleFor (60.0);

    FendaReiCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (third); f (inverter.section); f (output.section); springs.forAll (f); }

private:
    using Pair = circuit::Pair;

    enum Supplies : size_t { anodes, screens, between, early };             // B+, Z, the capacitor behind it, X
    enum FirstOutputs : size_t { mixed, followerSupply };
    enum StageOutputs : size_t { nextGrid, cathode, plate };

    using First = circuit::MultiSection<6, 5, 2, circuit::Triode, circuit::TriodeGrid>;                             // V1a and Mix, up to the grid of V4a
    using Second = circuit::MultiSection<4, 4, 3, circuit::Triode, circuit::TriodeGrid>;                            // V4a with Fat and Volume, up to that of V4b
    using Third = circuit::MultiSection<6, 5, 3, circuit::Triode, circuit::Load, circuit::TriodeGrid>;              // V4b, tone controls and tremolo, up to that of V5

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    FendaReiSprings::Volts voltsOfSprings() const;
    void finishDraws (const First::Outputs&, const Second::Outputs&, const Third::Outputs&, const typename circuit::LongTail<4>::Section::Outputs&);

    First first;
    Second second;
    Third third;
    circuit::LongTail<4> inverter;
    circuit::OutputStage output;
    circuit::Supply<4> supply;
    FendaReiSprings springs;
    OpticalTremolo tremolo;
    circuit::Glides<1, true> jack;                                          // how much of the guitar comes in

    int mixTop = 0, mixBottom = 0, gang = 0, toneTop = 0, toneBottom = 0, fat = 0, volumeTop = 0, volumeBottom = 0;
    int trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, intensityTop = 0, intensityBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    struct Tube { Pair cathode, plate; };
    struct Memory { Tube v4a, v4b, v5; Pair tail; };                        // what one step hands over to the next one, as NextGrid makes it
    Memory now, resting;
    circuit::Supply<4>::Volts draws, restingDraws;
};
}
