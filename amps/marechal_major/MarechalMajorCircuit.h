#pragma once

#include "amps/shared/FourJacks.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 1967 "Major", 200 watts, after the drawing 70-02-12 of its American distributor, July 1970
    (docs/amps/marechal_major.md).

    Two channels meet at V2a, whose tone controls come right behind it. V2b splits the signal, and V3 is a driver of its own for
    four KT88 with their screens on taps of the output transformer. The feedback from the speaker goes all the way back to
    the cathode of V2a, so the tone controls sit inside it. It is cut in front of V2a, V3 and the power tubes.
*/
class MarechalMajorCircuit
{
public:
    /** Where the guitar is. Channel 1 is the bright one. */
    using Input = FourJacks::Input;

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double presence, bass, middle, treble, volume1, volume2;
        int input;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (200.0);

    MarechalMajorCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (first); f (tone); f (driver); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    enum Supplies : size_t { anodes, late, second, early };         // power tubes, V3, V2, V1

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    circuit::MultiSection<8, 4, 1, Triode, Triode, TriodeGrid> first;                   // V1, both channels
    circuit::MultiSection<11, 6, 4, Triode, Triode, TriodeGrid, TriodeGrid> tone;       // V2 and the tone controls
    circuit::MultiSection<3, 3, 5, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> driver;     // V3
    circuit::TappedOutputStage output;                                                  // V4 to V7
    circuit::Supply<4> supply;
    FourJacks jacks;

    int top1 = 0, bottom1 = 0, top2 = 0, bottom2 = 0;
    int trebleTop = 0, trebleBottom = 0, bass = 0, middleTop = 0, middleBottom = 0, presenceTop = 0, presenceBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the sections know of each other, one step late, as NextGrid makes it. */
    struct Memory
    {
        Pair cathode2, plate2, cathode3, plateA, plateB, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
};
}
