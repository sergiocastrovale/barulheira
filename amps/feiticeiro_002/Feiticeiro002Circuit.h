#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The spring reverb of a Dumble Steel String Singer: a tube in front of the driver, with feedback from the springs' side of the
    transformer, and three behind the springs, of which the last one leads to the mix. Runs at a quarter of the rate it is called with.
*/
class Feiticeiro002Reverb
{
public:
    using Pair = circuit::Pair;

    Feiticeiro002Reverb();

    /** Both knobs from 0 to 1. Slow. */
    void prepare (double sampleRate, Pair grid, Pair supply, Pair driverSupply, double send, double back);
    void reset();
    void setKnobs (double send, double back);

    /** Takes the volts at the grid of its first tube. Returns those at the cathode of the last one, with its resting voltage. */
    Pair process (Pair grid, Pair supply, Pair driverSupply);

    /** What the tubes draw from the two supplies, in amperes. */
    Pair current() const                            { return tubes; }
    Pair driverCurrent() const                      { return drivers; }

    template <typename Function>
    void forAll (Function&& f)                      { f (way); f (back); }

private:
    static constexpr int slowdown = 4;

    void turn (double send, double back);
    void look();

    circuit::MultiSection<7, 3, 1, circuit::Triode, circuit::Triode> way;                       // U20, U25 and U26
    circuit::MultiSection<5, 2, 1, circuit::Triode, circuit::Triode, circuit::Triode> back;     // U28, U39, U40
    SpringTank tank;
    int sendTop = 0, sendBottom = 0, returnTop = 0, returnBottom = 0, phase = 0;
    Pair collected { 0.0 }, now { 0.0 }, step { 0.0 }, rest { 0.0 }, tubes { 0.0 }, drivers { 0.0 };
};

/** The circuit of a Dumble Steel String Singer, number 002, 100 watts, after the drawings of two builders (docs/amps/feiticeiro_002.md).

    U1 with the tone controls, U4 with two filters, U37 with the cathode follower U38, the mix with the reverb, U6 and U7 as the phase
    inverter, and four 6L6GC, which have cathode followers of their own in front of their grids. It is cut in front of U4, U37, U6,
    of both followers, and of the power tubes. Part names are those of the drawing.
*/
class Feiticeiro002Circuit
{
public:
    static constexpr int filterSteps = 7;

    struct Controls
    {
        double volume, treble, middle, bass, send, back, level;     // from 0 to 1
        int high, low;                                              // 0 to 6, from little to much
        bool bright, deep, microphone, accent;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Feiticeiro002Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the six supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 6> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (first); f (second); f (third); f (inverter); f (followers[0]); f (followers[1]); f (output.section); reverb.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    using Follower = circuit::MultiSection<1, 2, 2, Triode, circuit::PentodeGrids>;

    static Follower makeFollower();
    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();
    void jumpToSwitches();
    void setTolerance (double signal, double power);
    circuit::Supply<6>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4, springs = 5;      // HT1, HT2, HT3, HT4, HT-A, HT6

    circuit::MultiSection<10, 5, 2, Triode, TriodeGrid, TriodeGrid> first;                              // U1, tone controls, Volume
    circuit::MultiSection<9, 5, 4, Triode, TriodeGrid> second;                                          // U4, High, Low
    circuit::MultiSection<6, 6, 4, Triode, Triode, TriodeGrid> third;                                   // U37, U38, Level
    circuit::MultiSection<4, 5, 5, Triode, Triode, TriodeGrid, TriodeGrid> inverter;                    // U6, U7
    std::array<Follower, 2> followers;                                                                  // U12, U13
    circuit::OutputStage output;                                                                        // U14 and U8, U15 and U9
    Feiticeiro002Reverb reverb;
    circuit::Supply<6> supply;

    int trebleTop = 0, trebleBottom = 0, bassTop = 0, bassBottom = 0, middleOhms = 0, volumeTop = 0, volumeBottom = 0, levelTop = 0, levelBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** Everything that a switch or a filter changes. */
    enum Switched { trebleEnd, micOhms, micFarads, deepIn, deepOut, brightFarads, accentFarads, highBridge, highCut, lowAbove, lowBelow, switchedParts };
    circuit::Glides<switchedParts> glides;
    std::array<int, switchedParts> part {};

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut, and more. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube u4, u37, u6;
        Pair tail, wet, feedback, toFirst, toSecond;
        circuit::StrongFeedback::State speaker;
        std::array<Pair, 2> followers;
    };

    Memory memory {}, resting {};
};
}
