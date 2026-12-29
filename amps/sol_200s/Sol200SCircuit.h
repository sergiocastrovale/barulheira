#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Sunn 200S, 60 watts, after the maker's drawing of 1 November 1967 (docs/amps/sol_200s.md).

    V1 with volume and tone knobs, and behind it a hifi amp, the Dynaco Mark III: a pentode, a triode with the same resistor above
    and below, two KT88 whose screens hang on the output transformer, and strong feedback from the speaker to the cathode of the
    pentode. It is cut in front of the pentode and at the grids of the power tubes.
*/
class Sol200SCircuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, bass, treble;
        bool lowBoost, highBoost;
        const circuit::SpeakerLoad* speaker;            // null: the one it was built with
    };

    static constexpr double wantedRate = 384000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (60.0);

    Sol200SCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: anode, screen and cathode of the pentode at rest. */
    std::array<double, 3> getPentode() const            { return { now.pentodePlate.largest(), (now.screen + now.pentodeCathode).largest(), now.pentodeCathode.largest() }; }

    template <typename Function>
    void forAll (Function&& f)                          { f (preamp); f (driver); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;

    enum Supplies : size_t { rectified, anodes, inverter, early };          // the last three are A, B and C on the drawing
    enum Outputs : size_t { upper, lower, cathode, plate };

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;
    void setScreen()                                    { std::get<0> (driver.devices).screen = now.screen; }

    circuit::MultiSection<10, 4, 1, Triode, Triode, circuit::TriodeGrid> preamp;                                    // V1, up to the grid of V2
    circuit::MultiSection<8, 6, 4, circuit::SignalPentode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> driver;    // V2, up to the grids of the power tubes
    circuit::TappedOutputStage output;
    circuit::Supply<4> supply;

    int volumeTop = 0, volumeBottom = 0, bassTop = 0, bassBottom = 0, trebleTop = 0, trebleBottom = 0, lowSwitch = 0, highSwitch = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the sections know of each other, one step late. */
    struct Memory
    {
        Pair nextCathode;                               // as NextGrid makes it
        Pair pentodeCathode, pentodePlate;
        Pair feedback, tap;
        Pair screen;                                    // of the pentode, in volts above its cathode
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
    double screenStep = 0.0;
};
}
