#pragma once

#include "amps/shared/Tremolo.h"
#include "core/dsp/PowerAmp.h"
#include "core/dsp/Springs.h"

namespace barulheira::dsp
{
/** The circuit of a Silvertone 1484, about 40 watts, after the drawing in Sears' manual for the chassis 185.11040
    (docs/amps/prateado_1484.md).

    Both channels are alike: V1, tone controls, Volume, V2. Then they meet, and V3 splits the signal for two 6L6GC. Channel 2
    also has the tremolo, a light dependent resistor in front of its tone controls, and the springs, which take their signal
    in front of Volume and give it back behind V2. There is no feedback from the speaker. It is cut in front of V2, V3 and
    the power tubes. The channel without a guitar sleeps.
*/
class Prateado1484Circuit
{
public:
    struct Channel { double volume, bass, treble; };

    /** Knobs from 0 to 1. */
    struct Controls
    {
        Channel first, second;
        double reverb, speed, strength;             // of the second channel
        bool intoSecond;                            // where the guitar is
        const circuit::SpeakerLoad* speaker;        // null: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (40.0);
    static constexpr bool neverRests = true;                // for the tremolo

    Prateado1484Circuit();

    /** Works out the resting voltages of the whole amp. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the four supply voltages, and the current of one power tube's anode in amperes, all at rest. */
    struct Rest { std::array<double, 4> supply; double amperesPerTube; };
    Rest getRest() const;

    /** For tests: ohms of the light dependent resistor. */
    double getCellOhms() const                      { return 1.0 / tremolo.getSiemens(); }

    template <typename Function>
    void forAll (Function&& f)
    {
        f (channels[0]); f (channels[1]); f (mixer); f (splitter); f (output.section);
        springs.forAll (f);
    }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    /** V4a, V5 and what is known about the springs, which hang between the two plates of V5. They carry only low frequencies, so
        all of it runs at a quarter of the rate it is called with. */
    class Springs
    {
    public:
        Springs();

        void prepare (double sampleRate, Pair send, Pair early, Pair screens, double knob);
        void reset();
        void setKnob (double knob)                  { turn (knob); driver.refresh(); }
        Pair process (Pair send, Pair early, Pair screens);

        Pair earlyCurrent() const                   { return drawnEarly; }
        Pair screensCurrent() const                 { return drawnFromScreens; }

        template <typename Function>
        void forAll (Function&& f)                  { f (driver); }

    private:
        static constexpr int slowdown = 4;

        void turn (double knob);

        circuit::MultiSection<6, 3, 1, Triode, Triode, Triode> driver;
        SpringTank tank;
        int knobTop = 0, knobBottom = 0, phase = 0;
        Pair collected { 0.0 }, now { 0.0 }, step { 0.0 };
        Pair drawnEarly { 0.0 }, drawnFromScreens { 0.0 }, restingEarly { 0.0 }, restingFromScreens { 0.0 };
    };

    /** V6: a slow oscillator, and a tube that lets a neon lamp shine on a light dependent resistor. */
    class CellTremolo
    {
    public:
        CellTremolo();

        void prepare (double sampleRate, Pair screens, Pair early, double speed, double strength);
        void reset();
        void setKnobs (double speed, double strength)   { turn (speed, strength); section.refresh(); }

        /** True when the resistor has changed. Call once per sample. */
        bool process (Pair screens, Pair early);

        double getSiemens() const                   { return siemens; }
        Pair screensCurrent() const                 { return drawnFromScreens; }
        Pair earlyCurrent() const                   { return drawnEarly; }

    private:
        static constexpr int cellInterval = 8, slowdown = 64;

        void turn (double speed, double strength);
        double brightness() const;

        circuit::MultiSection<5, 3, 1, Triode, Triode, NeonLamp> section;
        int speedOhms = 0, top = 0, bottom = 0, untilStep = 0, steps = 0;
        double siemens = 0.0, resting = 0.0, target = 0.0, rising = 0.0, falling = 0.0;
        Pair drawnFromScreens { 0.0 }, drawnEarly { 0.0 };
    };

    void draw();
    void change (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;
    void wake (size_t channel);

    enum Supplies : size_t { anodes, screens, middle, early };      // C25A, C25B and C25C on the drawing are the last three

    using ChannelSection = circuit::MultiSection<7, 5, 2, Triode, TriodeGrid>;
    std::array<ChannelSection, 2> channels;                         // half of V1 each, and all up to the grid of V2
    circuit::MultiSection<3, 6, 5, Triode, Triode, Triode, TriodeGrid> mixer;      // V2, V4b
    circuit::MultiSection<7, 2, 4, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> splitter;     // V3
    circuit::OutputStage output;                                    // V7, V8
    circuit::CathodeBias shared { 1.5e3, 25.0e-6 };                 // under both halves of V1
    Springs springs;
    CellTremolo tremolo;
    circuit::Supply<4> supply;

    struct Pots { int bassTop, bassBottom, trebleTop, trebleBottom, volumeTop, volumeBottom; };
    std::array<Pots, 2> pots {};
    int cell = 0;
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
        std::array<Tube, 2> v2;
        Tube v3;
        std::array<Pair, 2> grids;                  // of V2
        Pair send, wet, gridV3;
        std::array<Pair, 2> cathodeCurrents;        // of V1
        std::array<Pair, 2> plateCurrents;
    };

    Memory now {}, resting {};
};
}
