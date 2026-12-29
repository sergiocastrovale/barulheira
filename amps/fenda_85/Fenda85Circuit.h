#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/Photocell.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Eighty-Five, after the factory drawing of its sister Studio 85 (docs/amps/fenda_85.md).

    Op amps do all the work before the power amplifier. The overdrive cuts the wave with four diodes and a light, and the light
    shines on a photocell that turns the same stage down: the knob Limiter mixes the two. The power amplifier mostly hears the
    current through the speaker, so it plays louder where the speaker resists. The parts are cut where nothing flows back.
*/
class Fenda85Circuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, treble, middle, bass, reverb, gain, limiter, presence, driveVolume;
        bool overdrive, boost, second;              // boost: the switch Mid Boost. second: the guitar is in input 2
        const circuit::SpeakerLoad* speaker;        // no speaker: the one before
    };

    static constexpr double wantedRate = 192000.0;
    static const double fullScaleOutput;

    Fenda85Circuit();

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
        f (input); f (drive); f (limiter); f (shape); f (tone); f (power); f (toSprings); f (fromSprings);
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
    Pair overdrive (Pair);
    Pair playSprings (Pair);

    static constexpr int slowdown = 8;

    circuit::MultiSection<9, 1, 2, Limit> input;                                // U1A, Volume, and the filter before the overdrive
    circuit::MultiSection<3, 1, 1, Limit> drive;                                // U3A, Gain
    circuit::MultiSection<2, 1, 1, circuit::DiodePair, circuit::Load, Limit> limiter;                       // U3B, Limiter
    circuit::MultiSection<9, 1, 1, Limit> shape;                                // U4B, Presence, Volume of the overdrive
    circuit::MultiSection<7, 3, 2, circuit::DiodePair, Limit, Limit> tone;      // U1B, the tone controls, U2A
    circuit::MultiSection<7, 1, 2, circuit::DiodePair, Limit> power;            // U7, Q1, Q2, and the speaker
    circuit::MultiSection<3, 1, 1, Limit> toSprings;                            // U4A. At an eighth of the rate
    circuit::MultiSection<6, 1, 1, Limit> fromSprings;                          // U2B, Reverb. At an eighth of the rate
    SpringTank tank { SpringTank::medium };

    Pot volume, treble, gain, limit, presence, driveVolume, reverb;
    int source = 0, divider = 0, plain = 0, boosted = 0, clean = 0, dirty = 0, bass = 0, middle = 0;
    int coilOhms = 0, coilHenries = 0, lossOhms = 0, lossHenries = 0, coneOhms = 0, coneHenries = 0, coneFarads = 0;
    const circuit::SpeakerLoad* speaker = nullptr;
    circuit::Glides<5> glides;                                                  // ohms: input 2, Mid Boost off and on, the two channels
    bool plays = false;                                                         // the overdrive

    circuit::Photocell cell;
    int cellPhase = 0;

    Pair above { 0.0 }, below { 0.0 };              // volts of the two halves of the supply
    Pair drawnAbove { 0.0 }, drawnBelow { 0.0 };
    double seconds = 0.0;                           // between two moves of the supply
    int phase = 0;

    // The springs: collected input, the output now and its step to the next value.
    Pair collected { 0.0 }, sprung { 0.0 }, sprungStep { 0.0 };
    int springPhase = 0;

    double rate = 0.0;
};
}
