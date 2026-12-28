#pragma once

#include "amps/shared/FourJacks.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 4140 "Club and Country", 100 watts, after the factory drawing of 30 April 1981
    (docs/amps/marechal_800_4140.md).

    Two channels, each with a tube, a volume knob, a second tube and tone controls right behind it. Channel 1 has a third tube
    and the springs. Both meet at V3b, which drives the phase inverter. Master are two pots on one shaft behind that, in front
    of four power tubes. There is no Presence, and much feedback.
    It is cut in front of V1b and V7a, V3a, V3b, V6 and the power tubes. Part names are those of the drawing.
*/
class Marechal4140Circuit
{
public:
    /** Where the guitar is. */
    using Input = FourJacks::Input;

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume1, treble1, middle1, bass1, reverb;
        bool bright, boost;
        double master;
        double volume2, treble2, middle2, bass2;
        int input;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Marechal4140Circuit();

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
        forAllButReverb (f);
        reverb.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, early1, early2 };       // power tubes, their screens, V3 and V6, V1, V7

    template <typename Function>
    void forAllButReverb (Function&& f)
    {
        f (first); f (tone1); f (tone2); f (mixer); f (lift); f (inverter.section); f (output.section);
    }

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    circuit::MultiSection<8, 7, 2, Triode, Triode, TriodeGrid, TriodeGrid> first;       // V1a and V7b, up to the grids of V1b and V7a
    circuit::MultiSection<6, 4, 3, Triode, TriodeGrid> tone1;                            // V1b and its tone controls
    circuit::MultiSection<3, 3, 3, Triode> tone2;                                        // V7a and its tone controls
    circuit::MultiSection<3, 6, 4, Triode, TriodeGrid> mixer;                            // V3a, and where all meet
    circuit::MultiSection<2, 5, 3, Triode, TriodeGrid> lift;                             // V3b
    SpringReverb reverb;                                                                 // V2
    circuit::LongTail<6> inverter;                                                       // V6 and Master
    circuit::OutputStage output;                                                         // V4, V5, V8, V9
    circuit::Supply<5> supply;
    FourJacks jacks;

    struct Tone { int trebleTop, trebleBottom, bass, middle; };
    Tone knobs1 {}, knobs2 {};
    int boost = 0, bright = 0, top1 = 0, bottom1 = 0, top2 = 0, bottom2 = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the sections know of each other, one step late. The tubes as NextGrid makes them. */
    struct Memory
    {
        Tube v1b, v7a, v3a, v3b, v6;
        Pair tail, meeting, wet, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
};
}
