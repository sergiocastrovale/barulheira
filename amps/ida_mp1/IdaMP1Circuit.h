#pragma once

#include "TwoNinety.h"

namespace barulheira::dsp
{
/** The circuit of an ADA MP-1 preamp in front of one side of a Mesa/Boogie 2:90 power amp, after ADA's own drawings of 1987
    (docs/amps/ida_mp1.md).

    An op amp with a limiter, four halves of an ECC83, an equalizer with four bands. OD1 and OD2 are optocouplers,
    the voicing is switched by transistors at the cathodes. Its third voicing, without tubes, and its chorus are left out.
*/
class IdaMP1Circuit
{
public:
    /** The knobs from 0 to 1, the bands of the equalizer in dB. */
    struct Controls
    {
        double od1, od2, master, bass, mid, treble, presence, output;
        bool clean;
        double powerPresence;                                       // a knob of the power amp
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = TwoNinety::fullScaleOutput;

    IdaMP1Circuit();

    /** Works out the resting voltages. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests. */
    TwoNinety::Rest getRest() const         { return power.getRest(); }

    template <typename Function>
    void forAll (Function&& f)              { f (input); f (front); f (back); f (equalizer); power.forAll (f); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void drawEqualizer();
    void change (const Controls&);
    void setVoice (double);
    void setTolerance (double);

    circuit::MultiSection<2, 1, 1, circuit::Zeners, circuit::OutputLimit> input;        // U4
    circuit::MultiSection<14, 5, 2, Triode, Triode, TriodeGrid> front;                  // V1, OD2
    circuit::MultiSection<7, 2, 3, Triode, Triode> back;                                // V2
    circuit::MultiSection<8, 3, 1, TriodeGrid> equalizer;
    TwoNinety power;

    int od1 = 0, od2 = 0, master = 0, outputTop = 0, outputBottom = 0, bypass1 = 0, bypass2 = 0, tight = 0;
    std::array<int, 4> boost {}, cut {};

    /** The transistors need a moment: 0 is the clean voicing, 1 the other one. */
    double voice = 0.0, wantedVoice = 0.0, voiceStep = 0.0;
    int untilVoice = 0;

    /** What the section in front of V2 has to know of it, one step late. */
    TwoNinety::Tube now {}, resting {};
};
}
