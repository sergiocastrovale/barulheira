#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Carvin Legacy VL100, 100 watts, after the factory drawing 30-32101 D of 1999 (docs/amps/carvao_legado.md).

    V1b feeds two channels. Lead: Drive, V1a, V2b, V2a, tone controls, Volume, Presence. Clean: tone controls, Volume, V3b. A
    relay leads one of them on: past the springs and the effects loop to V3a, the phase inverter V5 and four EL34.
    It is cut in front of every tube but the first. The channel that is not in use sleeps. Part names are those of the drawing.
*/
class CarvaoLegadoCircuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double drive, volume, bass, middle, treble, presence;           // Lead channel
        double cleanVolume, cleanBass, cleanMiddle, cleanTreble;
        bool cleanPresence;
        double reverb;
        bool lead;
        const circuit::SpeakerLoad* speaker;                            // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (100.0);

    CarvaoLegadoCircuit();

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
        f (first); f (second); f (third); f (fourth); f (clean); f (lift); f (inverter.section); f (output.section);
        springs.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    /** V4b, the tank and V4a. A plate drives the tank without a transformer. The springs carry only low frequencies, so all of it
        runs at a quarter of the rate it is called with. */
    class Springs
    {
    public:
        Springs();

        void prepare (double sampleRate, Pair send, Pair driverSupply, Pair recoverySupply, double knob);
        void reset();
        void setKnob (double knob)                      { turn (knob); recovery.refresh(); }
        Pair process (Pair send, Pair driverSupply, Pair recoverySupply);

        Pair driverCurrent() const                      { return drivers; }
        Pair recoveryCurrent() const                    { return recoveries; }

        template <typename Function>
        void forAll (Function&& f)                      { f (driver); f (recovery); }

    private:
        static constexpr int slowdown = 4;

        void turn (double knob);

        circuit::MultiSection<5, 2, 1, Triode> driver;
        circuit::MultiSection<5, 2, 1, Triode> recovery;
        SpringTank tank;
        int knobTop = 0, knobBottom = 0, phase = 0;
        Pair collected { 0.0 }, now { 0.0 }, step { 0.0 }, drivers { 0.0 }, recoveries { 0.0 }, restingDrivers { 0.0 }, restingRecoveries { 0.0 };
    };

    void draw();
    void change (const Controls&);
    void setMute (size_t channel, bool);
    void sleep (size_t channel);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    enum Supplies : size_t { anodes, screens, late, early };            // of the power tubes, their screens, C and D on the drawing
    enum Channels : size_t { cleanChannel, leadChannel };

    circuit::MultiSection<13, 6, 2, Triode, TriodeGrid, TriodeGrid> first;      // V1b, and all up to the grids of V3b and V1a
    circuit::MultiSection<6, 4, 3, Triode, TriodeGrid> second;                  // V1a
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> third;                   // V2b
    circuit::MultiSection<10, 3, 4, Triode> fourth;                             // V2a and the tone controls of Lead
    circuit::MultiSection<2, 3, 4, Triode> clean;                               // V3b
    circuit::MultiSection<5, 3, 1, Triode> lift;                                // the transistor of the effects loop, V3a
    Springs springs;                                                            // V4
    circuit::LongTail<8> inverter;                                              // V5
    circuit::OutputStage output;                                                // V6 to V9
    circuit::Supply<4> supply;

    int driveTop = 0, driveBottom = 0, cleanBassTop = 0, cleanBassBottom = 0, cleanMiddle = 0, cleanTrebleTop = 0, cleanTrebleBottom = 0;
    int cleanBright = 0, cleanVolumeTop = 0, cleanVolumeBottom = 0, bassTop = 0, bassBottom = 0, middle = 0, trebleTop = 0, trebleBottom = 0;
    int volumeTop = 0, volumeBottom = 0, presence = 0, leadIn = 0, leadToGround = 0;
    std::array<int, 2> wetOhms {};
    const circuit::SpeakerLoad* speaker = nullptr;

    /** Lets a channel in and out without a click, and tells when it has nothing left to say. */
    struct Door { double level; int stillAwake; };
    std::array<Door, 2> doors {};
    size_t open = 0;
    double doorStep = 0.0;
    int awakeFor = 0;

    struct Tube { Pair cathode, plate; };

    /** What the sections know of each other, one step late. Tubes as NextGrid makes them. */
    struct Memory
    {
        std::array<Tube, 2> tubes;                      // V3b and V1a
        Tube v2b, v2a;
        std::array<Pair, 2> grids;                      // of V3b and V1a
        Pair gridV2b, gridV2a;
        std::array<Pair, 2> sends, returns;             // both channels in front of the springs, and behind the divider of 20 dB
        Pair wet, inverterGrid, feedback;
        circuit::StrongFeedback::State strong;
    };

    Memory now {}, resting {};
};
}
