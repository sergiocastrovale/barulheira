#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Glides.h"
#include "dsp/Limit.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss CH-1 with an MN3007, part numbers as in the service notes by Boss.

    Treble goes up at the input and down again in the mixer at the output. Between them runs the signal as it is, and once
    more through a delay chip with a filter on either side, an equalizer and a level. A slow triangle moves the clock of the chip.
    A plug in the second output takes the plain signal out of the first one: then the chorus only happens in the air.
    Volts in, volts out. tests/spice/mare.py holds the same circuit for ngspice.
*/
class MareCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives

    struct Controls
    {
        double level, equalizer, rate, depth;           // knobs 0...1
        bool twoCables;                                 // left: only the effect, right: the plain signal
    };

    MareCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), half = n.supply (halfVolts);
            const auto a = n.node(), plus = n.node(), out = n.node(), second = n.node();
            n.resistor (in, a, 1.0e3);                  // R1
            n.capacitor (a, plus, 47.0e-9);             // C1
            n.resistor (plus, half, 1.0e6);             // R2
            n.opAmp (plus, out, out, bandwidth);        // IC1b
            n.capacitor (out, second, 1.0e-6);          // C33
            n.resistor (second, ground, 100.0e3);       // R61
            n.output (out);
            n.output (second);                          // output B
        }
        {
            auto& n = treble.net;
            const auto in = n.input(), half = n.supply (halfVolts);
            const auto a = n.node(), b = n.node(), minus = n.node(), out = n.node();
            n.capacitor (in, a, 470.0e-9);              // C32
            n.resistor (a, minus, 47.0e3);              // R3
            n.capacitor (a, b, 6.8e-9);                 // C31
            n.resistor (b, minus, 10.0e3);              // R4
            n.resistor (minus, out, 47.0e3);            // R5
            n.capacitor (minus, out, 100.0e-12);        // C30
            n.port (minus, out);                        // D3, D4
            n.opAmp (half, minus, out, bandwidth);      // IC1a
            n.output (out);
        }
        {
            auto& n = before.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (halfVolts), a = n.node(), emitter = n.node();
            n.capacitor (in, a, 33.0e-9);               // C29
            n.resistor (a, half, 100.0e3);              // R10
            lowpass (n, a, emitter, vcc);               // R7...R9, R12, C2, C4, C5, Q3
            n.output (emitter);
        }
        {
            auto& n = behind.net;
            const auto chipOut = n.input(), vcc = n.supply (supplyVolts), half = n.supply (halfVolts);
            const auto a = n.node(), emitter = n.node(), b = n.node(), plus = n.node(), out = n.node();
            n.capacitor (chipOut, a, 33.0e-9);          // C21
            n.resistor (a, half, 330.0e3);              // R38
            lowpass (n, a, emitter, vcc);               // R32...R34, R37, C18...C20, Q10
            equalizer = n.resistor (emitter, b, 1.0e3); // R59, VR2
            n.capacitor (b, ground, 1.2e-9);            // C35
            n.capacitor (b, plus, 33.0e-9);             // C39
            n.resistor (plus, half, 1.0e6);             // R55
            n.opAmp (plus, out, out, bandwidth);        // IC5a
            n.output (out);
        }
        {
            auto& n = mixer.net;
            const auto wet = n.input(), dry = n.input(), half = n.supply (halfVolts);
            const auto a = n.node(), b = n.node(), c = n.node(), sum = n.node(), d = n.node(), mixed = n.node(), out = n.node();
            effect = n.resistor (wet, a, 1.0);          // VR1
            n.capacitor (a, b, 10.0e-6);                // C40
            n.resistor (b, half, 1.0e6);                // R49
            n.resistor (b, sum, 39.0e3 + 300.0);        // R50 and Q2, which is switched on
            n.capacitor (dry, c, 10.0e-6);              // C28
            n.resistor (c, half, 1.0e6);                // R52
            n.resistor (c, sum, 47.0e3 + 300.0);        // R53 and Q1
            n.resistor (sum, mixed, 47.0e3);            // R56
            n.capacitor (sum, mixed, 100.0e-12);        // C37
            n.capacitor (sum, d, 6.8e-9);               // C38
            n.resistor (d, mixed, 10.0e3);              // R57
            n.opAmp (half, sum, mixed, bandwidth);      // IC5b
            n.capacitor (mixed, out, 1.0e-6);           // C36
            n.resistor (out, ground, 100.0e3);          // R54
            n.output (out);
        }
        {
            auto& n = control.net;
            const auto wave = n.input(), vcc = n.supply (chipVolts), half = n.supply (halfVolts);
            const auto wiper = n.node(), base = n.node(), emitter = n.node(), middle = n.node();
            depthTop = n.resistor (wave, wiper, 50.0e3);    // VR4
            depthBottom = n.resistor (wiper, half, 50.0e3);
            n.resistor (wiper, base, 220.0e3);          // R18
            n.capacitor (base, ground, 10.0e-9);        // C9
            transistor (n, base, emitter, vcc);         // Q5
            n.resistor (emitter, middle, 4.7e3);        // R20
            n.resistor (middle, ground, 4.7e3);         // R19
            n.output (middle);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        routes.prepare (sampleRate);
        set (c);
        const auto entry = buffer.prepare (sampleRate, { Pair (0.0) });
        dryRest = Pair (treble.prepare (sampleRate, entry[0].largest()));
        chipBias = Pair (before.prepare (sampleRate, dryRest.largest()));
        const auto wetRest = behind.prepare (sampleRate, 0.0);
        mixer.prepare (sampleRate, { Pair (wetRest), dryRest });
        restingVolts = control.prepare (sampleRate / clockInterval, halfVolts);
        reset (c);
    }

    /** Afterwards the triangle starts in the middle and falls. */
    void reset (const Controls& c)
    {
        set (c);
        routes.jump();
        forAll ([] (auto& s) { s.reset(); });
        control.reset();
        chip.reset();
        triangle = 0.0;
        falls = true;
        controlVolts = restingVolts;
        ticks = nextTicks = chipSamples();
        untilClock = 0;
    }

    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); control.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilClock-- == 0)
        {
            // The triangle is slow, so it is calculated less often. The clock moves in a straight line between two of its steps.
            untilClock = clockInterval - 1;
            ticks = nextTicks;
            controlVolts = control.process (Pair (halfVolts + moveTriangle (clockInterval / stepsPerSecond))).largest();
            nextTicks = chipSamples();
            perStep = (nextTicks - ticks) * (1.0 / clockInterval);
        }

        ticks += perStep;
        routes.process();
        const auto entry = buffer.process ({ volts });
        const auto dry = treble.process (entry[0]);
        const auto wet = behind.process (chip.process (bend ((before.process (dry) - chipBias) * Pair (intoChip)), ticks));

        // Both outputs at once. Q1 takes the plain signal away from the first one, slowly enough not to click.
        const auto plain = Pair (routes[0]);
        const auto first = mixer.process ({ wet, dryRest + (dry - dryRest) * plain })[0];
        return crossed (first, first * plain + entry[1] * (Pair (1.0) - plain));
    }

    /** What the chip does to a voltage. From the curves of its data sheet for a supply of 8 V: 2.5 % of distortion at 0.76 V
        and 1 % at half of that (both effective), and 0.7 dB of loss. */
    static dsp::circuit::Pair bend (dsp::circuit::Pair x)
    {
        using dsp::circuit::Pair;
        return dsp::circuit::limited (x * (Pair (1.0) + Pair (0.036) * x), 1.146) * Pair (0.923);
    }

    /** For tests: the clock stands still at this delay in seconds. 0: it moves again. */
    void holdDelay (double seconds)                     { held = seconds; }
    /** For tests: seconds that the chip delays now, and the voltage that sets its clock. */
    double getDelay() const                             { return (chipLength / ticks + calculation) / stepsPerSecond; }
    double getControl() const                           { return controlVolts; }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (treble); f (before); f (behind); f (mixer); }

