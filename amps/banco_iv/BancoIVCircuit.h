#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Mesa/Boogie Mark IV, 85 watts, after Mesa's drawings of August and October 1992 (docs/amps/banco_iv.md).

    V1a feeds two sets of tone controls at once, one for both rhythm modes and one for the lead mode. V1b is next. In the rhythm modes
    it leads to V2a, in the lead mode through Lead Drive, V3a and V3b first. Then come the Master of the mode, V2b, Output Level, the
    equalizer, the phase inverter V5 and four 6L6GC in two unequal pairs. Nothing is plugged into the effects loops.
    It is cut in front of the grids of all tubes. Part names are those of the drawings.
*/
class BancoIVCircuit
{
public:
    enum Modes { rhythmOne, rhythmTwo, leadMode };

    /** What each mode has for itself. Knobs from 0 to 1. */
    struct Channel { double gain, treble, presence, master; };

    struct Controls
    {
        std::array<Channel, 3> channels;
        double bass, middle;                                        // of both rhythm modes
        double leadBass, leadMiddle, leadDrive;
        double level, reverb;
        std::array<double, 5> sliders;                              // 80, 240, 750, 2200 and 6600 Hz
        int mode;
        bool bright, fat, shift;                                    // of the first, the second and the second
        bool leadFat, leadBright, leadShift;
        bool midGain, equalizer, triode, half;                      // half: class A
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (85.0);

    BancoIVCircuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the average current of a power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)
    {
        f (first); f (rhythm); f (split); f (drive); f (boost); f (third); f (last);
        f (equalizer); f (entry); f (inverter.section); f (outer); f (output.section);
        springs.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;
    using NextGrid = circuit::NextGrid;

    /** All that a relay, an optocoupler or a pull switch switches. */
    struct Path
    {
        int mode;
        bool voice, shift, bright, midGain, equalizer, triode, half;    // voice: Bright of the first mode, Fat of the others
        bool operator== (const Path&) const = default;
    };

    struct Stack { int trebleTop, trebleBottom, bass, middle; };

    static Path pathOf (const Controls&);
    void drawFirst();
    void drawLead();
    void drawLast();
    void drawPower();
    void change (const Controls&);
    void changePath();
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;

    static constexpr size_t anodes = 0, screens = 1, late = 2, early = 3;        // A, B, C, D

    circuit::MultiSection<12, 4, 1, Triode, TriodeGrid> first;                   // V1a, all tone controls and Gains
    circuit::MultiSection<5, 4, 3, Triode, TriodeGrid> rhythm;                   // V1b in the rhythm modes
    circuit::MultiSection<5, 5, 4, Triode, TriodeGrid> split;                    // V1b and Lead Drive in the lead mode
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> drive;                    // V3a
    circuit::MultiSection<7, 5, 3, Triode, TriodeGrid> boost;                    // V3b
    circuit::MultiSection<4, 5, 4, Triode, TriodeGrid> third;                    // V2a and the Masters
    circuit::MultiSection<3, 2, 3, Triode, circuit::Diode> last;                 // V2b and Output Level
    circuit::MultiSection<10, 1, 1> equalizer;                                   // Q1 to Q4
    circuit::MultiSection<6, 4, 1, TriodeGrid> entry;                            // in front of V5b, with the recording output
    circuit::LongTail<10> inverter;                                              // V5
    circuit::MultiSection<2, 2, 2, circuit::PentodeGrids, circuit::PentodeGrids> outer;  // the grids of V8 and V9
    circuit::GroupedOutputStage output;
    SpringReverb springs;                                                        // V4
    circuit::Supply<4> supply;

    Stack stack {}, leadStack {};
    int treble2Top = 0, treble2Bottom = 0, shiftA = 0, fat = 0, leadFat = 0, isTwo = 0, bright = 0;
    int gain1Top = 0, gain1Bottom = 0, gain2Top = 0, gain2Bottom = 0, leadGainTop = 0, leadGainBottom = 0;
    std::array<int, 3> toV1b {};
    int past = 0, pad = 0, rhythmFarads = 0;
    int driveTop = 0, driveBottom = 0, driveFarads = 0, leadBright = 0, boostFarads = 0;
    int shiftB = 0, midGain = 0, master = 0, master1 = 0, wetOhms = 0, level = 0;
    std::array<int, 5> up {}, down {};
    int common = 0;
    int presence = 0, shiftOhms = 0, shiftFarads = 0;
    NextGrid v2a {}, v3b {};                                                     // they depend on the switches
    circuit::StrongFeedback prediction { { 0.0 }, 0.0 };                         // depends on Presence
    bool isFindingRest = false;
    const circuit::SpeakerLoad* speaker = nullptr;

    Controls wanted {};
    Path path {};
    double loudness = 1.0, loudnessStep = 0.0;      // silent for a moment while relays switch

    /** What the sections know of each other, one step late: the volts around the tube behind a cut. */
    struct Tube { Pair cathode, plate, grid; };
    static Tube seen (const NextGrid& n, const Tube& t)     { return { n.cathode (t.grid, t.cathode), n.plate (t.grid, t.plate), t.grid }; }

    struct Memory
    {
        Tube v1b, v3a, v3b, v2a, v2b, v5;
        Pair tail, wet, feedback;
        circuit::StrongFeedback::State speaker;
    };

    Memory now {}, resting {};
};
}
