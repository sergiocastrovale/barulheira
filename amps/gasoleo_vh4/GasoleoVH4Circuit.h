#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Diezel VH4, 100 watts, after a drawing traced by a builder in 2012 and corrected in 2016
    (docs/amps/gasoleo_vh4.md).

    V1a feeds all four channels at once. One goes straight to V3a, Two through V2b, Three through V2a, Four through V1b and V2a.
    Behind V3 every channel has its own tone controls and Volume. V4 sends the signal to the effects loop, V6a brings it back, and
    the phase inverter V7 drives four EL34.
    It is cut in front of the grids of all tubes but the followers. Only V1b and V2a stay together in channel Four: both clip hard, and
    cut apart they would answer one step late to each other. So V2a is there twice, and one of the two always rests. The cut before V3a
    is in front of the 470 kilohms at its grid, because its plate can cross the whole range within one step. Part names are those of the drawing.
*/
class GasoleoVH4Circuit
{
public:
    /** One channel's knobs from 0 to 1. */
    struct Channel { double gain, volume, treble, middle, bass; };

    struct Controls
    {
        std::array<Channel, 4> channels;
        std::array<bool, 2> bright;                                 // One and Two have that switch
        int channel;                                                // 0 to 3
        double master, presence, deep;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    GasoleoVH4Circuit();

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
        f (first); f (fourth); f (second); f (gain); f (tone); f (send); f (back); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void drawFirst();
    void drawTubes();
    void drawTone();
    void drawPower();
    void change (const Controls&);
    void setTone (double progress);
    void setTolerance (double signal, double power);
    void moveChannels();
    circuit::Supply<4>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;        // B+1 to B+4

    circuit::MultiSection<13, 9, 4, Triode, TriodeGrid, TriodeGrid, TriodeGrid> first;     // V1a, and all up to R26 and the grids of V2b, V2a and V1b
    circuit::MultiSection<6, 3, 3, Triode, Triode> fourth;                       // V1b with V2a, for channel Four
    circuit::MultiSection<3, 3, 3, Triode> second;                               // V2b
    circuit::MultiSection<2, 3, 3, Triode> gain;                                 // V2a, for channel Three
    circuit::MultiSection<12, 4, 2, Triode, Triode, TriodeGrid> tone;            // V3, tone controls, Volume
    circuit::MultiSection<3, 4, 3, Triode, Triode, TriodeGrid> send;             // V4, effects loop
    circuit::MultiSection<3, 5, 3, Triode, TriodeGrid> back;                     // V6a, Master
    circuit::LongTail<8> inverter;                                               // V7
    circuit::OutputStage output;                                                 // V8 to V11
    circuit::Supply<4> supply;

    std::array<int, 4> gains {};
    int bright1 = 0, bright2 = 0;
    int trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, volumeTop = 0, volumeBottom = 0, mixOwn = 0, mixOthers = 0;
    int master = 0, presence = 0, deep = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What the channel that is on puts into the part behind V3. When another one is switched on, this glides there. */
    struct Stack { double treble, middle, bass, volume, own, others; };
    Stack shown {}, before {}, wanted {};
    double glide = 1.0;                             // 1: arrived
    int untilGlide = 0;

    size_t channel = 0;
    std::array<double, 4> level {};                 // how far each channel is switched on
    double levelStep = 0.0;

    /** Tubes that only some channels need go to their resting state when these are off. How many steps they still run. */
    enum Sleeper { v1bAwake, v2bAwake, v2aAwake };
    std::array<int, 3> awake {};
    int awakeFor = 0;

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. A tube that gets its
        signal from two sections looks a little different to each. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v1b, v2b, v2aThree, v4a, v6a, v7;
        Pair tail, feedback, grid3a;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
    Pair v2aAtRest { 0.0 };
};
}
