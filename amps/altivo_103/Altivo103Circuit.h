#pragma once

#include "FourJacks.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Hiwatt DR103 with four inputs, mid 1970s, after the drawings of hiwatt.org (docs/amps/altivo_103.md).

    The normal and the brilliant half of V1 have a volume knob each and meet at V2, which drives the tone controls. Then come
    the master volume, V3A, the phase inverter V4 and four EL34. V3B amplifies nothing: it holds the grids of V4 at a fixed
    voltage. It is cut in front of V2, V3A, V4 and the power tubes.
*/
class Altivo103Circuit
{
public:
    /** Where the guitar is. Channel 1 is Normal, 2 is Brill, and the upper jacks are the loud ones. */
    using Input = FourJacks::Input;

    struct Controls
    {
        double normal, brill, bass, treble, middle, presence, master;       // 0 to 1
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Altivo103Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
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
    void forAll (Function&& f)                          { f (first); f (second); f (third); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, middle, early };        // power tubes, their screens, V4, V2, V1 and V3

    void draw();
    void turn (const Controls&);
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    circuit::MultiSection<6, 4, 1, Triode, Triode, circuit::TriodeGrid> first;      // V1 and both volumes
    circuit::MultiSection<7, 4, 3, Triode, circuit::TriodeGrid> second;             // V2, tone controls, master volume
    circuit::MultiSection<3, 4, 4, Triode, Triode, circuit::TriodeGrid> third;      // V3
    circuit::LongTail<6, 5> inverter;                                               // V4
    circuit::OutputStage output;                                                    // V5 to V8
    circuit::Supply<5> supply;

    FourJacks jacks;
    int normalTop = 0, normalBottom = 0, brillTop = 0, brillBottom = 0, trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleOhms = 0,
        masterTop = 0, masterBottom = 0, presenceDrive = 0, presenceFeedback = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v2, v3, v4;
        Pair feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory memory, resting;
};
}
