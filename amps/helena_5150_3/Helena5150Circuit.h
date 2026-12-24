#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of an EVH 5150 III, 100 watts, after Fender's service drawings of 2006 (docs/amps/helena_5150_3.md).

    Channels One and Two share V1b, V2 and V3, and have their own Gain and tone controls. Channel Three has V1a, V4, V5 and V6 for
    itself. Behind their Volume knobs all of them go through V7 and the phase inverter V8 to four 6L6GC. Every channel has its own
    Presence. The circuit is cut in front of the grid of most tubes, and behind V5b, V6b, V3b and V7a.
    Part names are those of the drawings.
*/
class Helena5150Circuit
{
public:
    /** One channel's knobs from 0 to 1. */
    struct Channel { double gain, low, middle, high, volume, presence; };

    struct Controls
    {
        std::array<Channel, 3> channels;
        int channel;                                                // 0 to 2
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Helena5150Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the five supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        forLow (f);
        forHigh (f);
        f (loop); f (lift); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    template <typename Function> void forLow (Function&& f)         { f (lowInput); f (low2a); f (low2b); f (lowTone); }
    template <typename Function> void forHigh (Function&& f)        { f (highInput); f (high4a); f (high4b); f (high5a); f (high5b); f (highTone); }

    void draw();
    void drawLow();
    void drawHigh();
    void drawPower();
    void change (const Controls&);
    void setContact (double);
    void sleep (size_t door);
    void setTolerance (double signal, double power);
    Pair processLow (Pair in);
    Pair processHigh (Pair in);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4;       // B+, Z, Y, X, W

    // Channels One and Two
    circuit::MultiSection<7, 4, 1, Triode, TriodeGrid> lowInput;                 // V1b, both Gain knobs
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> low2a;                    // V2a
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> low2b;                    // V2b
    circuit::MultiSection<9, 2, 3, Triode, Triode> lowTone;                      // V3, both sets of tone controls and Volume

    // Channel Three
    circuit::MultiSection<8, 4, 1, Triode, circuit::Zeners, TriodeGrid> highInput;        // V1a, Gain
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> high4a;                   // V4a
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> high4b;                   // V4b
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> high5a;                   // V5a
    circuit::MultiSection<1, 2, 2, Triode> high5b;                               // V5b
    circuit::MultiSection<9, 2, 1, Triode, Triode> highTone;                     // V6, tone controls, Volume

    circuit::MultiSection<4, 2, 1, Triode> loop;                                 // V7a
    circuit::MultiSection<4, 5, 1, Triode, TriodeGrid> lift;                     // V7b
    circuit::LongTail<7> inverter;                                               // V8
    circuit::OutputStage output;                                                 // V9 to V12
    circuit::Supply<5> supply;

    struct Stack { int highTop, highBottom, low, middleTop, middleBottom, volumeTop, volumeBottom; };
    std::array<Stack, 3> stacks {};
    std::array<int, 3> gainTop {}, gainBottom {};
    int k2aOne = 0, k2aTwo = 0, k2bOne = 0, k2bTwo = 0, k3One = 0, k3Two = 0, feedbackOhms = 0, presence = 0;
    std::array<Channel, 3> knobs {};
    const circuit::SpeakerLoad* speaker = nullptr;

    /** Lets a channel in and out without a click, and tells when it has nothing left to say. */
    struct Door { double level; int stillAwake; };
    std::array<Door, 2> doors {};                   // One with Two, Three
    size_t open = 0;
    double doorStep = 0.0;
    int awakeFor = 0;

    /** The relays between One and Two glide within 10 ms, which stands for the circuit that mutes the real amp meanwhile. */
    double contact = 0.0, wantedContact = 0.0, contactStep = 0.0;
    int untilContact = 0;

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v2a, v2b, v3a, v4a, v4b, v5a, v5b, v8;
        Pair v8Tail, feedback;
    };

    Memory now {}, resting {};
};
}
