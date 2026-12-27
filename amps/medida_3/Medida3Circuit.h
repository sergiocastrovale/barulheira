#pragma once

#include "TwoNinety.h"

namespace barulheira::dsp
{
/** The circuit of the lead sound of a Custom Audio Electronics 3+ SE preamp in front of one side of a Mesa/Boogie 2:90 power amp
    (docs/amps/medida_3.md).

    Five halves of an ECC83: four gain stages, the second of them biased cold, and a cathode follower in front of the tone controls.
*/
class Medida3Circuit
{
public:
    /** The knobs from 0 to 1. */
    struct Controls
    {
        double gain, bass, middle, treble, master, powerPresence;   // the last one is a knob of the power amp
        bool bright;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = TwoNinety::fullScaleOutput;

    Medida3Circuit();

    /** Works out the resting voltages. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests. */
    TwoNinety::Rest getRest() const         { return power.getRest(); }

    template <typename Function>
    void forAll (Function&& f)              { f (front); f (centre); f (back); power.forAll (f); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void drawFront();
    void drawCentre();
    void drawBack();
    void change (const Controls&);
    void setTolerance (double);

    circuit::MultiSection<10, 4, 2, Triode, Triode> front;                  // the first two tubes
    circuit::MultiSection<4, 3, 3, Triode> centre;                          // the third
    circuit::MultiSection<7, 5, 2, Triode, Triode, TriodeGrid> back;        // the fourth, the cathode follower and the tone controls
    TwoNinety power;

    int gainTop = 0, gainBottom = 0, brightSwitch = 0;
    int trebleTop = 0, trebleBottom = 0, bass = 0, middleTop = 0, middleBottom = 0, masterTop = 0, masterBottom = 0;

    /** What each part has to know of the one behind it, one step late. */
    struct Behind { Pair grid3, plate3, grid4; };
    Behind now {}, resting {};
};
}
