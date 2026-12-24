#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Friedman BE-100, 100 watts, after a drawing of its second version from 2011 (docs/amps/frito_be_100.md).

    V1a feeds the tone controls of the clean channel and V1b, or, on the HBE channel, V2a. The BE channel goes straight to V2a.
    Then come V2b, Gain, V3 with the tone controls and Master, V4 as the phase inverter, and four EL34.
    It is cut in front of V1b, V2a, V2b, V3, V4 and the power tubes. Part names are those of the drawing.
*/
class FritoBE100Circuit
{
public:
    enum Channel { clean, be, hbe };
    enum Bright { bright220, brightOff, bright100 };
    enum Voice { dark, normal, full };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        double gain, bass, middle, treble, master, presence, cleanVolume, cleanBass, cleanTreble;
        int channel, bright, voice;
        bool fat, c45, saturation;
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    FritoBE100Circuit();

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
        f (first); f (cleanTube); f (second); f (third); f (fourth); f (inverter.section); f (output.section);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void turn (const Controls&);
    void setSwitches();
    void jumpToSwitches();
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4;       // the last three: C30, C29, C28

    circuit::MultiSection<10, 6, 2, Triode, TriodeGrid, TriodeGrid> first;       // V1a, clean tone controls
    circuit::MultiSection<2, 2, 3, Triode> cleanTube;                            // V1b
    circuit::MultiSection<5, 4, 3, Triode, TriodeGrid> second;                   // V2a, Fat, C45
    circuit::MultiSection<6, 4, 3, Triode, Triode, TriodeGrid> third;            // V2b, Gain, V3a
    circuit::MultiSection<7, 6, 2, Triode, circuit::Zeners, TriodeGrid> fourth;   // V3b, Sat, tone controls, Master
    circuit::LongTail<6> inverter;                                               // V4
    circuit::OutputStage output;                                                 // V5 to V8
    circuit::Supply<5> supply;

    int cleanTrebleTop = 0, cleanTrebleBottom = 0, cleanBassOhms = 0, cleanVolumeTop = 0, cleanVolumeBottom = 0, gainTop = 0, gainBottom = 0;
    int trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleTop = 0, middleBottom = 0, masterTop = 0, masterBottom = 0, presenceTop = 0, presenceBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    /** Everything that a switch or a relay changes. */
    enum Switched { fromGuitar, fromFirst, brightFarads, fatFarads, c45Contact, plainContact, c45Foot, leadMute, voiceFarads, darkFarads, clipper,
                    leadOut, cleanOut, switchedParts };
    circuit::Glides<switchedParts> glides;
    std::array<int, switchedParts> part {};

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut, and more. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v1b, v2a, v2b;
        Pair v3b;
        Tube v4;
        Pair tail, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory memory {}, resting {};
};
}
