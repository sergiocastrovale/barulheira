#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall JCM800 2205, 50 watts, after the factory drawings of 1987 and 1988 (docs/amps/marechal_800_2205.md).

    V1a feeds two channels. Normal: tone controls, Volume, V2. Boost: Gain, V1b, a second half of Gain, diodes, Volume, V3a,
    tone controls. They meet in front of Master, and go on through V4a to V5, the phase inverter, and two EL34. The springs
    hang between Master and V4a.
    It is cut in front of V1b, V2, V3a, V4a, V5 and the power tubes. The channel that is not in use sleeps. Part names are
    those of the drawings.
*/
class Marechal2205Circuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, bass, treble;                                // Normal channel
        double gain, boostVolume, boostTreble, boostMiddle, boostBass;
        double master, reverb, presence;
        bool boost;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (50.0);

    Marechal2205Circuit();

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
        f (first); f (normal); f (gain); f (tone); f (lift);
        reverb.forAll (f);
        f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void change (const Controls&);
    void setMute (size_t channel, bool);
    void sleep (size_t channel);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;

    circuit::MultiSection<13, 6, 2, Triode, TriodeGrid, TriodeGrid> first;                          // V1a, and all up to the grids of V2a and V1b
    circuit::MultiSection<4, 3, 3, Triode, Triode> normal;                                           // V2
    circuit::MultiSection<4, 4, 3, Triode, circuit::Diode, circuit::DiodePair, TriodeGrid> gain;     // V1b, D1, the bridge with D6
    circuit::MultiSection<9, 6, 4, Triode, TriodeGrid> tone;                                         // V3a, tone controls, Master
    circuit::MultiSection<2, 5, 3, Triode, TriodeGrid> lift;                                         // V4a
    SpringReverb reverb;                                                                             // V3b, V4b
    circuit::LongTail<5> inverter;                                                                   // V5
    circuit::OutputStage output;                                                                     // V6, V7
    circuit::Supply<4> supply;

    int volumeTop = 0, volumeBottom = 0, bassTop = 0, bassBottom = 0, trebleTop = 0, trebleBottom = 0, gainTop = 0, gainBottom = 0;
    std::array<int, 2> mutes {};
    int gain2Top = 0, gain2Bottom = 0, boostTop = 0, boostBottom = 0;
    int trebleTop2 = 0, trebleBottom2 = 0, middle2 = 0, bass2 = 0, master = 0, wetOhms = 0, normalOhms = 0;
    int presence = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** Lets a channel in and out without a click, and tells when it has nothing left to say. */
    struct Door { double level; int stillAwake; };
    std::array<Door, 2> doors {};                   // Normal, Boost
    size_t open = 0;
    double doorStep = 0.0;
    int awakeFor = 0;

    /** What the sections know of each other, one step late. */
    struct Memory
    {
        std::array<Pair, 2> cathodes, plates;       // of V2a and V1b
        Pair v3Cathode, v3Plate, v4Cathode, v4Plate, v5Cathode, v5Plate, v5Tail;
        std::array<Pair, 2> grids;                  // of V2a and V1b
        Pair v3Grid, normalOut, sum, wet, feedback;
    };

    Memory now {}, resting {};
};
}
