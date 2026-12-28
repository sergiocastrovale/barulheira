#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Sunn Beta Lead, after its service manual (docs/amps/sol_beta.md).

    Two equal channels, a spring reverb for both, and a power amplifier with transistors. The distortion comes from logic
    chips: four inverters of a 74C04 in each channel work as amplifiers and bend softly at both ends of their supply. The parts
    are cut where nothing flows back, so they need no knowledge of each other. Part names are those of channel A in the drawing.
*/
class SolBetaCircuit
{
public:
    enum Input { a, both, b };

    /** Knobs from 0 to 1. */
    struct Channel { double drive, bass, mid, treble, reverb, level; };
    struct Controls { std::array<Channel, 2> channels; double master; int input; };

    static constexpr double wantedRate = 384000.0;
    static const double fullScaleOutput;

    SolBetaCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supply of the inverters of channel A, and the output of the first one. */
    std::array<double, 2> getRest() const                           { return rest; }
    /** For tests: that supply now. */
    double getSupply() const                                        { return channels[0].supply.largest(); }

    template <typename Function>
    void forAll (Function&& f)
    {
        for (auto& c : channels)
        {
            f (c.boost); f (c.clip); f (c.last); f (c.tone);
        }
        f (toSprings); f (fromSprings); f (mixer); f (power);
    }

private:
    using Pair = circuit::Pair;
    using Limit = circuit::OutputLimit;

    /** One of the six in a 74C04, with a supply that moves and the diodes that protect its input. Ports: input - ground, and output - ground. */
    struct Inverter
    {
        static constexpr size_t ports = 2;

        explicit Inverter (double chips = 1.0);

        void evaluate (const Pair*, circuit::Slopes<2>&) const;
        void limit (Pair* next, const Pair* last) const;
        /** What it takes from the supply, with these voltages at its ports. */
        Pair draw (Pair in, Pair out) const;
        void setSupply (Pair volts)                     { supply = volts; diodes.top = volts.largest(); }

        Pair supply;
        circuit::FetChannel channel;
        circuit::Rails diodes;
    };

    /** Inverters that share a chip, and so its supply. */
    template <size_t states, typename... Devices>
    struct Chip : circuit::MultiSection<states, 1, 1, Devices...>
    {
        using circuit::MultiSection<states, 1, 1, Devices...>::MultiSection;

        /** What they take from the supply now. */
        Pair draw() const
        {
            return std::apply ([this] (const auto&... device) { size_t i = 0; auto sum = Pair (0.0); ((sum = sum + device.draw (this->voltages[i], this->voltages[i + 1]), i += 2), ...); return sum; }, this->devices);
        }

        Pair getVolts (size_t port) const               { return this->voltages[port]; }

        void setSupply (Pair volts)
        {
            std::apply ([volts] (auto&... device) { ((device.setSupply (volts)), ...); }, this->devices);
        }
    };

    struct Strip
    {
        Strip();

        void turn (const Channel&);
        Pair process (Pair in, Pair& toReverb);
        /** Moves the supply of the inverters by what they take from it. */
        void feed();
        void setSupply (Pair);
        void reset();

        circuit::MultiSection<6, 1, 1, Limit> boost;                            // IC101
        Chip<5, Inverter, Inverter, Inverter> clip;                             // the first three of IC104
        Chip<3, Inverter> last;                                                 // the fourth, Q103, Q104, IC107
        circuit::MultiSection<10, 1, 2, Limit> tone;                            // IC107, IC109, IC110
        Pair supply { 0.0 };
        Pair drawn { 0.0 };                         // sum since the supply last moved
        double seconds = 0.0;                       // between two moves of the supply
        int phase = 0;

        struct Pot { int top = 0, bottom = 0; };
        Pot driveBefore, bass, mid, treble;
        int driveWithin = 0, driveAfter = 0, driveLoad = 0, level = 0, on = 0, off = 0;
    };

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();
    Pair playSprings (Pair fromA, Pair fromB);

    static constexpr int slowdown = 8;

    std::array<Strip, 2> channels;
    circuit::MultiSection<4, 2, 1, Inverter, Inverter> toSprings;               // IC113. At an eighth of the rate
    circuit::MultiSection<5, 1, 1, Limit> fromSprings;                          // IC112. At an eighth of the rate
    circuit::MultiSection<6, 3, 1, Limit> mixer;                                // IC112
    circuit::MultiSection<4, 1, 1, Limit> power;
    SpringTank tank { SpringTank::medium };

    std::array<int, 2> sends {}, reverbs {};
    int master = 0;
    circuit::Glides<2> glides;                                                  // ohms of Q104 in each channel
    std::array<bool, 2> plays { true, true };
    std::array<double, 2> rest {};
    double rate = 0.0;

    // The springs: collected input, the output now and its step to the next value.
    std::array<Pair, 2> collected { Pair (0.0), Pair (0.0) };
    Pair sprung { 0.0 }, sprungStep { 0.0 };
    int springPhase = 0;
};
}
