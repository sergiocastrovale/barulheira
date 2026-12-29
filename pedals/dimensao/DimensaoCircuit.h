#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Compander.h"
#include "dsp/Glides.h"
#include "dsp/Limit.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss DC-2, part numbers as in the drawing by Boss.

    The signal is compressed, goes through two delay chips at once and is expanded again. One triangle moves both clocks, one up while
    the other goes down, so the pitch as a whole stands still. Each output gets the plain signal, more of its bass, one of the
    delayed signals, and the treble of the other output turned around. Without a plug in the second output the first one has both.
    There are no knobs, only four buttons that change how fast and how far the triangle goes.
    Volts in, volts out. tests/spice/dimensao.py holds the same circuit for ngspice, and tests/spice/dimensao_clock.py the clock.
*/
class DimensaoCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives

    struct Controls
    {
        int mode;                                       // buttons, 0...3
        bool twoCables;                                 // left: OUTPUT A, right: OUTPUT B
    };

    DimensaoCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = front.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (halfVolts);
            const auto a = n.node(), plus = n.node(), b = n.node(), minus = n.node(), first = n.node(), c = n.node();
            const auto d = n.node(), base = n.node(), emitter = n.node();
            n.resistor (in, a, 10.0e3);                 // R6
            n.capacitor (a, plus, 47.0e-9);             // C4
            n.resistor (plus, half, 1.0e6);             // R5
            const auto buffered = n.copy (plus, 1.0);   // IC1a
            n.resistor (buffered, minus, 47.0e3);       // R7
            n.capacitor (buffered, b, 4.7e-9);          // C5
            n.resistor (b, minus, 10.0e3);              // R8
            n.resistor (minus, first, 33.0e3);          // R10
            n.capacitor (minus, first, 100.0e-12);      // C8
            n.resistor (minus, c, 100.0e3 + 300.0);     // R9 and Q1, which is switched on
            n.capacitor (c, first, 1.0e-6);             // C7
            n.resistor (first, d, 68.0e3);              // R12
            n.capacitor (d, ground, 22.0e-9);           // C11
            n.resistor (d, base, 2.2e3);                // R11
            follower (n, base, emitter, vcc);           // Q2, R13
            n.opAmp (half, minus, first, bandwidth);    // IC1b
            n.output (first);
            n.output (emitter);
        }
        {
            auto& n = before.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (halfVolts), a = n.node(), emitter = n.node();
            n.capacitor (in, a, 1.0e-6);                // C17
            n.resistor (a, half, 100.0e3);              // R16
            lowpass (n, a, emitter, vcc);               // R25...R28, C20...C22, Q5
            n.output (emitter);
        }
        for (auto* section : { &behindA, &behindB })
        {
            auto& n = section->net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), a = n.node(), emitter = n.node(), out = n.node();
            n.capacitor (in, a, 22.0e-9);               // C42, C26
            n.resistor (vcc, a, 680.0e3);               // R67, R20
            n.resistor (a, ground, 680.0e3);            // R69, R21
            lowpass (n, a, emitter, vcc);               // R64...R66, R70, C43...C45, Q10 and R17...R19, R24, C23...C25, Q4
            n.capacitor (emitter, out, 10.0e-6);        // C46, C19
            n.resistor (out, ground, 20.0e3 / 3.0);     // both inputs of the NE570
            n.output (out);
        }
        {
            auto& n = mixer.net;
            const auto dry = n.input(), bass = n.input(), wetA = n.input(), wetB = n.input(), both = n.input(), half = n.supply (halfVolts);
            const auto a = n.node();
            n.capacitor (bass, a, 1.0e-6);              // C6
            n.resistor (a, half, 1.0e6);                // R89

            std::array<int, 2> minus {}, joined {}, mixed {};
            for (size_t i = 0; i < 2; ++i)
            {
                minus[i] = n.node();
                joined[i] = n.node();
                mixed[i] = n.node();
                const auto b = n.node(), c = n.node(), out = n.node();
                n.resistor (dry, minus[i], 33.0e3);             // R71, R92
                n.resistor (minus[i], mixed[i], 47.0e3);        // R75, R76
                n.capacitor (minus[i], mixed[i], 47.0e-12);     // C50, C53
                n.capacitor (minus[i], b, 4.7e-9);              // C51, C52
                n.resistor (b, mixed[i], 10.0e3);               // R74, R77
                n.opAmp (half, minus[i], mixed[i], bandwidth);  // IC12

                n.resistor (joined[i], minus[i], 300.0);        // Q11, Q12, switched on
                n.resistor (a, joined[i], 220.0e3);             // R87, R88
                n.capacitor (i == 0 ? wetA : wetB, c, 18.0e-9); // C59, C60
                n.resistor (c, joined[i], 47.0e3);              // R82, R85

                n.capacitor (mixed[i], out, 1.0e-6);            // C49, C54
                n.resistor (out, ground, 100.0e3);              // R73, R78
                n.output (out);
            }

            const auto e = n.node();
            n.capacitor (both, e, 18.0e-9);             // C62, behind Q3
            n.resistor (e, joined[0], 39.0e3);          // R86

            for (size_t i = 0; i < 2; ++i)
            {
                const auto f = n.node(), g = n.node();
                n.capacitor (mixed[1 - i], f, 3.3e-9);  // C55, C58
                n.resistor (f, joined[i], 180.0e3);     // R80, R81
                n.capacitor (f, g, 1.2e-9);             // C56, C57
                n.resistor (g, joined[i], 33.0e3);      // R84, R83
            }
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        routes.prepare (sampleRate);
        compressor.prepare (sampleRate);
        expanderA.prepare (sampleRate);
        expanderB.prepare (sampleRate);
        const auto entry = front.prepare (sampleRate, { Pair (0.0) });
        dryRest = entry[0];
        chipBias = Pair (before.prepare (sampleRate, 0.0));
        behindA.prepare (sampleRate, 0.0);
        behindB.prepare (sampleRate, 0.0);
        mixer.prepare (sampleRate, { entry[0], entry[1], Pair (0.0), Pair (0.0), Pair (0.0) });
        reset (c);
    }

    /** Afterwards the triangle starts in the middle and falls. */
    void reset (const Controls& c)
    {
        setControls (c);
        routes.jump();
        forAll ([] (auto& s) { s.reset(); });
        for (auto* half : { &compressor, &expanderA, &expanderB })
            half->reset();
        chipA.reset();
        chipB.reset();
        triangle = 0.0;
        falls = true;
        ticks = nextTicks = chipSamples();
        untilClock = 0;
    }

    void setControls (const Controls& c)
    {
        // R36 and R37 with C29 and C30, and R39 with R38. The buttons put resistors across R36 and R38.
        constexpr std::array slow { 510.0e3, 510.0e3, 180.0e3 + 330.0e3 * 82.0e3 / 412.0e3, 180.0e3 };
        constexpr std::array far { 55.0e3, 33.0e3, 33.0e3 + 22.0e3 * 470.0e3 / 492.0e3, 33.0e3 + 22.0e3 * 220.0e3 / 242.0e3 };
        const auto mode = (size_t) juce::jlimit (0, 3, c.mode);
        perSecond = 1.0 / (slow[mode] * 5.0e-6);
        depth = 47.0e3 / far[mode];                     // R45
        routes.aim ({ c.twoCables ? 0.0 : 1.0 });
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilClock-- == 0)
        {
            // The triangle is slow, so it is calculated less often. The clocks move in a straight line between two of its steps.
            untilClock = clockInterval - 1;
            ticks = nextTicks;
            moveTriangle (clockInterval / stepsPerSecond);
            nextTicks = chipSamples();
            for (size_t i = 0; i < 2; ++i)
                perStep[i] = (nextTicks[i] - ticks[i]) / clockInterval;
        }

        for (size_t i = 0; i < 2; ++i)
            ticks[i] += perStep[i];
        routes.process();

        // Both halves of the compander turn the signal around, so that cancels out.
        const auto [dry, bass] = front.process ({ volts });
        const auto toChips = bend (before.process (compressor.compress (dry - dryRest, 20.0e3, rail)) - chipBias);
        const auto wetA = expanderA.expand (behindA.process (chipA.process (toChips, ticks[0])), 20.0e3, rail);
        const auto wetB = expanderB.expand (behindB.process (chipB.process (toChips, ticks[1])), 20.0e3, rail);

        const auto together = Pair (routes[0]);
        const auto [first, second] = mixer.process ({ dry, bass, wetA, wetB, wetB * together });
        return crossed (first, first * together + second * (Pair (1.0) - together));
    }

    /** What an MN3207 does to a voltage. From the curves of its data sheet for 5 V, stretched to 6.6 V: 1 % of distortion at 0.58 V
        and 2.7 % at 0.69 V (both effective), and 1 dB of gain. */
    static dsp::circuit::Pair bend (dsp::circuit::Pair x)
    {
        using dsp::circuit::Pair;
        return dsp::circuit::limited (x * (Pair (1.0) + Pair (0.0187) * x), 1.0) * Pair (1.12);
    }

    /** For tests: the clocks stand still at these delays in seconds, that of IC9 first. 0: they move again. */
    void holdDelay (std::array<double, 2> seconds)      { held = seconds; }
    /** For tests: seconds that the two chips delay now. */
    double getDelay (size_t chip = 1) const             { return (chipLength / ticks[chip] + calculation) / stepsPerSecond; }

    template <typename Function>
    void forAll (Function&& f)                          { f (front); f (before); f (behindA); f (behindB); f (mixer); }

