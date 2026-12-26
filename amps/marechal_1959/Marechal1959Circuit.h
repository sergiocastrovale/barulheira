#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 1959 Super Lead, after Marshall's drawing of the 1959SLP reissue (docs/amps/marechal_1959.md).

    Each half of V1 has a pair of jacks and a volume knob of its own, one of them bright. Both meet at V2, which drives the
    tone controls. Then come V3, the phase inverter, and four EL34. There is no master volume. It is cut in front of V2, V3
    and the power tubes. Part names are those of the drawing.
*/
class Marechal1959Circuit
{
public:
    /** Where the guitar is. The last one also has a short cable from the lower jack of channel 1 to the upper one of channel 2. */
    enum Input { high1, low1, high2, low2, both };

    struct Controls
    {
        double loudness1, loudness2, bass, middle, treble, presence;        // 0 to 1
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    Marechal1959Circuit();

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, and the current of one power tube with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (inverter.section); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    struct Tube { Pair cathode, plate; };

    enum Supplies : size_t { anodes, screens, late, middle, early };        // power tubes, their screens, V3, V2, V1
    enum Contacts : size_t { in1, ground1, in2, ground2, cable1, cable2, contacts };

    void draw();
    void turn (const Controls&);
    void setContacts();
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    circuit::MultiSection<9, 4, 1, Triode, Triode, circuit::TriodeGrid> first;      // V1, up to the grid of V2
    circuit::MultiSection<6, 5, 3, Triode, Triode, circuit::TriodeGrid> second;     // V2, tone controls
    circuit::LongTail<5> inverter;                                                  // V3
    circuit::OutputStage output;                                                    // V4 to V7
    circuit::Supply<5> supply;

    circuit::Glides<contacts, true> glides;                                         // conductances
    std::array<int, contacts> contact {};
    int upper1 = 0, lower1 = 0, upper2 = 0, lower2 = 0, trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleTop = 0, middleBottom = 0,
        presenceTop = 0, presenceBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** What one step hands over to the next one. The voltages of the tubes are those that NextGrid makes of them. */
    struct Memory
    {
        Tube v2, v3;
        Pair tail, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory memory, resting;
};
}
