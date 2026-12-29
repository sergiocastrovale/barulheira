#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Polytone Mini-Brute II, after the factory drawings of its preamp and of the power amplifier PA378B
    (docs/amps/politom_mini.md).

    Chips do all the work before the power amplifier: an input stage with a switch for dark or bright, three tone controls around
    a single op amp, and beside them a distortion with three diodes that only cut one half of the wave. The power amplifier hears a
    little of the current through the speaker as well as the voltage across it. The parts are cut where nothing flows back.
*/
class PolitomMiniCircuit
{
public:
    enum Voice { dark, normal, brite };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, bass, middle, treble, drive, gain, reverb;
        int voice;
        bool distortion, high;                      // high: the plug is in the jack Hi
        const circuit::SpeakerLoad* speaker;        // no speaker: the one before
    };

    static constexpr double wantedRate = 192000.0;
    static const double fullScaleOutput;

    PolitomMiniCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supply of the power amplifier, now. */
    double getSupply() const                                        { return above.largest(); }

    template <typename Function>
    void forAll (Function&& f)
    {
        f (tone); f (distortion); f (sum); f (power); f (toSprings); f (fromSprings);
    }

private:
    using Pair = circuit::Pair;
    using Limit = circuit::OutputLimit;

    struct Pot { int top = 0, bottom = 0; };

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();
    void connect (const circuit::SpeakerLoad&);
    void setLimits();
    void feed (Pair amperes);
    Pair playSprings (Pair clean, Pair dirty);

    static constexpr int slowdown = 8;

    circuit::MultiSection<14, 1, 2, Limit, Limit> tone;                         // U1, Volume
    circuit::MultiSection<7, 1, 1, Limit, circuit::Diode, Limit> distortion;    // U4, U5B, Gain
    circuit::MultiSection<5, 3, 1, Limit> sum;                                  // U3A
    circuit::MultiSection<7, 1, 2, Limit> power;                                // PA378B, and the speaker
    circuit::MultiSection<6, 2, 1, Limit, Limit> toSprings;                     // U3B, U2. At an eighth of the rate
    circuit::MultiSection<5, 1, 1, Limit> fromSprings;                          // U5A, Reverb. At an eighth of the rate
    SpringTank tank { SpringTank::medium };

    Pot volume, bass, middle, treble, gain, reverb;
    int drive = 0, input = 0, divider = 0, toDark = 0, toBrite = 0, clean = 0;
    std::array<int, 2> dirty {};
    int coilOhms = 0, coilHenries = 0, lossOhms = 0, lossHenries = 0, coneOhms = 0, coneHenries = 0, coneFarads = 0;
    const circuit::SpeakerLoad* speaker = nullptr;
    circuit::Glides<5> glides;                                                  // ohms: the divider of the jacks, Dark, Brite, and the photo resistors of the two ways
    bool plays = false;                                                         // the distortion

    Pair above { 0.0 }, below { 0.0 };              // volts of the two halves of the supply
    Pair drawnAbove { 0.0 }, drawnBelow { 0.0 };
    double seconds = 0.0;                           // between two moves of the supply
    int phase = 0;

    // The springs: collected input, the output now and its step to the next value.
    std::array<Pair, 2> collected { Pair (0.0), Pair (0.0) };
    Pair sprung { 0.0 }, sprungStep { 0.0 };
    int springPhase = 0;

    double rate = 0.0;
};
}
