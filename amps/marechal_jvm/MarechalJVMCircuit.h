#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall JVM410H, 100 watts, after Marshall's drawings JVM410-60-02 and JVM410-61-02 of November 2006
    (docs/amps/marechal_jvm.md).

    V6b feeds the Gain of the channel that is on: Clean behind its tone controls, the other three straight. Relays then choose how
    many tubes follow. Green goes to V7a at once, orange and red take V7b first, and the high modes V6a before that. V7b is
    biased cold, and one more relay sets its gain. V7a and V8b drive the tone controls and Volume, V8a and V9 the effects loop,
    which is off here, and Master. The phase inverter V5 drives four EL34.
    It is cut in front of the grids of all tubes but the followers that hang on a plate. Part names are those of the drawings.
*/
class MarechalJVMCircuit
{
public:
    enum Channels { clean, crunch, od1, od2 };
    enum Modes { green, orange, red };

    /** One channel's knobs from 0 to 1. */
    struct Channel { double gain, volume, treble, middle, bass; };

    struct Controls
    {
        std::array<Channel, 4> channels;
        std::array<int, 4> modes;
        int channel;
        std::array<double, 2> masters;
        bool second;                                                // which Master
        double presence, resonance;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    MarechalJVMCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the seven supply voltages, and the current of one power tube's cathode in amperes, all at rest. */
    struct Rest { std::array<double, 7> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (cleanFirst); f (first); f (extra); f (cold); f (tone); f (loop); f (last); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    using First = circuit::MultiSection<10, 6, 2, Triode, TriodeGrid, TriodeGrid>;

    /** What the relays do. */
    struct Path
    {
        int channel, mode;
        bool operator== (const Path&) const = default;

        bool isHigh() const                 { return channel >= od1; }
        bool usesExtra() const              { return (isHigh() && mode != green) || (channel == clean && mode == red); }
        bool usesCold() const               { return isHigh() || mode != green; }
        bool hasMoreGain() const            { return isHigh() ? mode != orange : channel == crunch && mode == red; }
    };

    struct FirstParts { int relay, leak, nextFarads, gainTop, gainBottom; };

    FirstParts drawFirst (First&, bool isClean);
    void drawTubes();
    void drawTone();
    void drawPower();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    void changePath();
    circuit::Supply<7>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, second = 3, third = 4, fourth = 5, early = 6;       // ANODES, SCREENS, HT1 to HT5

    First cleanFirst, first;                                                     // V6b and Gain, up to R93 and the grids of V6a and of the tube behind the relays
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> extra;                    // V6a
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> cold;                     // V7b
    circuit::MultiSection<8, 3, 3, Triode, Triode> tone;                         // V7a, V8b, tone controls, Volume
    circuit::MultiSection<7, 3, 1, Triode, Triode> loop;                         // V8a, V9b
    circuit::MultiSection<4, 5, 1, Triode, TriodeGrid> last;                     // V9a, Master
    circuit::LongTail<8> inverter;                                               // V5
    circuit::OutputStage output;                                                 // V1 to V4
    circuit::Supply<7> supply;

    FirstParts cleanParts {}, parts {};
    int cleanTrebleTop = 0, cleanTrebleBottom = 0, cleanBass = 0, cleanMiddle = 0;
    int before = 0, across = 0, toWiper = 0, topToWiper = 0, around = 0;         // the parts around Gain that differ between Crunch, OD1 and OD2
    int moreGain = 0;

    struct Stack { int feed, slope, trebleTop, trebleBottom, bass, middleTop, middleBottom, volumeTop, volumeBottom; };
    Stack own {}, other {};
    int toClean = 0, cleanTop = 0, cleanBottom = 0, straight = 0, fromWiper = 0, muteClean = 0, muteOwn = 0;
    int masterTop = 0, masterBottom = 0, presence = 0, resonance = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    Controls wanted {};
    Path path { clean, green };
    double level = 1.0, levelStep = 0.0;            // silent for a moment while relays switch

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v6a, v7b, v7a, v5;
        Pair tail, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
};
}
