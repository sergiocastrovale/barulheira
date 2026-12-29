#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Randall RG100ES, after its factory drawing of 1985 (docs/amps/rendeiro_100.md).

    Two channels of three field effect transistors each, the second one with zener diodes behind them, then tone controls, a spring
    reverb, and a power amplifier that listens to the current through the speaker instead of the voltage across it. So the speaker
    is a part of the circuit: where its resistance rises, it gets louder. The parts are cut where hardly anything flows back.
*/
class Rendeiro100Circuit
{
public:
    enum Channel { green, red, both };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double gain1, master1, gain2, master2, treble, middle, bass, presence, reverb;
        int channel;
        bool boost;
        const circuit::SpeakerLoad* speaker;        // no speaker: the one before
    };

    static constexpr double wantedRate = 192000.0;
    static const double fullScaleOutput;

    Rendeiro100Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the second transistor of the green channel between drain and source, the gate of the one behind the tone controls, and the supply. */
    std::array<double, 3> getRest() const                           { return rest; }

    template <typename Function>
    void forAll (Function&& f)
    {
        f (greenGain); f (redGain); f (tone); f (line); f (power); f (toSprings); f (fromSprings);
    }

private:
    using Pair = circuit::Pair;
    using Limit = circuit::OutputLimit;
    using Fet = circuit::WholeJfet;

    struct Pot { int top = 0, bottom = 0; };

    struct GreenGain : circuit::MultiSection<9, 1, 1, Fet, Fet, Fet>
    {
        using MultiSection::MultiSection;
        /** Volts between the drain of Q2 and its source now. */
        double getDrain() const                                     { return this->voltages[3].largest(); }
    };

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();
    void connect (const circuit::SpeakerLoad&);
    void setLimits (Pair amperes);
    void feed (Pair amperes);
    Pair playSprings (Pair send);

    static constexpr int slowdown = 8;

    GreenGain greenGain;                                                        // Q1 to Q3
    circuit::MultiSection<11, 1, 1, Fet, Fet, Fet, circuit::DiodePair, circuit::DiodePair> redGain;     // Q5 to Q7, D3 to D6
    circuit::MultiSection<6, 2, 2> tone;                                        // the masters and the tone controls
    circuit::MultiSection<5, 2, 1, Fet> line;                                   // Q4, Presence
    circuit::MultiSection<8, 1, 2, Limit> power;                                // Q8 to Q16, and the speaker
    circuit::MultiSection<4, 1, 1, Limit> toSprings, fromSprings;               // at an eighth of the rate
    SpringTank tank { SpringTank::medium };

    Pot gain1, gain2, master1, master2, loads1, loads2, treble, middle, reverb;
    int bass = 0, presence = 0, greenShort = 0, redShort = 0, boost = 0;
    int coilOhms = 0, coilHenries = 0, lossOhms = 0, lossHenries = 0, coneOhms = 0, coneHenries = 0, coneFarads = 0;
    const circuit::SpeakerLoad* speaker = nullptr;
    circuit::Glides<3> glides;                                                  // ohms of the footswitch and of the switch at Treble

    Pair above { 0.0 }, below { 0.0 };              // volts of the two halves of the supply
    Pair drawnAbove { 0.0 }, drawnBelow { 0.0 };
    double seconds = 0.0;                           // between two moves of the supply
    int phase = 0;

    // The springs: collected input, the output now and its step to the next value.
    Pair collected { 0.0 }, sprung { 0.0 }, sprungStep { 0.0 };
    int springPhase = 0;

    std::array<double, 3> rest {};
    double rate = 0.0;
};
}