private:
    /** D3 and D4, two Zener diodes for 3 volts back to back. They do not break through at one voltage. NEC's curve and the
        diode that conducts forwards add up to the ninth power, within 0.06 V from 2 uA to 10 mA. Port: across both. */
    struct SoftZeners
    {
        static constexpr size_t ports = 1;
        static constexpr double volts = 2.72, amperes = 1.0e-3, furthest = 4.0;

        void evaluate (const dsp::circuit::Pair* v, dsp::circuit::Slopes<1>& s) const
        {
            using dsp::circuit::Pair;
            const auto x = v[0] * Pair (1.0 / volts), square = x * x, fourth = square * square, eighth = fourth * fourth * Pair (amperes);
            s.current[0] = eighth * x;
            s.slope[0][0] = eighth * Pair (9.0 / volts) + Pair (1.0e-12);
        }

        /** The supply does not reach further than this, and the first guess may be far beyond it. */
        void limit (dsp::circuit::Pair* next, const dsp::circuit::Pair*) const
        {
            next[0] = min (max (next[0], dsp::circuit::Pair (-furthest)), dsp::circuit::Pair (furthest));
        }
    };

    static void transistor (dsp::circuit::Netlist& n, int base, int emitter, int vcc)
    {
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, vcc, vcc, emitter);               // collector current
    }

    /** Third order, about 20 kHz, the same before and after the chip. */
    static void lowpass (dsp::circuit::Netlist& n, int in, int emitter, int vcc)
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        const auto a = n.node(), b = n.node(), base = n.node();
        n.resistor (in, a, 10.0e3);
        n.capacitor (a, ground, 470.0e-12);
        n.resistor (a, b, 10.0e3);
        n.capacitor (b, emitter, 1.8e-9);
        n.resistor (b, base, 10.0e3);
        n.capacitor (base, ground, 220.0e-12);
        transistor (n, base, emitter, vcc);
        n.resistor (emitter, ground, 10.0e3);
    }

    /** The left side of one pair and the right side of another. */
    static dsp::circuit::Pair crossed (dsp::circuit::Pair left, dsp::circuit::Pair right)
    {
        std::array<double, 2> l, r;
        left.store (l.data());
        right.store (r.data());
        l[1] = r[1];
        return dsp::circuit::Pair::load (l.data());
    }

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        mixer.setOhms (effect, 1.0 + 250.0e3 * audioTaper (1.0 - c.level));
        behind.setOhms (equalizer, 1.0e3 + 250.0e3 * audioTaper (1.0 - c.equalizer));
        control.setOhms (depthTop, 100.0e3 * (1.0 - c.depth));
        control.setOhms (depthBottom, 100.0e3 * c.depth);
        perSecond = 1.0 / ((15.0e3 + 250.0e3 * audioTaper (1.0 - c.rate)) * 5.0e-6);       // R46 and VR3 with C26 and C27
        routes.aim ({ c.twoCables ? 0.0 : 1.0 });
    }

    /** IC4: one half stays at an end of its range until R43 and R45 tip it over, the other half integrates that. The ends are
        not equally far from the middle, so the triangle is not quite even. Returns volts from the middle of the supply. */
    double moveTriangle (double seconds)
    {
        constexpr auto share = 33.0e3 / 47.0e3, bottom = (halfVolts - high) * share, top = (halfVolts - low) * share;
        const auto speed = (falls ? halfVolts - high : halfVolts - low) * perSecond;
        triangle += speed * seconds;

        // What is too much goes the other way, at the speed of that way.
        const auto beyond = falls ? bottom - triangle : triangle - top;
        if (beyond > 0.0)
        {
            const auto back = beyond * (falls ? (halfVolts - low) / (high - halfVolts) : (high - halfVolts) / (halfVolts - low));
            triangle = juce::jlimit (bottom, top, falls ? bottom + back : top - back);
            falls = ! falls;
        }

        return triangle;
    }

    /** How many samples the chip takes per step. The same parts as in a CE-2, on 8 volts: D6 fills C10 as far as the control
        voltage allows, and R22 does the rest until IC3 turns over and Q6 empties it. IC3 divides by two. The numbers come from a
        simulation of these parts (tests/spice/coro_clock.py). */
    double chipSamples() const
    {
        const auto period = 2.0 * (6.85e-6 * std::log ((chipVolts + 0.34 - controlVolts) / (0.5 * chipVolts)) + 1.085e-6);
        const auto seconds = held > 0.0 ? held : chipLength * period;
        return chipLength / (seconds * stepsPerSecond - calculation);
    }

    using Limit = dsp::circuit::OutputLimit;
    using Bjt = dsp::circuit::Bjt;

    static constexpr double supplyVolts = 9.0, halfVolts = 4.5, chipVolts = 8.0;       // of Q7, for the chip and its clock
    static constexpr double bandwidth = 7.0e6;                      // M5218
    static constexpr double low = 0.65, high = 7.7;                 // where an M5223 ends on 9 V
    static constexpr double intoChip = 100.0 / 104.7;               // R13, R14
    static constexpr double calculation = 1.5;                      // steps that the calculation of the chip itself takes
    static constexpr int chipLength = 512, clockInterval = 16;      // two of its 1024 stages hold one sample

    static inline const Limit rails { 0.0, supplyVolts, 1.16 };                         // M5218, the same as a 4558
    static inline const Bjt npn { 2.0e-14, 300.0, 1.0, 100.0 };                         // 2SC2240, 2SC1685

    dsp::circuit::MultiSection<3, 1, 2, Limit> buffer { rails };
    dsp::circuit::Section<4, SoftZeners, Limit> treble { SoftZeners(), rails };
    dsp::circuit::Section<4, Bjt> before { npn };
    dsp::circuit::Section<7, Bjt, Limit> behind { npn, rails };
    dsp::circuit::MultiSection<6, 2, 1, Limit> mixer { rails };
    dsp::circuit::Section<1, Bjt> control { npn };
    dsp::circuit::BucketBrigade chip { chipLength, 0.068 };                             // MN3007
    dsp::circuit::Glides<1, true> routes;                                               // how much of the plain signal the first output has

    dsp::circuit::Pair dryRest { 0.0 }, chipBias { 0.0 };
    double stepsPerSecond = wantedRate, held = 0.0;
    double triangle = 0.0, perSecond = 1.0, restingVolts = 0.0, controlVolts = 0.0;
    double ticks = 1.0, nextTicks = 1.0, perStep = 0.0;                                 // samples of the chip per step
    bool falls = true;
    int equalizer = 0, effect = 0, depthTop = 0, depthBottom = 0, untilClock = 0;
};
}
