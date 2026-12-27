#pragma once

#include "TwoNinety.h"

namespace barulheira::dsp
{
/** The circuit of an Engl E530 preamp in front of one side of a Mesa/Boogie 2:90 power amp, after Engl's own drawing
    (docs/amps/angulo_530.md).

    Four halves of an ECC83. Two relays choose the way through them, which gives four sounds:
    clean and crunch use the first tone controls and leave out the second tube, lead uses the other ones and leaves out
    the first ones. Crunch and high lead have the third tube.
*/
class Angulo530Circuit
{
public:
    enum Sound { clean, crunch, lowLead, highLead };

    /** The knobs from 0 to 1. */
    struct Controls
    {
        struct Channel { double gain, bass, middle, treble, volume; };
        Channel cleanChannel, leadChannel;
        double postTreble, output, powerPresence;                   // the last one is a knob of the power amp
        int sound;
        bool bright;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = TwoNinety::fullScaleOutput;

    Angulo530Circuit();

    /** Works out the resting voltages. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests. */
    TwoNinety::Rest getRest() const         { return power.getRest(); }

    template <typename Function>
    void forAll (Function&& f)              { f (front); f (back); power.forAll (f); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    /** Relays that glide: 1 is closed. */
    struct Relays { double lead, boost; };

    void drawFront();
    void drawBack();
    void change (const Controls&);
    void setRelays (Relays);
    void setTolerance (double);

    circuit::MultiSection<10, 4, 2, Triode, Triode> front;                              // V1
    circuit::MultiSection<10, 5, 3, Triode, Triode, circuit::Zeners, TriodeGrid> back;    // V2
    TwoNinety power;

    int cleanTop = 0, cleanBottom = 0, brightSwitch = 0, trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, leadTop = 0, leadBottom = 0;
    int cleanToGround = 0, leadToGround = 0, cleanPast = 0, leadPast = 0;
    int cleanStraight = 0, leadStraight = 0, throughTube = 0, toClean = 0, toLead = 0, fromClean = 0, fromLead = 0;
    int leadTrebleTop = 0, leadTrebleBottom = 0, leadBass = 0, leadMiddle = 0, postTreble = 0;
    int cleanVolume = 0, leadVolumeTop = 0, leadVolumeBottom = 0, outputTop = 0, outputBottom = 0;

    double cleanVolumeOhms = 0.0;

    Relays relays {}, wanted {};
    double relayStep = 0.0;
    int untilRelays = 0;

    /** A transistor silences the output while the relays move, and a little longer. */
    double loudness = 1.0, fadeStep = 0.0;
    int silentFor = 0, silence = 0;

    /** What the front has to know of the grids behind it, one step late. */
    struct Grids { Pair third, fourth; };
    Grids now {}, resting {};
};
}
