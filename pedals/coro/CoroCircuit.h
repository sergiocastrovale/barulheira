#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss CE-2 with an MN3007, part numbers as in the drawing by Boss.

    Treble goes up at the input and down again in the mixer at the output. Between them runs the signal as it is, and once
    more through a delay chip with a filter on either side. A slow triangle moves the clock of the chip.
    Volts in, volts out. tests/spice/coro.py holds the same circuit for ngspice.
*/
class CoroCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives
    struct Controls { double rate, depth; };            // knobs 0...1

    CoroCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = front.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), bias = n.supply (biasVolts);
            const auto a = n.node(), base = n.node(), emitter = n.node(), b = n.node(), c = n.node(), minus = n.node(), out = n.node();
            n.capacitor (in, a, 47.0e-9);               // C1
            n.resistor (a, base, 1.0e3);                // R1
            n.resistor (base, bias, 470.0e3);           // R2
            follower (n, base, emitter, vcc);           // Q1, R3
            n.capacitor (emitter, b, 470.0e-9);         // C2
            n.resistor (b, minus, 47.0e3);              // R4
            n.capacitor (b, c, 6.8e-9);                 // C3
            n.resistor (c, minus, 10.0e3);              // R5
            n.resistor (minus, out, 47.0e3);            // R6
            n.capacitor (minus, out, 100.0e-12);        // C4
            n.opAmp (bias, minus, out, bandwidth);      // IC1
            n.output (out);
        }
        {
            auto& n = before.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), bias = n.supply (biasVolts), a = n.node(), emitter = n.node();
            n.capacitor (in, a, 33.0e-9);               // C5
            n.resistor (a, bias, 100.0e3);              // R8
            lowpass (n, a, emitter, vcc);               // R9...R12, C6...C8, Q2
            n.output (emitter);
        }
        {
            auto& n = mixer.net;
            const auto chipOut = n.input(), dry = n.input(), vcc = n.supply (supplyVolts), bias = n.supply (biasVolts);
            const auto a = n.node(), emitter = n.node(), wet = n.node(), sum = n.node(), c = n.node(), mixed = n.node(), d = n.node(), out = n.node();
            n.capacitor (chipOut, a, 33.0e-9);          // C10
            n.resistor (a, bias, 330.0e3);              // R15
            lowpass (n, a, emitter, vcc);               // R16...R19, C11...C13, Q3
            n.capacitor (emitter, wet, 33.0e-9);        // C14
            n.resistor (wet, bias, 1.0e6);              // R20
            n.resistor (wet, sum, 47.0e3 + 300.0);      // R22 and Q9, which is switched on
            n.resistor (dry, sum, 47.0e3);              // R21
            n.resistor (sum, mixed, 47.0e3);            // R24
            n.capacitor (sum, mixed, 100.0e-12);        // C16
            n.capacitor (sum, c, 6.8e-9);               // C15
            n.resistor (c, mixed, 10.0e3);              // R23
            n.opAmp (bias, sum, mixed, bandwidth);      // IC1
            n.resistor (mixed, d, 470.0);               // R25
            n.capacitor (d, out, 1.0e-6);               // C17
            n.resistor (out, ground, 100.0e3);          // R26
            n.output (out);
        }
        {
            auto& n = control.net;
            const auto wave = n.input(), vcc = n.supply (chipVolts), half = n.supply (0.5 * supplyVolts);
            const auto wiper = n.node(), base = n.node(), emitter = n.node(), middle = n.node();
            depthTop = n.resistor (wave, wiper, 50.0e3);    // VR2
            depthBottom = n.resistor (wiper, half, 50.0e3);
            n.resistor (wiper, base, 220.0e3);          // R35
            n.capacitor (base, ground, 10.0e-9);        // C21
            transistor (n, base, emitter, vcc);         // Q4
            n.resistor (emitter, middle, 4.7e3);        // R36
            n.resistor (middle, ground, 4.7e3);         // R37
            n.output (middle);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        stepsPerSecond = sampleRate;
        set (c);
        const auto dry = front.prepare (sampleRate, 0.0);
        chipBias = before.prepare (sampleRate, dry);
        mixer.prepare (sampleRate, { dsp::circuit::Pair (0.0), dsp::circuit::Pair (dry) });
        restingVolts = control.prepare (sampleRate / clockInterval, 0.5 * supplyVolts);
        reset (c);
    }

    /** Afterwards the triangle starts in the middle and falls. */
    void reset (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.reset(); });
        control.reset();
        chip.reset();
        triangle = 0.0;
        direction = -1.0;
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
            controlVolts = control.process (Pair (0.5 * supplyVolts + moveTriangle (clockInterval / stepsPerSecond))).largest();
            nextTicks = chipSamples();
            perStep = (nextTicks - ticks) * (1.0 / clockInterval);
        }

        ticks += perStep;
        const auto dry = front.process (volts);
        return mixer.process ({ chip.process (bend (before.process (dry) - Pair (chipBias)), ticks), dry })[0];
    }

    /** What the chip does to a voltage. From the curves of its data sheet for a supply of 8.9 V: 1 % of distortion at 0.46 V,
        2.5 % at 0.91 V (both effective), and 0.4 dB of loss. */
    static dsp::circuit::Pair bend (dsp::circuit::Pair x)
    {
        using dsp::circuit::Pair;
        const auto uneven = x * (Pair (1.0) + Pair (0.03) * x), r = uneven * Pair (1.0 / 1.378), r2 = r * r, r4 = r2 * r2;
        return uneven * Pair (0.955) / sqrt (sqrt (sqrt (Pair (1.0) + r4 * r4)));
    }

    /** For tests: the clock stands still at this delay in seconds. 0: it moves again. */
    void holdDelay (double seconds)                     { held = seconds; }
    /** For tests: seconds that the chip delays now, and the voltage that sets its clock. */
    double getDelay() const                             { return (chipLength / ticks + calculation) / stepsPerSecond; }
    double getControl() const                           { return controlVolts; }

    template <typename Function>
    void forAll (Function&& f)                          { f (front); f (before); f (mixer); }

