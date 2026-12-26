#pragma once

#include "FourJacks.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Bassman 5F6-A, after Fender's drawing (docs/amps/fenda_baixista.md).

    Each half of V1 has a pair of jacks and a volume knob of its own, one of them bright. Both meet at V2, which drives the
    tone controls. Then come V3, the phase inverter, and two 5881. There is no master volume. Marshall's first amps are copies
    of this one. It is cut in front of V2, V3 and the power tubes.
*/
class FendaBaixistaCircuit
{
public:
    /** Where the guitar is. Channel 1 is the bright one. */
    using Input = FourJacks::Input;

    struct Controls
    {
        double bright, normal, treble, bass, middle, presence;              // 0 to 1
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (45.0);

    FendaBaixistaCircuit();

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
    void forAll (Function&& f)                          { f (first); f (second); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, early };                // power tubes, their screens, V3, V1 and V2

    void draw();
    void turn (const Controls&);
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    circuit::MultiSection<7, 4, 1, Triode, Triode, circuit::TriodeGrid> first;      // V1, up to the grid of V2
    circuit::MultiSection<5, 5, 3, Triode, Triode, circuit::TriodeGrid> second;     // V2, tone controls
    circuit::LongTail<5> inverter;                                                  // V3
    circuit::OutputStage output;                                                    // both 5881
    circuit::Supply<4> supply;

    FourJacks jacks;
    int brightTop = 0, brightBottom = 0, normalTop = 0, normalBottom = 0, trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleTop = 0, middleBottom = 0,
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
