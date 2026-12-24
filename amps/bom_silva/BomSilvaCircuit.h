#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Bogner Shiva with two EL34 and without reverb, after two drawings made from the amp (docs/amps/bom_silva.md).

    V1 feeds both channels. Channel 1 has its tone controls, Volume and V4a. Channel 2 has Gain, V2, V3 with its own tone
    controls and Volume. Both meet at V4b, which drives the effects loop. Then come Master, V5, the phase inverter V6 and the
    power tubes. It is cut in front of V2, V3, V4a, V4b, V6 and the power tubes. Part names are those of the drawings.
*/
class BomSilvaCircuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, treble, bass, gain, leadTreble, leadMiddle, leadBass, leadVolume, master, presence;
        bool lead, bright, leadBright, shift;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (80.0);

    BomSilvaCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the five supply voltages, and the current of one power tube in amperes, all at rest. */
    struct Rest { std::array<double, 5> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (first); f (cleanTube); f (second); f (third); f (loop); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4;

    circuit::MultiSection<12, 6, 2, Triode, TriodeGrid, TriodeGrid> first;      // V1, tone controls of channel 1, Gain
    circuit::MultiSection<2, 2, 3, Triode> cleanTube;                           // V4a
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> second;                  // V2
    circuit::MultiSection<6, 6, 3, Triode, Triode, TriodeGrid> third;           // V3, tone controls of channel 2, both Volumes meet
    circuit::MultiSection<5, 6, 4, Triode, Triode, TriodeGrid> loop;            // V4b, Master, V5
    circuit::LongTail<5> inverter;                                              // V6
    circuit::OutputStage output;
    circuit::Supply<5> supply;

    int trebleTop = 0, trebleBottom = 0, bassOhms = 0, volumeTop = 0, volumeBottom = 0, gainTop = 0, gainBottom = 0;
    int leadTrebleTop = 0, leadTrebleBottom = 0, leadBassOhms = 0, leadMiddleOhms = 0, leadVolumeTop = 0, leadVolumeBottom = 0;
    int masterTop = 0, masterBottom = 0, presenceOhms = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    enum Switched { cleanContact, leadContact, brightFarads, leadBrightFarads, shiftOhms, switchedParts };
    circuit::Glides<switchedParts> glides;
    std::array<int, switchedParts> part {};

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut, and more. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v2, v3, v4a, v4b, v6;
        Pair foot, tail, feedback;                                  // foot: of the resistor at the grid of V4b
        circuit::StrongFeedback::State speaker;
    };

    Memory memory {}, resting {};
};
}
