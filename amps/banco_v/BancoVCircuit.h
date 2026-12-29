#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Mesa/Boogie Mark V, 90 watts, after Mesa's drawings of March 2009 (docs/amps/banco_v.md).

    V1a feeds the tone controls of the channel that is on. In channel 2 its Gain and V2a come before them. V1b is next. In channels 1
    and 2 it leads to V3a, in channel 3 to V5a and V4b first. Behind V3a, channel 2 has its Master, and the other two one more tube.
    Then come the equalizer, the phase inverter V7 and four 6L6GC in two unequal pairs. The effects loop is bypassed.
    The channels rest at different supply voltages, and the modes of channel 2 have different resistors at V1a. So there are five ways to rest:
    channel 1, each mode of channel 2, and channel 3. Each has its own copy of the parts, and can start at once.
    It is cut in front of the grids of all tubes. Part names are those of the drawings.
*/
class BancoVCircuit
{
public:
    enum Modes { clean, fat, tweed, edge, crunch, markOne, twoC, markFour, extreme };

    /** One channel: knobs from 0 to 1, and its switches. mode: which of its three. voice: Bold, Thick or Bright. */
    struct Channel
    {
        double gain, master, presence, treble, middle, bass, reverb;
        int mode;
        bool voice, half;                                           // half: 45 watts
        bool equalizer, preset;                                     // preset: the fixed curve instead of the sliders
        double depth;                                               // of that curve
    };

    struct Controls
    {
        std::array<Channel, 3> channels;
        int channel;
        std::array<double, 5> sliders;                              // 80, 240, 750, 2200 and 6600 Hz
        bool triode;                                                // the outer pair of power tubes, in channel 3
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (90.0);

    BancoVCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the average current of a power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (firstA); f (firstC); f (split); f (drive); f (boost); f (lastA); f (lastC);
        f (equalizer); f (outer); f (output.section);
        for (auto& section : firstB)    f (section);
        for (auto& section : tone)      f (section);
        for (auto& section : masterB)   f (section);
        for (auto& section : rhythm)    f (section);
        for (auto& section : third)     f (section);
        for (auto& section : entry)     f (section);
        for (auto& tubes : inverter)    f (tubes.section);
        springs.forAll (f);
        leadSprings.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    using NextGrid = circuit::NextGrid;

    /** All that a relay or a transistor switches, for the channel that is on. */
    struct Path
    {
        int mode;                                                   // counted through all channels
        bool voice, half, equalizer, preset, triode;
        bool operator== (const Path&) const = default;
        int channel() const                                         { return mode / 3; }
        size_t rest() const                                         { return mode < 3 ? 0 : mode < 6 ? (size_t) mode - 2 : 4; }     // which of the five
    };

    struct Stack { int trebleTop, trebleBottom, bass, middle; };

