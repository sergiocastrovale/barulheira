#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Bassman 100 of the 1970s, 100 watts, after CBS's drawing 010303 F (docs/amps/fenda_baixista100.md).

    Two channels with two tubes each, a master volume for both, phase inverter, four power tubes. It is cut in front of the second
    tubes, of the phase inverter and of the power tubes.
*/
class FendaBaixista100Circuit
{
public:
    /** The first jack of a channel takes all of the signal, the second one half. */
    enum Input { bass1, bass2, normal1, normal2 };

    /** Knobs from 0 to 1. The Bass channel has no Middle. */
    struct Knobs { double volume, treble, middle, bass; };

    struct Controls
    {
        Knobs normal, bass;
        bool bright, deep;                              // one switch for each channel
        double master;
        int input;
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    FendaBaixista100Circuit();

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
    void forAll (Function&& f)                          { f (normal.section); f (bass.section); f (second); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;

    /** The first tube of a channel with its tone controls and Volume, up to the grid of the second tube. */
    struct Channel
    {
        struct Parts
        {
            double cathodeFarads, trebleFarads, couplingFarads;
            double middle;                              // ohms in place of the knob. 0: it has one
            bool hasDeep;                               // else it has Bright
        };

        explicit Channel (const Parts&);
        void change (const Knobs&, bool isSwitched);

        circuit::MultiSection<8, 4, 1, Triode, circuit::TriodeGrid> section;

    private:
        Parts parts;
        int trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, volumeTop = 0, volumeBottom = 0, switched = 0;
    };

    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, early };                // power tubes, their screens, phase inverter, both channels
    enum Outputs : size_t { nextGrid, cathode, normalPlate, bassPlate };

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    Channel normal, bass;
    circuit::Glides<2, true> jacks;                     // what of the guitar each channel gets: Normal, Bass
    circuit::MultiSection<4, 6, 4, Triode, Triode, circuit::TriodeGrid> second;     // of both channels, which share a cathode resistor, and Master
    circuit::LongTail<7> inverter;
    circuit::OutputStage output;
    circuit::Supply<4> supply;

    int masterTop = 0, masterBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the parts know of each other, one step late. Tubes as NextGrid makes them. */
    struct Memory { Tube normal, bass, inverter; Pair tail, feedback; };
    Memory now {}, resting {};
};
}
