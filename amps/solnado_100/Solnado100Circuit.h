#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Soldano SLO-100, 100 watts, after a drawing traced from a real one in 1996 (docs/amps/solnado_100.md).

    V1b feeds two channels. Normal: Clean/Crunch, Bright, Volume, V1a. Overdrive: Volume, V2a, V2b. They meet in front of
    V3, which drives the effects loop. V4 brings the signal back up for the tone controls. Each channel has a Master, and V5,
    the phase inverter, drives four 6L6GC.
    It is cut in front of V1a, V2a, V2b, V3, V5 and the power tubes, and behind V3. Part names are those of the drawing.
*/
class Solnado100Circuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double normal, overdrive, bass, middle, treble, normalMaster, overdriveMaster, presence;
        bool lead, crunch, bright;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Solnado100Circuit();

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
        f (first); f (normal); f (gain); f (mix); f (send); f (tone); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void change (const Controls&);
    void setChannel (double share);
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3, middle = 4;       // the last three: B2, B4, B3

    circuit::MultiSection<8, 6, 2, Triode, TriodeGrid, TriodeGrid> first;       // V1b, and all up to the grids of V1a and V2a
    circuit::MultiSection<3, 2, 3, Triode> normal;                               // V1a
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> gain;                     // V2a
    circuit::MultiSection<4, 5, 3, Triode, TriodeGrid> mix;                      // V2b, and where the channels meet
    circuit::MultiSection<1, 2, 3, Triode, Triode> send;                         // V3
    circuit::MultiSection<6, 5, 1, Triode, Triode, TriodeGrid> tone;             // V4, tone controls, both Masters
    circuit::LongTail<5> inverter;                                               // V5
    circuit::OutputStage output;                                                 // V6 to V9
    circuit::Supply<5> supply;

    int cleanSeries = 0, cleanFoot = 0, brightSwitch = 0, normalTop = 0, normalBottom = 0, leadTop = 0, leadBottom = 0;
    int vr1 = 0, vr2 = 0, vr3 = 0, vr4 = 0, otherPlate = 0;
    int trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleTop = 0, middleBottom = 0;
    std::array<int, 2> masterTop {}, masterBottom {};                            // Normal, Overdrive
    int presence = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** The optocouplers need a moment: 0 is Normal, 1 is Overdrive. */
    double channel = 0.0, wantedChannel = 0.0, channelStep = 0.0;
    int untilChannel = 0;

    /** What the sections know of each other, one step late. */
    struct Memory
    {
        Pair v1Cathode, v1Plate, v2Cathode, v2Plate, v2bCathode, v2bPlate, v3Cathode, v3Plate, v5Cathode, v5Plate, v5Tail;
        Pair feedback;
    };

    Memory now {}, resting {};
};
}
