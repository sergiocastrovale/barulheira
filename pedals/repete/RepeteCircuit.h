#pragma once

#include "dsp/Compander.h"
#include "dsp/DigitalMemory.h"
#include "dsp/Glides.h"
#include "dsp/Limit.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss DD-2, which is that of the first DD-3, part numbers as in the service notes by Boss. Volts in, volts out.

    Treble goes up at the input. The filters and a compressor follow, then the converters and the memory, then a filter and the
    expander. Knobs, feedback and mixer are analog. D.TIME moves the clock of the memory, by which the pitch bends, and
    MODE chooses how much of the memory is used. tests/spice/repete.py holds the same circuit for ngspice, and
    tests/spice/repete_clock.py the clock.
*/
class RepeteCircuit
{
public:
    using Pair = dsp::circuit::Pair;

    static constexpr bool neverRests = true;            // the expander takes its time, and the memory may hold something
    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives

    struct Controls
    {
        double level, feedback;                         // knobs 0...1
        double delay;                                   // seconds, see seconds()
        int mode;                                       // 0...3: S, M, L, HOLD
        bool hold;                                      // only counts at HOLD: the footswitch is down
        bool twoCables;                                 // left: the MONO jack, right: DIRECT
    };

    RepeteCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = front.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (halfVolts);
            const auto a = n.node(), gate = n.node(), source = n.node(), emitter = n.node(), b = n.node(), c = n.node(), minus = n.node(), out = n.node(), direct = n.node();
            n.resistor (in, a, 10.0e3);                 // R1
            n.capacitor (a, gate, 27.0e-9);             // C1
            n.resistor (gate, half, 1.0e6);             // R2
            n.port (gate, source, vcc, source);         // Q1
            n.resistor (source, ground, 33.0e3);        // R3
            follower (n, source, emitter, vcc);         // Q2, R4
            n.capacitor (emitter, b, 1.0e-6);           // C2
            n.resistor (b, minus, 47.0e3);              // R7
            n.capacitor (b, c, 4.7e-9);                 // C4
            n.resistor (c, minus, 10.0e3);              // R8
            n.resistor (minus, out, 33.0e3);            // R12
            n.capacitor (minus, out, 33.0e-12);         // C5
            n.opAmp (half, minus, out, bandwidth);      // IC1b
            n.capacitor (emitter, direct, 1.0e-6);      // C3
            n.resistor (direct, ground, 100.0e3);       // R5
            n.output (out);
            n.output (direct);                          // DIRECT
        }
        {
            auto& n = before.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts);
            const auto first = lowpass (n, in, vcc, 4.7e-9, 2.7e-9);            // R9...R11, C8, C9, Q3
            const auto second = lowpass (n, first, vcc, 6.8e-9, 470.0e-12);     // R20...R22, C14, C15, Q4
            n.output (lowpass (n, second, vcc, 18.0e-9, 220.0e-12));            // R23...R25, C16, C17, Q6
        }
        {
            auto& n = after.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (halfVolts), a = n.node(), b = n.node(), pins = n.node();
            n.capacitor (in, a, 1.0e-6);                // C39
            n.resistor (a, half, 330.0e3);              // R50
            const auto first = lowpass (n, a, vcc, 2.7e-9, 1.2e-9);             // R47...R49, C37, C38, Q10
            const auto second = lowpass (n, first, vcc, 6.8e-9, 150.0e-12);     // R44...R46, C35, C36, Q9
            n.capacitor (second, b, 10.0e-6);           // C34
            n.resistor (b, pins, 2.7e3);                // R40 of the expander
            n.resistor (pins, ground, pinOhms);
            n.output (pins);
        }
        {
            // The amplifier inside the second half of the NE570.
            auto& n = darken.net;
            const auto in = n.input(), minus = n.node(), a = n.node(), out = n.node();
            n.resistor (in, minus, 47.0e3);             // only here to turn volts into a current
            n.resistor (minus, out, 47.0e3);            // R42
            n.capacitor (minus, a, 2.7e-9);             // C20
            n.resistor (a, out, 22.0e3);                // R41
            n.idealOpAmp (ground, minus, out);
            n.output (ground, out);
        }
        {
            auto& n = mixer.net;
            const auto wet = n.input(), filtered = n.input(), dry = n.input(), half = n.supply (halfVolts);

            // Q8 and the two pots, side by side.
            const auto a = n.node(), top = n.node(), back = n.node(), loud = n.node();
            n.capacitor (wet, a, 1.0e-6);              // C29
            n.resistor (a, half, 500.0e3);              // R37, R38
            n.capacitor (a, top, 1.0e-6);               // C28
            feedbackTop = n.resistor (top, back, 25.0e3);       // VR2
            feedbackBottom = n.resistor (back, ground, 25.0e3);
            levelTop = n.resistor (top, loud, 25.0e3);          // VR3
            levelBottom = n.resistor (loud, ground, 25.0e3);

            // What flows into the first half of the NE570. Again treble goes up.
            const auto b = n.node(), c = n.node(), d = n.node(), e = n.node(), sum = n.node(), current = n.node();
            n.capacitor (filtered, b, 10.0e-6);         // C18
            n.resistor (b, sum, 47.0e3);                // R28
            n.capacitor (b, c, 2.7e-9);                 // C19
            n.resistor (c, sum, 22.0e3);                // R29
            n.capacitor (back, d, 1.0e-6);              // C26
            n.resistor (d, sum, 47.0e3);                // R33
            n.capacitor (d, e, 2.7e-9);                 // C25
            n.resistor (e, sum, 22.0e3);                // R31
            n.resistor (sum, current, 47.0e3);          // only here to turn the current into volts
            n.idealOpAmp (ground, sum, current);
            n.output (ground, current);

            const auto f = n.node(), minus = n.node(), g = n.node(), mixed = n.node(), out = n.node();
            n.resistor (dry, minus, 33.0e3 + 300.0);    // R13 and Q5
            n.capacitor (loud, f, 1.0e-6);              // C13
            n.resistor (f, minus, 33.0e3);              // R14
            n.resistor (minus, mixed, 47.0e3);          // R16
            n.capacitor (minus, mixed, 33.0e-12);       // C12
            n.capacitor (minus, g, 4.7e-9);             // C10
            n.resistor (g, mixed, 10.0e3);              // R15
            n.opAmp (half, minus, mixed, bandwidth);    // IC1a
            n.capacitor (mixed, out, 1.0e-6);           // C11
            n.resistor (out, ground, 100.0e3);          // R18
            n.output (out);
        }
    }

    /** Delay for a position of D.TIME. The clock of the converters goes from 82.5 to 20 kHz, so says the calibration, and MODE uses 1024,
        4096 or 16384 samples. The pot, 10k audio, only makes a voltage for the clock: tests/spice/repete_clock.py. */
    static double seconds (double knob, int mode)
    {
        constexpr std::array megahertz { 5.18, 4.67, 4.24, 3.81, 3.35, 2.86, 2.33, 1.91, 1.62, 1.42, 1.28 };       // every tenth of the pot
        const auto place = 10.0 * dsp::circuit::audioTaper (juce::jlimit (0.0, 1.0, knob));
        const auto i = (size_t) juce::jmin (9, (int) place);
        const auto speed = megahertz[i] + (place - (double) i) * (megahertz[i + 1] - megahertz[i]);
        return samples (mode) / (slowest + (fastest - slowest) * (speed - megahertz.back()) / (megahertz.front() - megahertz.back()));
    }

    void prepare (double sampleRate, const Controls& c)
    {
        stepsPerSecond = sampleRate;
        routes.prepare (sampleRate);
        compressor.prepare (sampleRate);
        expander.prepare (sampleRate);
        aim (c);
        const auto entry = front.prepare (sampleRate, { Pair (0.0) });
        dryRest = entry[0];
        const auto filtered = Pair (before.prepare (sampleRate, dryRest.largest()));
        after.prepare (sampleRate, 0.0);
        darken.prepare (sampleRate, 0.0);
        mixer.prepare (sampleRate, { Pair (0.0), filtered, dryRest });
        reset (c);
    }

    void reset (const Controls& c)
    {
        aim (c);
        routes.jump();
        forAll ([] (auto& s) { s.refresh(); s.reset(); });
        compressor.reset();
        expander.reset();
        memory.reset (samples (c.mode), holds (c));
        played = echo = Pair (0.0);
    }

    void setControls (const Controls& c)                { aim (c); mixer.refresh(); }

    Pair process (Pair volts)
    {
        routes.process();
        const auto [dry, direct] = front.process ({ volts });
        const auto [entering, mixed] = mixer.process ({ echo * Pair (routes[wetToMixer]), before.process (dry), dryRest + (dry - dryRest) * Pair (routes[dryToMixer]) });

        // The compressor hears its own output through R40, and so does the cell that sets its gain. Both turn the signal around, and
        // so does the expander.
        const auto compressed = compressor.compress (entering, 47.0e3 * heard * heard, amplifierRoom);
        played = memory.process (min (max (compressed, Pair (converterLowest)), Pair (converterHighest)), clockHertz / stepsPerSecond);
        echo = dsp::circuit::limited (darken.process (expander.expand (after.process (played), 47.0e3, 1.0e3)), expanderRoom);

        return crossed (mixed, mixed * Pair (1.0 - routes[directToRight]) + direct * Pair (routes[directToRight]));
    }

    /** For tests: what comes out of the converters, in volts. */
    double getPlayed() const                            { return played.largest(); }

    template <typename Function>
    void forAll (Function&& f)                          { f (front); f (before); f (after); f (darken); f (mixer); }

