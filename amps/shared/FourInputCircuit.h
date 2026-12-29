#pragma once

#include "FourJacks.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of the British amps with four inputs, of which Marshall made the first. Each amp is a list of parts.

    Each half of V1 has a pair of jacks and a volume knob of its own, one of them bright. Both meet at V2, which drives the
    tone controls. Then come V3, the phase inverter, and two or four power tubes. There is no master volume. It is cut in front of
    V2, V3 and the power tubes.
*/
class FourInputCircuit
{
public:
    /** Where the guitar is. The upper jacks are the loud ones. */
    using Input = FourJacks::Input;

    struct Controls
    {
        double loudness1, loudness2, bass, middle, treble, presence;        // 0 to 1
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    /** How the capacitor and the knob Presence take treble out of the feedback. */
    enum class Presence
    {
        aroundPot,                                                          // the pot leads from the tail to ground, and the capacitor bridges its upper part
        toGround,                                                           // the same pot, with the capacitor from its wiper to ground
        inSeries                                                            // capacitor and pot in a row lead to ground, beside the resistor that the inverter has there
    };

    /** Ohms and farads. A capacitor that an amp does not have: 0. */
    struct Parts
    {
        const circuit::TriodeType& firstTubes = circuit::TriodeType::ecc83();   // V1. One that always exists
        double jacks;                                                       // one of the four resistors
        bool bothLoud;                                                      // see FourJacks
        struct Channel { double cathode, cathodeFarads, coupling; } channel1, channel2;
        bool sharedCathode = false;                                         // both halves of V1 stand on the parts of channel 1. Those of channel 2 do not count then
        double aroundLoudness1, aroundMixer1;                               // farads that let the treble of channel 1 pass
        double mixer = 470.0e3;                                             // one of the two resistors in front of V2
        double cathode2Farads;                                              // V2
        double toneFarads, slope, middle;
        double behindTone = 22.0e-9;                                        // farads of the other two capacitors there, and of the one in front of V3
        circuit::LongTail<5>::Parts inverter;                               // its speaker is the next line
        circuit::StrongFeedback fromSpeaker;
        double presence, presenceFarads;
        Presence presenceKind;
        const circuit::PentodeType& power;                                 // one of those that always exist
        double tubesPerSide;
        double screen;                                                      // one of the four resistors
        double sharedScreen = 0.0;                                          // and what comes before all of them. 0: nothing
        circuit::OutputTransformer transformer;
        double feedbackWinding;                                             // ohms
        std::array<circuit::Supply<5>::Filter, 5> supply;
        double idleVolts;                                                   // at the first capacitor. Not needed with the next one
        const circuit::Rectifier* rectifier = nullptr;                      // one that always exists
    };

    explicit FourInputCircuit (const Parts&);

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, middle, early };        // power tubes, their screens, V3, V2, V1

    void turn (const Controls&);
    void refresh();
    void setTolerance (double signal, double power);
    void setDraws (circuit::Pair firstPlates, circuit::Pair secondPlate, const circuit::LongTail<5>::Section::Outputs&);

    circuit::MultiSection<9, 4, 2, Triode, Triode, circuit::TriodeGrid> first;      // V1, up to the grid of V2
    circuit::MultiSection<6, 5, 3, Triode, Triode, circuit::TriodeGrid> second;     // V2, tone controls
    circuit::LongTail<5> inverter;                                                  // V3
    circuit::OutputStage output;                                                    // the power tubes
    circuit::Supply<5> supply;
    const circuit::StrongFeedback fromSpeaker;
    const double middleOhms, presenceOhms, feedbackWinding;
    const double tubesPerSide;
    const Presence presenceKind;

    FourJacks jacks;
    int upper1 = 0, lower1 = 0, upper2 = 0, lower2 = 0, trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleTop = 0, middleBottom = 0,
        presenceTop = 0, presenceBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v2, v3;
        Pair tail, feedback;
        circuit::StrongFeedback::State speaker;
        circuit::Supply<5>::Volts draws;                                    // amperes from the supplies
    };

    Memory memory, resting;
};
}
