#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of an Ampeg B-15NC, after the maker's drawing of January 1965 (docs/amps/amparo_b15.md).

    Two equal channels, each with a tube, the volume knob, a second tube and tone controls that only take away. Both end at the
    grid of the phase inverter, so the one without a guitar is a load for the other. The first half of the inverter feeds the
    second half, which gets the difference between both sides and so balances them. Then two 6L6GC that share one resistor under
    their cathodes. It is cut in front of the second tube, of the inverter and of the power tubes.
*/
class AmparoB15Circuit
{
public:
    /** The first two are channel 1. The one for a guitar gets a third less. */
    enum Input { guitar, bass, instrument };

    struct Channel
    {
        double volume, treble, bass;                    // 0 to 1
        bool operator== (const Channel&) const = default;
    };

    struct Controls
    {
        std::array<Channel, 2> channels;
        int input;
        const circuit::SpeakerLoad* speaker;            // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (25.0);

    AmparoB15Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the bass in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, the cathodes of the power tubes, and the current of one of them with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double cathodes, amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (inverter); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, early };            // power tubes, their screens, the inverter, both channels

    /** Where the resistors of one channel's tone knobs are. */
    struct Knobs { int bassTop = 0, bassBottom = 0, trebleTop = 0, trebleBottom = 0; };

    void draw();
    static Knobs drawTone (circuit::Netlist&, int from, int mixed);
    void turn (const Controls&);
    void setSwitches();
    void setTone (const Knobs&, const Channel&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;
    Pair cathodeCurrent() const;

    circuit::MultiSection<3, 4, 1, Triode, circuit::TriodeGrid> first;              // the first tube of the channel in use, volume
    circuit::MultiSection<11, 4, 3, Triode, circuit::TriodeGrid> second;            // its second tube, and the tone controls of both channels
    circuit::MultiSection<6, 4, 4, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> inverter;        // V3
    circuit::OutputStage output;                                                    // V4 and V5
    circuit::Supply<4> supply;
    circuit::CathodeBias bias;

    int fromJack = 0, toGround = 0, leak = 0, volumeTop = 0, volumeBottom = 0;
    Knobs inUse, idle;
    std::array<Channel, 2> channels {};
    circuit::Glides<4, true> jacks;                                                 // the resistor in the way, two conductances, and which channel is in use
    const circuit::SpeakerLoad* speaker = nullptr;
    Pair idleAmperes { 0.0 };                                                       // of the channel without a guitar

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v1, v3;
        Pair feedback;                                                              // what comes back from the speaker
    };

    Memory memory, resting;
};
}
