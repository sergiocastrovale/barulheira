#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Supro S6424, about 16 watts, after the maker's drawing (docs/amps/supremo_6424.md).

    Each half of V1 is a channel with its own volume and tone knob. They meet at the grid of V2, whose other half turns the
    signal around for two 6973 that share one resistor under their cathodes. There is no feedback from the speaker. The tremolo
    pushes the cathode of the second channel up and down. It is cut in front of V2 and at the grids of the power tubes.
*/
class Supremo6424Circuit
{
public:
    /** Where the guitar is. High is a jack with a small capacitor, for a thin sound. */
    enum Input { high1, low1, high2, low2 };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume1, tone1, volume2, tone2, speed, intensity;            // the tremolo belongs to the second channel
        int input;
        const circuit::SpeakerLoad* speaker;                                // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (16.0);
    static constexpr bool neverRests = true;                                // for the tremolo

    Supremo6424Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, the cathodes of the power tubes, and the current of one of their anodes in amperes, all at rest. */
    struct Rest { std::array<double, 3> supply; double cathodes, amperesPerTube; };
    Rest getRest() const;

    /** For tests: volts at the cathode that the tremolo moves. */
    double getTremoloVolts() const                      { return v1b.largest(); }

    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    enum Supplies : size_t { anodes, screens, early };
    enum Outputs : size_t { upper, lower, cathode, plate };

    /** The first half of V3, which is so slow that it runs at a fraction of the rate it is called with. */
    class Oscillator
    {
    public:
        Oscillator();

        void prepare (double sampleRate, Pair supply, Pair cathode, double speed, double intensity);
        void reset();
        void setKnobs (double speed, double intensity)  { turn (speed, intensity); section.refresh(); }

        /** Volts for the grid of the second half. */
        Pair process (Pair supply, Pair cathode);

        /** At rest. That it moves with the oscillation is left out: with Intensity at zero the amp should be silent. */
        Pair current() const                            { return restingCurrent; }

    private:
        static constexpr int slowdown = 64;

        void turn (double speed, double intensity);

        circuit::MultiSection<6, 3, 1, Triode, TriodeGrid> section;
        int speedOhms = 0, intensityOhms = 0, phase = 0, steps = 0;
        Pair now { 0.0 }, step { 0.0 }, restingVolts { 0.0 }, restingCurrent { 0.0 };
    };

    void draw();
    void turn (const Controls&);
    void plug (int input);
    void setTolerance (double signal, double power);
    circuit::Supply<3>::Volts getDraws() const;
    Pair cathodeCurrent() const;

    circuit::MultiSection<16, 5, 2, Triode, Triode, Triode, TriodeGrid> first;                              // V1, the second half of V3 and all knobs, up to the grid of V2
    circuit::MultiSection<5, 3, 4, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> second;    // V2, up to the grids of the power tubes
    circuit::OutputStage output;
    circuit::Supply<3> supply;
    circuit::CathodeBias bias;
    Oscillator tremolo;

    /** Of one channel: resistors from the guitar and from ground to both jacks, and the halves of both pots. */
    struct Parts { int high, low, lowGround, volumeTop, volumeBottom, toneTop, toneBottom; };
    std::array<Parts, 2> parts {};
    const circuit::SpeakerLoad* speaker = nullptr;

    int plugged = low2, wanted = low2;                  // the cable is pulled out and put in without a click
    double level = 1.0, levelStep = 0.0;

    struct Tube { Pair cathode, plate; };
    Tube v2Now, v2Resting;                              // what one step hands over to the next one, as NextGrid makes it
    Pair v1b { 2.2 }, v1bResting { 2.2 };
};
}
