#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Gallien-Krueger 800RB with the boards of 1991, after its service manual (docs/amps/galego_800.md).

    Nothing but transistors and op amps: a preamp with four tone controls, a stage with a field effect transistor that growls when Boost
    drives it, a crossover, and one power amplifier each for the low and the high notes. The parts are cut where nothing flows back.
*/
class Galego800Circuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, treble, highMid, lowMid, bass, boost, frequency, highMaster, lowMaster;
        bool pad, lowCut, contour, highBoost, biamp;
    };

    static constexpr double wantedRate = 192000.0;
    static const double fullScaleOutput;

    Galego800Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the bass in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: drain to source of the field effect transistor, and the supplies of the power amplifiers. */
    std::array<double, 3> getRest() const                           { return rest; }

    template <typename Function>
    void forAll (Function&& f)
    {
        f (input); f (contour); f (highMid); f (lowMid); f (tone); f (boost); f (low.amp); f (high.amp);
    }

private:
    using Pair = circuit::Pair;
    using Limit = circuit::OutputLimit;

    struct Pot { int top = 0, bottom = 0; };

    /** A master, an op amp, then transistors that work like another one, on a supply that gives in under load. */
    struct Power
    {
        struct Values { double volts, ohms, farads, speaker, idle, dropAbove, ohmsAbove, dropBelow, ohmsBelow, mostAbove, amperesBelow; };

        explicit Power (const Values&);
        void prepare (double rate);
        void reset();
        void turn (double master);
        /** What stands before it: the transistor Q89, or an op amp of the crossover. */
        void setSource (double ohms, double leak);
        Pair process (Pair);

        circuit::MultiSection<8, 1, 1, Limit, Limit, circuit::Diode> amp;
        Values values;
        Pot master;
        std::array<int, 2> sources {}, leaks {};
        int load = 0;
        Pair above { 0.0 }, below { 0.0 };          // volts of the two halves of the supply
        Pair drawnAbove { 0.0 }, drawnBelow { 0.0 };
        Pair offset { 0.0 };                        // of the output at rest, some millivolts. Nobody hears them, but they would thump at the start
        double seconds = 0.0;                       // between two moves of the supply
        int phase = 0;

    private:
        void setLimits();
    };

    /** Q89 and the crossover. */
    struct Boost : circuit::MultiSection<6, 1, 2, circuit::Zeners, circuit::WholeJfet>
    {
        using MultiSection::MultiSection;
        /** Volts between the drain of Q89 and its source now. */
        double getDrain() const                         { return this->voltages[2].largest(); }
    };

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();

    circuit::MultiSection<6, 1, 1, Limit> input;                                // U1A
    circuit::MultiSection<9, 1, 1, Limit, Limit> contour;                       // Volume, U1B, U2A
    circuit::MultiSection<3, 1, 1, Limit> highMid;                              // U2B
    circuit::MultiSection<5, 1, 1, Limit> lowMid;                               // U3A
    circuit::MultiSection<3, 1, 1, Limit> tone;                                 // U3B
    Boost boost;                                                                // Q89, and the crossover: U6, U7
    Power low, high;

    Pot volume, treble, highMidPot, lowMidPot, bass, boostPot, frequencyOne, frequencyTwo;
    int pad = 0, lowCut = 0, highBoost = 0, straight = 0, contoured = 0;
    std::array<int, 2> whole {}, split {}, loads {};
    circuit::Glides<5> glides;                                                  // ohms of the switches
    double share = 0.0;                                                         // of the amplifier for the high notes in the output
    bool biamp = false, plays = false;
    std::array<double, 3> rest {};
    double rate = 0.0;
};
}
