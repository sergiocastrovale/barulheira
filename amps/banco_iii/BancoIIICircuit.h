#pragma once

#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of the last Mesa/Boogie Mark III, 85 watts, the one with the green stripe (docs/amps/banco_iii.md).

    V1a, the tone controls, Volume and V1b serve all modes. In the rhythm modes V1b leads to V2a, in the lead mode through Lead Drive, V3a
    and V3b first. Then come Lead Master, V2b, Master, the equalizer, the phase inverter V5 and four 6L6GC in two unequal pairs.
    The switches of the second rhythm mode and of the lead mode are independent, as on the real one. Nothing is plugged into the effects loop.
    It is cut in front of the grids of all tubes. Part names are those of the drawings.
*/
class BancoIIICircuit
{
public:
    /** Knobs from 0 to 1. */
    struct Controls
    {
        double volume, treble, bass, middle, master, leadDrive, leadMaster, reverb, presence;
        std::array<double, 5> sliders;                              // 80, 240, 750, 2200 and 6600 Hz
        bool two, lead;                                             // Rhythm 2, Lead
        bool bright, trebleShift, bassShift, deep, leadBright;
        bool equalizer, half;                                       // half: class A
        const circuit::SpeakerLoad* speaker;                        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (85.0);

    BancoIIICircuit();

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
        bool two, lead, bright, trebleShift, bassShift, deep, leadBright, equalizer, half;
        bool operator== (const Path&) const = default;
    };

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

    circuit::MultiSection<8, 4, 1, Triode, TriodeGrid> first;                    // V1a, the tone controls and Volume
    circuit::MultiSection<6, 4, 3, Triode, TriodeGrid> rhythm;                   // V1b in the rhythm modes
    circuit::MultiSection<5, 5, 4, Triode, TriodeGrid> split;                    // V1b and Lead Drive in the lead mode
    circuit::MultiSection<4, 4, 3, Triode, TriodeGrid> drive;                    // V3a
    circuit::MultiSection<8, 5, 3, Triode, TriodeGrid> boost;                    // V3b
    circuit::MultiSection<3, 5, 4, Triode, TriodeGrid> third;                    // V2a and Lead Master
    circuit::MultiSection<4, 2, 3, Triode, circuit::Diode> last;                 // V2b and Master
    circuit::MultiSection<10, 1, 1> equalizer;                                   // Q1 to Q4
    circuit::MultiSection<2, 4, 1, TriodeGrid> entry;                            // in front of V5a
    circuit::LongTail<8> inverter;                                              // V5
    circuit::MultiSection<2, 2, 2, circuit::PentodeGrids, circuit::PentodeGrids> outer;  // the grids of V8 and V9
    circuit::GroupedOutputStage output;
    SpringReverb springs;                                                        // V4
    circuit::Supply<4> supply;

    int trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, volumeTop = 0, volumeBottom = 0;
    int bassShift = 0, trebleShift = 0, bright = 0;
    int rhythmRelay = 0, boostRelay = 0, rhythmFarads = 0;
    int driveTop = 0, driveBottom = 0, driveFarads = 0, leadBright = 0, boostFarads = 0;
    int bypass = 0, leadMaster = 0, shunt = 0, wetOhms = 0, deep = 0, master = 0;
    std::array<int, 5> up {}, down {};
    int common = 0;
    int presence = 0;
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
