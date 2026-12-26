#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Mesa/Boogie Dual Rectifier Solo Head with two channels, 100 watts, after the drawing of May 1993
    (docs/amps/banco_duplo.md).

    V1A, Gain, V2A, V2B and V3 follow one another, then come tone controls, Master, the phase inverter V5 and four 6L6GC. Each
    channel has its own knobs and a few parts of its own at the same places, so only the one in use is calculated. Light dependent
    resistors swap them. The supply has two rectifier tubes or silicon diodes. The effects loop is bypassed.
    It is cut in front of V2A, V2B, V3A, V5 and the power tubes. Part names are those of the drawing.
*/
class BancoDuploCircuit
{
public:
    /** Normal: the orange channel is vintage and the red one modern. The other two make them the same. */
    enum Style { normal, orangeToModern, redToVintage };

    /** The knobs of one channel, from 0 to 1. */
    struct Channel { double gain, treble, mid, bass, presence, master; };

    struct Controls
    {
        Channel orange, red;
        bool useRed;
        bool clean;                                     // the orange channel
        Style style;
        bool silicon;                                   // diodes instead of the two rectifier tubes
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    BancoDuploCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the five supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (first); f (second); f (third); f (tone); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void aim (const Controls&);
    void turn();
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4;       // A to E on the drawing

    /** What the light dependent resistors change, in ohms and farads. */
    enum Part { cathodeOhms, padOhms, trebleFarads, rolloffOhms, bypassOhms, feedbackOhms, switchedParts };

    circuit::MultiSection<7, 4, 1, Triode, TriodeGrid> first;           // V1A and Gain
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> second;          // V2A
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> third;           // V2B
    circuit::MultiSection<9, 5, 3, Triode, Triode, TriodeGrid> tone;    // V3, tone controls, Master
    circuit::LongTail<8> inverter;                                      // V5
    circuit::OutputStage output;                                        // V6 to V9
    circuit::Supply<5> supply;

    std::array<int, 3> cathodes {};                                     // V1A, V2A, V3A
    int pad = 0, gainTop = 0, gainBottom = 0;
    int trebleCapacitor = 0, trebleTop = 0, trebleBottom = 0, bassOhms = 0, midTop = 0, midBottom = 0, rolloff = 0, bypass = 0, masterTop = 0, masterBottom = 0;
    int feedback = 0, presence = 0;

    Controls wanted {};
    circuit::Glides<switchedParts> parts;
    circuit::Glides<1, true> red;                                       // 0: the knobs of the orange channel, 1: those of the red one
    const circuit::SpeakerLoad* speaker = nullptr;

    /** Volts at a cathode and a plate, as the section in front sees them. */
    struct Tube { Pair cathode, plate; };

    /** What the sections know of each other, one step late. */
    struct Memory { Tube v2a, v2b, v3a, v5; Pair tail, feedback; circuit::StrongFeedback::State speaker {}; };
    Memory memory {}, resting {};
};
}