private:
    enum { dryToMixer, wetToMixer, directToRight };

    static bool holds (const Controls& c)               { return c.mode == 3 && c.hold; }
    static int samples (int mode)                       { return mode == 0 ? 1024 : mode == 1 ? 4096 : longest; }

    static void follower (dsp::circuit::Netlist& n, int base, int emitter, int vcc)
    {
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, vcc, vcc, emitter);               // collector current
        n.resistor (emitter, dsp::circuit::Netlist::ground, 10.0e3);
    }

    /** Sallen and Key's filter around a transistor. Returns its emitter. */
    static int lowpass (dsp::circuit::Netlist& n, int in, int vcc, double back, double down)
    {
        const auto a = n.node(), base = n.node(), emitter = n.node();
        n.resistor (in, a, 10.0e3);
        n.resistor (a, base, 10.0e3);
        n.capacitor (a, emitter, back);
        n.capacitor (base, dsp::circuit::Netlist::ground, down);
        follower (n, base, emitter, vcc);
        return emitter;
    }

    void aim (const Controls& c)
    {
        mixer.setOhms (feedbackTop, 50.0e3 * (1.0 - c.feedback));
        mixer.setOhms (feedbackBottom, 50.0e3 * c.feedback);
        mixer.setOhms (levelTop, 50.0e3 * (1.0 - c.level));
        mixer.setOhms (levelBottom, 50.0e3 * c.level);
        memory.set (samples (c.mode), holds (c));
        clockHertz = samples (c.mode) / (juce::jlimit (samples (c.mode) / fastest, samples (c.mode) / slowest, c.delay) - calculation / stepsPerSecond);

        // Q5 and Q8. At HOLD one only hears the plain signal until the footswitch goes down.
        const auto wet = c.mode != 3 || c.hold;
        routes.aim ({ c.twoCables && wet ? 0.0 : 1.0, wet ? 1.0 : 0.0, c.twoCables ? 1.0 : 0.0 });
    }

    using Limit = dsp::circuit::OutputLimit;
    using Bjt = dsp::circuit::Bjt;

    static constexpr double supplyVolts = 9.0, halfVolts = 4.5;
    static constexpr double bandwidth = 7.0e6;                      // M5218
    static constexpr double fastest = 82500.0, slowest = 20000.0;   // samples per second
    static constexpr int longest = 16384;                           // three memories of 64 kbit, 12 bits per sample
    static constexpr double calculation = 2.5;                      // steps that the calculation of the memory itself takes
    static constexpr double pinOhms = 20.0e3 / 3.0;                 // the two inputs of the NE570
    static constexpr double heard = pinOhms / (pinOhms + 3.3e3);    // R40 of the compressor
    static constexpr double amplifierRoom = 2.8, expanderRoom = 3.9;            // the two halves rest at 3.0 and 4.6 V

    // The ladder R73 ends in 10k, and R52 lifts it to 1.0...5.4 V. The compressor rests at 3.0 V.
    static constexpr double converterLowest = 9.0 * 10.0 / 92.0 - 3.0, converterHighest = (9.0 * 10.0 + 5.0 * 82.0) / 92.0 - 3.0;

    static inline const Limit rails { 0.0, supplyVolts, 1.16 };                         // M5218, the same as a 4558
    static inline const Bjt npn { 2.0e-14, 300.0, 1.0, 100.0 };                         // 2SC732

    dsp::circuit::MultiSection<6, 1, 2, dsp::circuit::Jfet, Bjt, Limit> front { { 0.7e-3, -1.2 }, npn, rails };        // 2SK30A-O
    dsp::circuit::Section<6, Bjt, Bjt, Bjt> before { npn, npn, npn };
    dsp::circuit::Section<6, Bjt, Bjt> after { npn, npn };
    dsp::circuit::Section<1> darken;
    dsp::circuit::MultiSection<11, 3, 2, Limit> mixer { rails };
    dsp::circuit::Compander compressor { 0.68e-6 }, expander { 0.68e-6 };
    dsp::circuit::DigitalMemory memory { longest };
    dsp::circuit::Glides<3, true> routes;

    Pair dryRest { 0.0 }, played { 0.0 }, echo { 0.0 };
    double stepsPerSecond = wantedRate, clockHertz = slowest;
    int feedbackTop = 0, feedbackBottom = 0, levelTop = 0, levelBottom = 0;
};
}
