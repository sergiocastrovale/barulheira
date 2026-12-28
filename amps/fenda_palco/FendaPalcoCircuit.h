#pragma once

#include "FenderPreamp.h"
#include "Tremolo.h"
#include "core/dsp/Glides.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Dual Showman, 85 watts, after the factory drawing AA763 (docs/amps/fenda_palco.md).

    Two channels with two tubes each - tremolo, only for one of them - phase inverter - four power tubes. Without reverb it needs
    no third tube, so it is a stage shorter than BlackfaceCircuit. It is cut in front of every tube but the first.
*/
class FendaPalcoCircuit
{
public:
    /** The first jack of a channel takes all of the signal, the second one half. */
    enum Input { normal1, normal2, vibrato1, vibrato2 };

    /** Knobs from 0 to 1. The Normal channel has no Middle. */
    struct Controls
    {
        FenderChannel::Knobs vibrato, normal;
        double speed, intensity;
        int input;
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (85.0);
    static constexpr bool neverRests = true;            // for the tremolo

    FendaPalcoCircuit();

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
    void forAll (Function&& f)
    {
        f (vibrato.section);
        normal.forAll (f);
        f (second);
        f (inverter.section);
        f (output.section);
    }

private:
    using Pair = circuit::Pair;

    enum Supplies : size_t { anodes, screens, late, early };                // power tubes, screens and tremolo, phase inverter, both channels
    enum Outputs : size_t { nextGrid, cathode, plate, meeting };

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    FenderChannel vibrato;                              // up to the grid of its second tube
    FenderNormalChannel normal;                         // both tubes
    circuit::Glides<2, true> jacks;                     // what of the guitar each channel gets: Vibrato, Normal
    circuit::MultiSection<4, 7, 4, circuit::Triode, circuit::Load, circuit::TriodeGrid> second;     // of the Vibrato channel, tremolo, and where both meet
    SharedCathode shared;                               // the second tubes of both channels
    circuit::LongTail<4> inverter;
    circuit::OutputStage output;
    circuit::Supply<4> supply;
    OpticalTremolo tremolo;

    int intensityTop = 0, intensityBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the parts know of each other, one step late. Tubes as NextGrid makes them. */
    struct Memory { Pair meeting, inverterCathode, inverterPlate, tail, feedback; };
    Memory now {}, resting {};
};
}
