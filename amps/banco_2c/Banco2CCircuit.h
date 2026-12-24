#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Mesa/Boogie Mark IIC+, 100 watts, with graphic equalizer and without reverb, after Mesa's own drawings
    (docs/amps/banco_2c.md).

    V1a, tone controls, Volume, V1b. From there straight to V2a, and in the lead channel also through Lead Drive, V3b and V4a.
    V2a, Lead Master, V2b, Master, the equalizer with its transistors, the phase inverter V5, four 6L6GC.
    The circuit is cut in front of every grid, and behind V1b, the transistors and V2b.
*/
class Banco2CCircuit
{
public:
    /** Knobs from 0 to 1. The sliders of the equalizer do nothing at 0.5. */
    struct Controls
    {
        double volume, treble, bass, middle, master, leadDrive, leadMaster, presence;
        std::array<double, 5> sliders;
        bool lead, bright, trebleShift, bassShift, deep, leadBright, equalizer;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Banco2CCircuit();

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
        f (first); f (second); f (drive); f (boost); f (third); f (fourth); f (equalizer); f (entry); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void drawLead();
    void drawPower();
    void change (const Controls&);
    void setLead (double share);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;       // A, B, C, D

    circuit::MultiSection<8, 4, 1, Triode, TriodeGrid> first;                    // V1a, tone controls, Volume
    circuit::MultiSection<5, 5, 4, Triode, TriodeGrid> second;                   // V1b, Lead Drive
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> drive;                    // V3b
    circuit::MultiSection<8, 5, 3, Triode, TriodeGrid> boost;                    // V4a, and where the channels meet
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> third;                    // V2a, Lead Master
    circuit::MultiSection<4, 2, 3, Triode> fourth;                               // V2b, Master
    circuit::MultiSection<10, 1, 1> equalizer;                                   // Q1 to Q4
    circuit::MultiSection<2, 4, 1, TriodeGrid> entry;                            // in front of V5a
    circuit::LongTail<6> inverter;                                               // V5
    circuit::OutputStage output;                                                 // V6 to V9
    circuit::Supply<4> supply;

    int trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleOhms = 0, volumeTop = 0, volumeBottom = 0;
    int brightSwitch = 0, trebleShift = 0, bassShift = 0, deepSwitch = 0, leadBright = 0;
    int driveTop = 0, driveBottom = 0, leadInput = 0, leadOutput = 0, leadMaster = 0, masterOhms = 0, equalizerSwitch = 0, presence = 0;
    std::array<int, 5> sliderUp {}, sliderDown {};
    double leadMasterOhms = 0.0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** The optocouplers need a moment: 0 is the rhythm channel, 1 the lead channel. */
    double lead = 0.0, wantedLead = 0.0, leadStep = 0.0;
    int untilLead = 0;

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v1b, v3b, v4a, v2a, v2b, v5;
        Pair tail, joined, feedback;                 // V5's tail, the grid of V2a, the speaker
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
};
}
