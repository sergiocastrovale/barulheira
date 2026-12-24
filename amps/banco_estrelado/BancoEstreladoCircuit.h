#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Mesa/Boogie Lone Star after Mesa's own drawings of 2003 (docs/amps/banco_estrelado.md), with its effects loop bypassed.

    Both channels share V1b, V2 and the power amp, and have their own knobs. In the Drive position of channel 2, V1a comes in
    front of the tone controls. V1a and V1b have the same parts around them, so the section "tone" is either of them.
    When something is switched, the real amp mutes itself for a moment. This one does all its switching in that moment.
*/
class BancoEstreladoCircuit
{
public:
    /** One channel's knobs from 0 to 1. */
    struct Channel { double gain, treble, middle, bass, presence, master, reverb; };

    struct Controls
    {
        std::array<Channel, 2> channels;
        double drive;
        bool second, driveOn;
        int thick;                                                  // channel 2: 0 Normal, 1 Thick, 2 Thicker
        std::array<bool, 2> half;                                   // 50 instead of 100 watts
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    BancoEstreladoCircuit();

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
        f (drive); f (tone); f (second); f (third); f (inverter.section); f (output.section); reverb.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    /** Everything that is switched, not turned. */
    struct Switches
    {
        int channel, thick;
        bool drive, half;
        bool operator== (const Switches&) const = default;
    };

    static Switches getSwitches (const Controls&);
    void draw();
    void turn();
    void refresh();
    void setTolerance (double signal, double power);
    circuit::Supply<5>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, middle = 3, early = 4;       // A to E

    circuit::MultiSection<3, 4, 1, Triode, TriodeGrid> drive;                    // V1b, Drive
    circuit::MultiSection<8, 4, 3, Triode, TriodeGrid> tone;                     // V1a or V1b, tone controls, Gain
    circuit::MultiSection<4, 5, 4, Triode, TriodeGrid, TriodeGrid> second;       // V2b, reverb
    circuit::MultiSection<6, 5, 3, Triode, circuit::Zeners, TriodeGrid> third;   // V2a, Presence, Master
    SpringReverb reverb;                                                         // V4
    circuit::LongTail<5> inverter;                                               // V5
    circuit::OutputStage output;                                                 // V6 to V9
    circuit::Supply<5> supply;

    int trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleOhms = 0, gainTop = 0, gainBottom = 0, thickOhms = 0, thickerOhms = 0, driveTop = 0, driveBottom = 0;
    int pad = 0, wetOhms = 0, masterTop = 0, masterBottom = 0, presence = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    Controls wanted {};
    Switches now {};
    double mute = 1.0, muteStep = 0.0;              // 1: sound
    int mutedFor = 0, mutePause = 0;

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. */
    struct Tube { Pair cathode, plate; };
    struct Memory
    {
        Tube v1, v2b, v2a, v5;
        Pair tail, wet, feedback;
    };

    Memory memory {}, resting {};
};
}
