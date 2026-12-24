#pragma once

#include "core/dsp/BucketBrigade.h"
#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Roland JC-120, after the service notes of 1982 (docs/amps/orlando_jc_120.md).

    Two channels with field effect transistors, and two power amplifiers with a speaker each. The left speaker always gets the
    direct sound. With the chorus on, the right one gets only the delayed sound of the effect channel, and the air mixes both.
    The parts are cut where nothing flows back, so they need no knowledge of each other. Part names are those of the drawing.
*/
class OrlandoJC120Circuit
{
public:
    enum Effect { vibrato, off, chorus };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double normalVolume, normalTreble, normalMiddle, normalBass;
        double volume, treble, middle, bass, distortion, reverb, speed, depth;
        bool effectChannel, normalBright, bright, low;
        int effect;
        bool oneSide;               // one microphone hears both speakers, because the amp plays on one side only
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr bool neverRests = true;            // for the chorus and the vibrato
    static const double fullScaleOutput;

    OrlandoJC120Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the two speakers out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: two voltages that the service notes give, at the source of Q2 and the collector of Q15 of the effect channel. */
    std::array<double, 2> getRest() const                           { return rest; }

    /** For tests: how late the chorus is right now, in seconds. */
    double getDelay() const                                         { return samplesInChip * clockPeriod; }

    template <typename Function>
    void forAll (Function&& f)
    {
        f (normal); f (front); f (drive); f (lift); f (toSprings); f (fromSprings); f (toChip); f (fromChip); f (left); f (right);
    }

private:
    using Pair = circuit::Pair;
    using Jfet = circuit::WholeJfet;
    using Limit = circuit::OutputLimit;

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();
    Pair getDraw() const;
    Pair playSprings (Pair volts);
    void moveClock (Pair speaker);

    static constexpr int samplesInChip = 512, slowdown = 4;

    circuit::MultiSection<12, 1, 1, Jfet, Jfet> normal;                             // normal channel: Q1, tone controls, Q3
    circuit::MultiSection<8, 1, 1, Jfet> front;                                     // effect channel: Q1, tone controls, Q2
    circuit::MultiSection<13, 2, 2, Jfet, circuit::DiodePair, Jfet> drive;          // distortion Q3, Volume, Q5
    circuit::MultiSection<3, 2, 1, Jfet, circuit::Bjt> lift;                        // Q16, Q15
    circuit::MultiSection<5, 1, 1, Limit> toSprings;                                // IC1, Q7, Q8. At a quarter of the rate
    circuit::MultiSection<5, 1, 1, Limit> fromSprings;                              // IC1. At a quarter of the rate
    circuit::MultiSection<5, 1, 1, Limit> toChip;                                   // IC2
    circuit::MultiSection<7, 1, 1, Limit> fromChip;                                 // IC3 out, Q23, IC2
    circuit::MultiSection<8, 3, 1, Limit> left;                                     // Q5 and the power amplifier of the first channel
    circuit::MultiSection<10, 4, 1, Limit> right;                                   // Q6 and that of the second
    circuit::Supply<1> small;                                                       // 12.6 volts for Q5, Q15 and Q16
    SpringTank tank;
    circuit::BucketBrigade chip { samplesInChip, 0.05 };                            // MN3007

    struct Pot { int top = 0, bottom = 0; };
    Pot normalTreble, normalVolume, treble, volume, reverb;
    int normalBass = 0, normalMiddle = 0, bass = 0, middle = 0, distortion = 0;
    double speed = 0.5, depth = 0.5;
    int effect = off;
    bool oneSide = false;

    enum Switched { normalShare, effectShare, normalBright, bright, distorted, direct, delayed, switchedParts };
    circuit::Glides<switchedParts> glides;
    std::array<int, switchedParts> part {};

    std::array<double, 2> rest {};
    double rate = 0.0;

    // The springs: collected input, the output now and its step to the next value.
    Pair collected { 0.0 }, sprung { 0.0 }, sprungStep { 0.0 };
    int springPhase = 0;

    // The low frequency oscillator, IC5. Volts from the middle of its supply.
    int untilClock = 0;
    double triangle = 0.0, atTrigger = 0.0, control = 0.0, heard = 0.0, loudest = 0.0, clockPeriod = 1.0;
    bool rising = true;
};
}
