#pragma once

#include "TopBoostPower.h"

namespace barulheira::dsp
{
/** The circuit of a Vox AC30/6 with Top Boost, 30 watts, after the factory drawings OS/065 and OS/010 (docs/amps/voz_30.md).

    Two channels: Normal is a tube and a volume knob. Top Boost has a second tube, a cathode follower and tone controls.
    Behind the point where they meet everything is shared, see TopBoostPower. The Vibrato channel is left out.
*/
class Voz30Circuit
{
public:
    enum Channel { normal, both, topBoost };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double normalVolume, volume, treble, bass, cut;
        Channel channel;
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (30.0);

    Voz30Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    TopBoostPower::Rest getRest() const                 { return power.getRest(); }

    template <typename Function>
    void forAll (Function&& f)                          { f (first); power.forAll (f); }

private:
    using Pair = circuit::Pair;

    void change (const Controls&);
    static TopBoostPower::Knobs knobs (const Controls& c)   { return { c.treble, c.bass, c.cut, 1.0, false }; }
    TopBoostPower::Draws draws() const                  { return { first.portCurrent (1) + first.portCurrent (3), Pair (0.0) }; }

    circuit::MultiSection<7, 5, 2, circuit::Triode, circuit::Triode, circuit::TriodeGrid> first;
    TopBoostPower power;
    int normalJack = 0, normalMute = 0, boostJack = 0, boostMute = 0, normalTop = 0, normalBottom = 0, volumeTop = 0, volumeBottom = 0;
};
}