    static Path pathOf (const Controls&);
    void drawFirst();
    void drawMiddle();
    void drawLead();
    void drawLast();
    void drawEqualizer();
    void drawPower();
    void change (const Controls&);
    void changePath();
    void findRest (double sampleRate, const Controls&);
    void startAnew (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;        // A, B, C, E

    circuit::MultiSection<8, 4, 1, Triode, TriodeGrid> firstA;                   // V1a, tone controls and Gain of channel 1
    std::array<circuit::MultiSection<5, 4, 1, Triode, TriodeGrid>, 3> firstB;    // V1a and Gain of channel 2
    std::array<circuit::MultiSection<10, 4, 3, Triode, TriodeGrid>, 3> tone;     // V2a and the tone controls of channel 2
    circuit::MultiSection<6, 4, 1, Triode, TriodeGrid> firstC;                   // V1a and the tone controls of channel 3
    std::array<circuit::MultiSection<8, 5, 4, Triode, TriodeGrid, TriodeGrid>, 4> rhythm;       // V1b in channels 1 and 2, with the grid of V4a as a load
    circuit::MultiSection<5, 5, 4, Triode, TriodeGrid> split;                    // V1b and Gain of channel 3
    circuit::MultiSection<5, 4, 3, Triode, TriodeGrid> drive;                    // V5a
    circuit::MultiSection<6, 5, 3, Triode, TriodeGrid> boost;                    // V4b
    std::array<circuit::MultiSection<5, 5, 4, Triode, TriodeGrid>, 2> third;     // V3a in channels 1 and 3
    std::array<circuit::MultiSection<5, 2, 3, Triode, circuit::Zeners, circuit::Diode>, 3> masterB;     // V3a and Master of channel 2
    circuit::MultiSection<4, 2, 3, Triode, circuit::Zeners, circuit::Diode> lastA;       // V3b
    circuit::MultiSection<3, 2, 3, Triode, circuit::Zeners, circuit::Diode> lastC;       // V6a and Master of channel 3
    circuit::MultiSection<10, 1, 1> equalizer;                                   // Q1 to Q4
    std::array<circuit::MultiSection<3, 4, 1, TriodeGrid>, 5> entry;             // in front of V7a
    std::array<circuit::LongTail<12>, 5> inverter;                               // V7
    circuit::MultiSection<2, 2, 2, circuit::PentodeGrids, circuit::PentodeGrids> outer;  // the grids of V7 and V8 on the drawing of the power amp
    circuit::GroupedOutputStage output;
    SpringReverb springs, leadSprings;                                           // V4a, V5b and one tank, as channels 1 and 2 use them, and channel 3
    std::array<circuit::Supply<4>, 5> supplies;

    Stack stackA {}, stackB {}, stackC {};
    int fatA = 0, gainTopA = 0, gainBottomA = 0, seriesA = 0, loadA = 0;
    int plateB = 0, cathodeB = 0, fatB = 0, brightB = 0, gainTopB = 0, gainBottomB = 0;
    int bypassB = 0, bigBypassB = 0, beforeB = 0, thickB = 0, scoopB = 0, bassFarads = 0, overB = 0, underB = 0, dampB = 0, upperTap = 0, lowerTap = 0, afterGainFarads = 0;
    int bigBypass = 0, pastOhms = 0, padOhms = 0, fromTweed = 0, fromOthers = 0, wetOhms = 0, rhythmFarads = 0;
    int gainTopC = 0, gainBottomC = 0;
    int brightC = 0, dampFarads = 0, driveFarads = 0, boostFarads = 0;
    int hundred = 0, two = 0, sideOhms = 0, bold = 0, dropOhms = 0, leadWetOhms = 0, stopper = 0, masterOhms = 0, thirdFarads = 0;
    int hundredB = 0, twoB = 0, dullB = 0, masterTopB = 0, masterBottomB = 0;
    int lowA = 0, bypassC = 0, masterC = 0;
    std::array<int, 5> up {}, down {}, series {};
    int bridge = 0, common = 0, couplingFarads = 0, couplingLoad = 0;
    int presence = 0, notExtreme = 0, feedFarads = 0, acrossPlates = 0, fromUpper = 0, fromLower = 0;
    NextGrid v2a {}, v3a {}, v4b {};                                             // they depend on the switches
    circuit::StrongFeedback prediction { { 0.0 }, 0.0 };                         // depends on Presence
    bool isFindingRest = false;
    double lowest = 0.0;                                                         // of what Q4 can put out
    const circuit::SpeakerLoad* speaker = nullptr;

    Controls wanted {};
    Path path {};
    double level = 1.0, levelStep = 0.0;            // silent for a moment while relays switch

    /** What the sections know of each other, one step late: the volts around the tube behind a cut. */
    struct Tube { Pair cathode, plate, grid; };
    static Tube seen (const NextGrid& n, const Tube& t)     { return { n.cathode (t.grid, t.cathode), n.plate (t.grid, t.plate), t.grid }; }

    struct Memory
    {
        Tube v1b, v2a, v3a, v5a, v4b, last, v7;                     // last: V3b or V6a
        Pair tail, joined, wet, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {};
    std::array<Memory, 5> resting {};
};
}