private:
    static void transistor (dsp::circuit::Netlist& n, int base, int emitter, int vcc)
    {
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, vcc, vcc, emitter);               // collector current
    }

    static void follower (dsp::circuit::Netlist& n, int base, int emitter, int vcc)
    {
        transistor (n, base, emitter, vcc);
        n.resistor (emitter, dsp::circuit::Netlist::ground, 10.0e3);
    }

    /** Third order, 6.6 kHz, the same before and after the chip. */
    static void lowpass (dsp::circuit::Netlist& n, int in, int emitter, int vcc)
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        const auto a = n.node(), b = n.node(), base = n.node();
        n.resistor (in, a, 10.0e3);
        n.capacitor (a, ground, 3.3e-9);
        n.resistor (a, b, 10.0e3);
        n.capacitor (b, emitter, 8.2e-9);
        n.resistor (b, base, 10.0e3);
        n.capacitor (base, ground, 470.0e-12);
        follower (n, base, emitter, vcc);
    }

    void set (const Controls& c)
    {
        // VR1 takes a share of the square wave, R31 is below it. R32 and C19 turn it into a slope.
        const auto below = 100.0e3 * c.rate + 10.0e3, above = 100.0e3 * (1.0 - c.rate), whole = above + below;
        slope = square * below / whole / ((1.0e6 + above * below / whole) * 100.0e-9);
        control.setOhms (depthTop, 100.0e3 * (1.0 - c.depth));
        control.setOhms (depthBottom, 100.0e3 * c.depth);
    }

    /** IC2: one half stays at an end of its range until R29 and R30 tip it over, the other half integrates that.
        Returns volts from the middle of the supply. */
    double moveTriangle (double seconds)
    {
        constexpr auto turn = square * 33.0e3 / 47.0e3;                 // R29, R30
        triangle += direction * slope * seconds;

        if (std::abs (triangle) > turn && triangle * direction > 0.0)
        {
            triangle = direction * juce::jmax (0.0, 2.0 * turn - std::abs (triangle));
            direction = -direction;
        }

        return triangle;
    }

    /** How many samples the chip takes per step. D1 fills C22 as far as the control voltage allows, and R38 does the rest until
        IC4 turns over and Q5 empties it. IC4 divides by two. The form and two of the numbers come from a simulation of these parts
        (tests/spice/coro_clock.py). The last one makes the clock run at the 110 kHz that somebody measured with Depth at zero. */
    double chipSamples() const
    {
        const auto period = 2.0 * (7.18e-6 * std::log ((chipVolts + 0.81 - controlVolts) / (0.5 * chipVolts)) + 0.406e-6);
        const auto seconds = held > 0.0 ? held : chipLength * period;
        return chipLength / (seconds * stepsPerSecond - calculation);
    }

    using Limit = dsp::circuit::OutputLimit;
    using Bjt = dsp::circuit::Bjt;

    static constexpr double supplyVolts = 9.0, chipVolts = 8.9;     // R52 takes the difference
    static constexpr double biasVolts = 5.7;                        // from VR3, which has to be set for the least distortion of the chip
    static constexpr double bandwidth = 3.0e6;                      // uPC4558
    static constexpr double square = 3.3;                           // how far a TL022 gets from the middle of 9 V
    static constexpr double calculation = 1.5;                      // steps that the calculation of the chip itself takes
    static constexpr int chipLength = 512, clockInterval = 16;                          // two of its 1024 stages hold one sample

    static inline const Limit rails { 0.0, supplyVolts, 1.16 };                             // uPC4558
    static inline const Bjt npn { 2.0e-14, 300.0, 1.0, 100.0 };                         // 2SC732, 2SC945

    dsp::circuit::Section<5, Bjt, Limit> front { npn, rails };
    dsp::circuit::Section<4, Bjt> before { npn };
    dsp::circuit::MultiSection<9, 2, 1, Bjt, Limit> mixer { npn, rails };
    dsp::circuit::Section<1, Bjt> control { npn };
    dsp::circuit::BucketBrigade chip { chipLength, 0.068 };                             // MN3007

    double stepsPerSecond = wantedRate, chipBias = 0.0, held = 0.0;
    double triangle = 0.0, direction = -1.0, slope = 1.0, restingVolts = 0.0, controlVolts = 0.0;
    double ticks = 1.0, nextTicks = 1.0, perStep = 0.0;                                 // samples of the chip per step
    int depthTop = 0, depthBottom = 0, untilClock = 0;
};
}
