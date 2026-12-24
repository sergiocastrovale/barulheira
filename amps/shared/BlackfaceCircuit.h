#pragma once

#include "FenderPreamp.h"
#include "Tremolo.h"

namespace barulheira::dsp
{
/** The circuit of Fender's larger amps from 1963 to 1967, Vibrato channel. What differs between them is in Parts.

    Preamp with reverb - mix tube - tremolo - phase inverter - two or four 6L6GC - output transformer - speaker, and from
    there back to the phase inverter. It is cut in front of every tube but the first.
*/
class BlackfaceCircuit
{
public:
    struct Controls
    {
        FenderPreamp::Knobs preamp;
        double speed, intensity;
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    struct Parts
    {
        FenderPreamp::Parts preamp;
        circuit::LongTail<4>::Parts inverter;
        double tubesPerSide, screen;                    // ohms of the resistor at every screen
        circuit::OutputTransformer transformer;
        double feedbackWinding;                         // ohms
        std::array<circuit::Supply<4>::Filter, 4> supply;
        double anodeVolts;                              // at rest
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr bool neverRests = true;            // for the tremolo

    explicit BlackfaceCircuit (const Parts&);

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)                          { preamp.forAll (f); f (mix); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;

    void change (const Controls&);
    void settle (double sampleRate, const Controls&);
    circuit::Supply<4>::Volts getDraws() const;
    FenderPreamp::Surroundings around() const           { return { now.mixCathode, now.mixPlate, supply.volts[early], supply.volts[screens] }; }

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;       // supply: power tubes, screens and springs, inverter, the rest

    Parts parts;
    FenderPreamp preamp;
    circuit::MultiSection<4, 5, 3, circuit::Triode, circuit::Load, circuit::TriodeGrid> mix;
    circuit::LongTail<4> inverter;
    circuit::OutputStage output;
    circuit::Supply<4> supply;
    OpticalTremolo tremolo;

    int intensityTop = 0, intensityBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    struct Memory
    {
        Pair mixCathode, mixPlate, inverterCathode, inverterPlate, tail, feedback;
    };

    Memory now, resting;
};
}
