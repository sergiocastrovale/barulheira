#pragma once

#include "QuadChannel.h"
#include "TwoNinety.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Mesa/Boogie Quad Preamp in front of one side of a Mesa/Boogie 2:90 power amp, after Mesa's own drawings
    (docs/amps/banco_quadruplo.md).

    Two channels, each with a rhythm and a lead mode (QuadChannel). Behind them a tube that mixes them with the reverb, a cathode
    follower, the tube of the output. In the power amp a tube, the phase inverter, four 6L6GC.
    Only the channel that is on is calculated. Changing it takes a moment of silence.
*/
class BancoQuadruploCircuit
{
public:
    using Channel = QuadChannel::Controls;

    /** In the order of the lamps and the foot switch. */
    enum Mode { rhythm1, rhythm2, lead1, lead2 };

    struct Controls
    {
        std::array<Channel, 2> channels;
        int mode;
        double reverb, output, presence;                            // the last one is a knob of the power amp
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = TwoNinety::fullScaleOutput;

    BancoQuadruploCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests. */
    TwoNinety::Rest getRest() const         { return power.getRest(); }

    template <typename Function>
    void forAll (Function&& f)
    {
        channels[0].forAll (f); channels[1].forAll (f);
        f (join); f (mix); f (last); reverb.forAll (f); power.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    static size_t channelOf (int mode)      { return (size_t) (mode % 2); }
    static bool leadIn (int mode)           { return mode >= lead1; }

    void drawMixer();
    void turn();
    void refresh();
    void setTolerance (double);

    std::array<QuadChannel, 2> channels { QuadChannel (QuadChannel::first), QuadChannel (QuadChannel::second) };
    circuit::MultiSection<2, 4, 1, TriodeGrid> join;                            // in front of V14b
    circuit::MultiSection<4, 4, 3, Triode, Triode, TriodeGrid> mix;              // V14b and the follower V14a
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> last;                     // V22a, Output
    SpringReverb reverb;
    TwoNinety power;

    int channelOhms = 0, otherOhms = 0, wetOhms = 0, deepSwitch = 0, outputOhms = 0;

    Controls wanted {};
    size_t channel = 0;
    double mute = 1.0, muteStep = 0.0;
    int mutedFor = 0, mutePause = 0;

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v14, v22;
        Pair wet;
    };
    Memory now {}, resting {};
};
}
