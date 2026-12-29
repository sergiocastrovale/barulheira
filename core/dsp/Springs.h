#pragma once

#include "Ring.h"
#include "Tube.h"

namespace barulheira::dsp
{
/** Four channels of first-order allpass filters in a row, which delay high notes more than low ones, as a steel spring does. */
template <int sections>
struct Dispersion
{
    std::array<std::array<float, 4>, (size_t) sections + 1> memory {};

    void reset()                                    { memory = {}; }

    void process (std::array<float, 4>& x, float a)
    {
        for (int s = 0; s < sections; ++s)
        {
            auto& before = memory[(size_t) s];
            const auto& after = memory[(size_t) s + 1];     // the last output of this section, still old

            for (size_t i = 0; i < 4; ++i)
            {
                const auto y = a * (x[i] - after[i]) + before[i];
                before[i] = x[i];
                x[i] = y;
            }
        }

        memory[sections] = x;
    }
};

/** The spring reverb tank of an amp: two springs between two coils, for two independent signals.

    A model of what is known about an Accutronics 4AB3C1B, docs/amps/README.md, and about shorter ones. Runs at a fraction of the
    sample rate, because these springs carry nothing above 4 kHz.
*/
class SpringTank
{
public:
    using Pair = circuit::Pair;

    struct Type
    {
        std::array<double, 2> seconds;              // one way through each spring
        double decay;                               // seconds until 60 dB less, without the losses of the lowest and highest notes
        double voltsPerAmpere;                      // of a steady tone between 150 Hz and 4.5 kHz, on average
    };

    /** Accutronics 4AB3C1B: 17 inches, "long". With the losses its decay is about 3 seconds in the middle, and "long" is 2.75 to 4. */
    static constexpr Type large { { 0.0333, 0.0411 }, 4.4, 0.155 };
    /** The same tank with the shorter decay that Accutronics calls "medium", 1.75 to 3 seconds. */
    static constexpr Type medium { { 0.0333, 0.0411 }, 2.8, 0.155 };

    explicit SpringTank (const Type& t = large) : type (t) {}

    void prepare (double sampleRate);
    void reset();

    /** Amperes through the first coil in, volts of the second one out. */
    Pair process (Pair amperes);

private:
    using Lanes = std::array<float, 4>;             // two springs of the first signal, two of the second

    /** Lowpass of the eighth order. */
    struct Smoother
    {
        struct Stage { Pair b0, b1, b2, a1, a2, x { 0.0 }, y { 0.0 }; };
        std::array<Stage, 4> stages;

        void prepare (double hertz, double sampleRate);
        void reset();
        Pair process (Pair);
    };

    std::array<float, 2> springs (float first, float second);

    Type type;
    Smoother down, up;
    int ratio = 5, phase = 0;
    Dispersion<50> wayIn;
    Dispersion<100> roundTrip;
    std::array<Ring, 4> firstTrip, trip;
    std::array<float, 2> firstLength {}, tripLength {}, tripGain {};
    Lanes lowState {}, highState {};
    float lowPole = 0.0f;
};

//==============================================================================
/** All that hangs between the send and the return of an amp's spring reverb: the tube and the transformer that drive the
    tank, the tank, the tube that lifts its small voltage up again, and the knob.

    Runs at a quarter of the rate it is called with. The springs carry only low frequencies, so that is enough.
*/
class SpringReverb
{
public:
    using Pair = circuit::Pair;

    struct Parts
    {
        const circuit::TriodeType* driver;
        double source, coupling, leak;              // ohms, farads and ohms in front of the driver
        double cathode, plateToCathode;             // ohms, farads
        double recoveryPlate, recoveryCathode;      // ohms
        double recoveryBypass;                      // farads across the cathode resistor
        double out, series;                         // farads and ohms after the plate
        double knob;                                // ohms
        bool intoWiper;                             // the signal enters at the wiper and leaves at the top, not the other way round
        double load;                                // ohms of what follows
        double driverBypass = 25.0e-6;              // farads across the cathode resistor of the driver
        double supplyOhms = 0.0;                    // between the supply and the transformer of the driver
        SpringTank::Type tank = SpringTank::large;
        const circuit::TriodeType* recoveryTube = &circuit::TriodeType::ecc83();
    };

    explicit SpringReverb (const Parts&);

    /** Finds the resting voltages, with those of the send and of the two supplies. */
    void prepare (double sampleRate, Pair send, Pair driverSupply, Pair recoverySupply, double knob);
    void reset();
    /** Knob from 0 to 1. */
    void setKnob (double);

    /** cathode: what another tube moves the cathode of the second tube by, where both stand on the same resistor. */
    Pair process (Pair send, Pair driverSupply, Pair recoverySupply, Pair cathode = Pair (0.0));

    /** What the tubes draw, in amperes. */
    Pair driverCurrent() const                      { return drivers; }
    Pair recoveryCurrent() const                    { return recoveries; }

    /** Ohms between the output and a source without any, for the stage that it leads to. */
    double sourceOhms (double knob) const;

    template <typename Function>
    void forAll (Function&& f)                      { f (driver); f (recovery); }

private:
    static constexpr int slowdown = 4;

    void turn (double knob);

    Parts parts;
    circuit::MultiSection<6, 2, 1, circuit::Triode> driver;
    circuit::MultiSection<2, 2, 1, circuit::Triode> recovery;
    SpringTank tank;
    int knobTop = 0, knobBottom = 0, phase = 0;
    Pair collected { 0.0 }, cathodes { 0.0 }, now { 0.0 }, step { 0.0 }, drivers { 0.0 }, recoveries { 0.0 }, restingDrivers { 0.0 }, restingRecoveries { 0.0 };
};
}
