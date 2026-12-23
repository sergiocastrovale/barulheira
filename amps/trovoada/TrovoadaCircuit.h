#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall JCM800 2203, 100 watts, after the factory drawings of 1988 (docs/amps/trovoada.md).

    Input jack - V1a - Preamp Volume - V1b - V2a - V2b - tone controls - Master - V3 (phase inverter) - four EL34 -
    output transformer - speaker, and from there back to the phase inverter through Presence. It is cut in front of
    V2a, V3 and the power tubes. Part names are those of the drawings.
*/
class TrovoadaCircuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double gain, master, bass, middle, treble, presence;
        bool low;                                       // plugged into the "Low" jack, which leaves out the first tube
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = 226.0;    // volts at the speaker: 100 watts into 16 ohms peak at a quarter of it, which leaves room for more

    TrovoadaCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: anode and screen supply, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { double anodes, screens, phaseInverter, preamp, amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (inverter); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;

    void draw();
    void change (const Controls&);
    void settle (double sampleRate, const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;      // supply: power tubes, their screens, V2 with V3, V1

    circuit::MultiSection<10, 4, 1, Triode, Triode, circuit::TriodeGrid> first;                         // V1
    circuit::MultiSection<5, 5, 3, Triode, Triode, circuit::TriodeGrid> second;                         // V2, tone controls
    circuit::MultiSection<5, 3, 5, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> inverter;  // V3
    circuit::OutputStage output;                                                                        // V4 to V7
    circuit::Supply<4> supply;

    int r5 = 0, highJack = 0, lowJack = 0, gainTop = 0, gainBottom = 0, bass = 0, midTop = 0, midBottom = 0, trebleTop = 0, trebleBottom = 0,
        masterTop = 0, masterBottom = 0, presence = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of V2 and V3 are those that NextGrid makes of them. */
    struct Memory
    {
        Pair v2Cathode, v2Plate, v3Cathode, v3Plate, v3Tail, feedback;
    };

    Memory now, resting;
};
}
