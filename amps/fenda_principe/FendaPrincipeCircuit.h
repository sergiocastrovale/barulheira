#pragma once

#include "FenderPreamp.h"
#include "Tremolo.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Princeton Reverb, 12 watts, after the factory drawing of the AA1164 circuit (docs/amps/fenda_principe.md).

    Preamp with reverb - triode - phase inverter with one more triode, that has the same resistor above and below - two
    6V6GT, whose bias the tremolo moves - output transformer - speaker, and from there back to the triode.
*/
class FendaPrincipeCircuit
{
public:
    struct Controls
    {
        FenderPreamp::Knobs preamp;
        double speed, intensity;
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr bool neverRests = true;            // for the tremolo
    static constexpr double fullScaleOutput = circuit::fullScaleFor (12.0);

    FendaPrincipeCircuit();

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
    void forAll (Function&& f)                          { preamp.forAll (f); f (inverter); f (output.section); }

private:
    using Pair = circuit::Pair;

    void change (const Controls&);
    void settle (double sampleRate, const Controls&);
    circuit::Supply<4>::Volts getDraws() const;
    FenderPreamp::Surroundings around() const           { return { now.mixCathode, now.mixPlate, supply.volts[early], supply.volts[screens] }; }

    static constexpr size_t anodes = 0, screens = 1, early = 3;     // supply: power tubes, screens and springs, a filter, the rest

    FenderPreamp preamp;
    circuit::MultiSection<6, 4, 4, circuit::Triode, circuit::Triode, circuit::PentodeGrids, circuit::PentodeGrids> inverter;
    circuit::OutputStage output;
    circuit::Supply<4> supply;
    BiasTremolo tremolo;
    const circuit::SpeakerLoad* speaker = nullptr;

    struct Memory { Pair mixCathode, mixPlate, feedback; };
    Memory now, resting;
};
}