private:
    static void follower (dsp::circuit::Netlist& n, int base, int emitter, int vcc)
    {
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, vcc, vcc, emitter);               // collector current
        n.resistor (emitter, dsp::circuit::Netlist::ground, 10.0e3);
    }

    /** Third order, about 20 kHz, the same before and after the chips. */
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
        follower (n, base, emitter, vcc);
    }

    /** IC7: one half stays at an end of its range until R33 and R35 tip it over, the other half integrates that. The ends are not
        equally far from the middle, so the triangle is not quite even. */
    void moveTriangle (double seconds)
    {
        constexpr auto up = high - middle, down = middle - low, bottom = -0.33 * up, top = 0.33 * down;
        triangle += (falls ? -up : down) * perSecond * seconds;

        // What is too much goes the other way, at the speed of that way.
        const auto beyond = falls ? bottom - triangle : triangle - top;
        if (beyond > 0.0)
        {
            triangle = falls ? bottom + beyond * down / up : top - beyond * up / down;
            falls = ! falls;
        }
    }

    /** How many samples each chip takes per step. IC5a gives its clock the triangle upside down, and IC6b turns it around for the
        other one. The lines come from a simulation of the clocks (tests/spice/dimensao_clock.py). */
    std::array<double, 2> chipSamples() const
    {
        const auto control = juce::jlimit (low, high, middle - depth * triangle), other = juce::jlimit (low, high, 2.0 * middle - control);
        const std::array milliseconds { juce::jmax (0.6, juce::jmin (2.354 * other - 3.787, 1.07 * other + 1.645)),             // R54 is 5.6k
                                        juce::jmax (0.6, juce::jmin (2.571 * control - 3.79, 1.176 * control + 1.61)) };        // R47 is 4.7k
        std::array<double, 2> samples {};
        for (size_t i = 0; i < 2; ++i)
            samples[i] = chipLength / ((held[i] > 0.0 ? held[i] : 1.0e-3 * milliseconds[i]) * stepsPerSecond - calculation);
        return samples;
    }

    using Limit = dsp::circuit::OutputLimit;
    using Bjt = dsp::circuit::Bjt;

    static constexpr double supplyVolts = 9.0, halfVolts = 4.5;
    static constexpr double bandwidth = 7.0e6;                      // M5218
    static constexpr double middle = 3.3, low = 0.6, high = 5.1;    // of the oscillator, and where a BA718 ends on 6.6 V
    static constexpr double rail = 2.8;                             // an NE570 rests at 3 V
    static constexpr double calculation = 1.5;                      // steps that the calculation of a chip itself takes
    static constexpr int chipLength = 512, clockInterval = 16;      // two of its 1024 stages hold one sample

    static inline const Limit rails { 0.0, supplyVolts, 1.16 };                         // M5218, the same as a 4558
    static inline const Bjt npn { 2.0e-14, 300.0, 1.0, 100.0 };                         // 2SC732

    dsp::circuit::MultiSection<6, 1, 2, Bjt, Limit> front { npn, rails };
    dsp::circuit::Section<4, Bjt> before { npn };
    dsp::circuit::Section<5, Bjt> behindA { npn }, behindB { npn };
    dsp::circuit::MultiSection<16, 5, 2, Limit, Limit> mixer { rails, rails };
    dsp::circuit::BucketBrigade chipA { chipLength, 0.068 }, chipB { chipLength, 0.068 };       // MN3207: IC9 and IC3
    dsp::circuit::Compander compressor { 0.47e-6 }, expanderA { 0.47e-6 }, expanderB { 0.47e-6 };
    dsp::circuit::Glides<1, true> routes;                                               // how much the first output has of the other chip

    dsp::circuit::Pair dryRest { 0.0 }, chipBias { 0.0 };
    std::array<double, 2> held { 0.0, 0.0 }, ticks { 1.0, 1.0 }, nextTicks { 1.0, 1.0 }, perStep { 0.0, 0.0 };     // samples of the chips per step
    double stepsPerSecond = wantedRate, triangle = 0.0, perSecond = 1.0, depth = 1.0;
    bool falls = true;
    int untilClock = 0;
};
}
