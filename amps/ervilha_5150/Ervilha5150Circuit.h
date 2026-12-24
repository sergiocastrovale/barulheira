#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Peavey 5150 of 1992, 120 watts, after Peavey's drawings (docs/amps/ervilha_5150.md).

    V1a feeds two channels, which differ up to their Pre knobs and share everything behind: V1b, V2a, V2b, V5b, V5a, the tone
    controls, one Post knob each, V3b for the effects loop, V3a, V4 as the phase inverter and four 6L6GC.
    It is cut in front of V1b, V2a, V2b, V5b, V4 and the power tubes, and behind V5b and V3b. Part names are those of the drawings.
*/
class Ervilha5150Circuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double rhythm, lead, low, middle, high, rhythmPost, leadPost, resonance, presence;
        bool leadChannel, crunch, bright;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (120.0);

    Ervilha5150Circuit();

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
        f (first); f (second); f (third); f (fourth); f (fifth); f (tone); f (last); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void change (const Controls&);
    void setSwitches();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4;       // the last three: V3, V2, V1

    circuit::MultiSection<13, 4, 1, Triode, TriodeGrid> first;                   // V1a, both Pre knobs
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> second;                   // V1b
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> third;                    // V2a
    circuit::MultiSection<3, 4, 3, Triode, TriodeGrid> fourth;                   // V2b
    circuit::MultiSection<1, 2, 2, Triode> fifth;                                // V5b
    circuit::MultiSection<10, 2, 1, Triode, Triode> tone;                        // V5a, tone controls, both Post knobs, V3b
    circuit::MultiSection<8, 5, 1, Triode, TriodeGrid> last;                     // V3a
    circuit::LongTail<7> inverter;                                               // V4
    circuit::OutputStage output;                                                 // V5 to V8, the power tubes
    circuit::Supply<5> supply;

    int rhythmTop = 0, rhythmBottom = 0, leadTop = 0, leadBottom = 0;
    int lowOhms = 0, middleTop = 0, middleBottom = 0, highTop = 0, highBottom = 0;
    std::array<int, 2> postTop {}, postBottom {};                                // Rhythm, Lead
    int resonance = 0, presence = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** A relay, or a switch at the front. It glides within 10 ms, which stands for the circuit that mutes the real amp meanwhile. */
    struct Contacts { double now = 0.0, wanted = 0.0; };
    enum { leadRelay, crunchRelay, brightSwitch };
    std::array<Contacts, 3> contacts;
    double contactStep = 0.0;
    int untilContacts = 0;

    int k2aRhythm = 0, k2aLead = 0, k4aClean = 0, k4aCrunch = 0, k4b = 0, s1c = 0, k1a = 0, k1b = 0, k2bRhythm = 0, k2bLead = 0;

    /** What the sections know of each other, one step late. */
    struct Memory
    {
        Pair v1Cathode, v1Plate, v2aCathode, v2aPlate, v2bCathode, v2bPlate, v5Cathode, v5Plate, v4Cathode, v4Plate, v4Tail;
        Pair feedback;
    };

    Memory now {}, resting {};
};
}
