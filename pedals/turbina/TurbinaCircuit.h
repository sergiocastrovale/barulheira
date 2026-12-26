#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an MXR M152 Micro Flanger, part numbers as in MXR's own drawing 152-4001 of 1981.

    Treble goes up before the delay chip and down again in the output mixer. Regeneration takes the
    finished mix, clean signal included, back to the input. Volts in, volts out.
    tests/spice/turbina.py holds the same circuit for ngspice.
*/
class TurbinaCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives
    struct Controls { double rate, regeneration; };     // knobs 0...1

    TurbinaCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = amplifiers.net;
            const auto in = n.input(), delayed = n.input(), bias = n.supply (biasVolts);
            const auto plus = n.node(), minus = n.node(), first = n.node(), leg = n.node();
            const auto summing = n.node(), wet = n.node(), corner = n.node(), second = n.node(), out = n.node(), regen = n.node();

            n.capacitor (in, plus, 50.0e-9);                // C1. R1 is small against R2
            n.resistor (plus, bias, 1.0e6);                 // R2
            n.resistor (minus, first, 15.0e3);              // R6
            n.capacitor (minus, first, 150.0e-12);          // C3
            n.resistor (minus, leg, 1.5e3);                 // R7
            n.capacitor (leg, ground, 10.0e-9);             // C4
            n.opAmp (plus, minus, first, bandwidth);        // U1A

            n.resistor (first, summing, 150.0e3);           // R10
            n.capacitor (delayed, wet, 50.0e-9);            // C11
            n.resistor (wet, summing, 150.0e3);             // R22
            n.capacitor (summing, corner, 1.0e-9);          // C12
            n.resistor (corner, second, 15.0e3);            // R23
            n.capacitor (summing, second, 20.0e-12);        // C13
            n.resistor (summing, second, 150.0e3);          // R24
            n.opAmp (bias, summing, second, bandwidth);     // U1B
            n.capacitor (second, out, 330.0e-9);            // C14
            n.resistor (out, ground, 47.0e3);               // R25

            n.capacitor (out, regen, 5.0e-9);               // C16
            regeneration = n.resistor (regen, minus, 4.7e3);    // R8 and REGEN

            n.output (first);
            n.output (out);
        }
        {
            auto& n = before.net;
            const auto in = n.input(), a = n.node();
            n.port (in, a);                                 // three 1N914
            n.resistor (a, ground, 20.0e3);                 // R11
            lowpass (n, a);                                 // R12...R14, C5...C7, Q1
        }
        {
            auto& n = after.net;
            lowpass (n, n.input());                         // R17...R20, C8...C10, Q2
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        stepsPerSecond = sampleRate;
        set (c);
        const auto rest = amplifiers.prepare (sampleRate, { dsp::circuit::Pair (0.0), dsp::circuit::Pair (0.0) });
        chipBias = before.prepare (sampleRate, rest[0].largest());
        after.prepare (sampleRate, 0.0);
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.reset(); });
        chip.reset();
        fromChip = dsp::circuit::Pair (0.0);
        sweep = {};
        untilClock = 0;

        // Long enough for C20 to follow.
        for (int i = 0; i < 400; ++i)
            nextTicks = chipSamples (sweep.advance (0.001, rateOhms)) / stepsPerSecond;
    }

    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilClock-- == 0)
        {
            // Slow parts are calculated less often, the clock moves in a straight line between two of them.
            untilClock = clockInterval - 1;
            ticks = nextTicks;
            nextTicks = chipSamples (sweep.advance (clockInterval / stepsPerSecond, rateOhms)) / stepsPerSecond;
            perStep = (nextTicks - ticks) / clockInterval;
        }

        ticks += perStep;
        const auto [mixed, out] = amplifiers.process ({ volts, after.process (fromChip) });
        fromChip = chip.process (dsp::circuit::saturate (before.process (mixed) - Pair (chipBias), chipLimit), ticks);
        return out;
    }

    /** For tests: the clock stands still at this delay in seconds. 0: it moves again. */
    void holdDelay (double seconds)                     { held = seconds; }
    /** For tests: seconds that the chip delays now. */
    double getDelay() const                             { return chipLength / (ticks * stepsPerSecond) + 2.0 / stepsPerSecond; }

    template <typename Function>
    void forAll (Function&& f)                          { f (amplifiers); f (before); f (after); }

private:
    /** Third order, 13 kHz, the same before and after the chip. The emitter follower counts as perfect. */
    static void lowpass (dsp::circuit::Netlist& n, int in)
    {
        const auto a = n.node(), b = n.node(), c = n.node(), out = n.node();
        n.resistor (in, a, 15.0e3);
        n.capacitor (a, dsp::circuit::Netlist::ground, 820.0e-12);
        n.resistor (a, b, 47.0e3);
        n.capacitor (b, out, 820.0e-12);
        n.resistor (b, c, 47.0e3);
        n.capacitor (c, dsp::circuit::Netlist::ground, 82.0e-12);
        n.idealOpAmp (c, out, out);
        n.output (out);
    }

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        amplifiers.setOhms (regeneration, 4.7e3 + 500.0e3 * audioTaper (1.0 - c.regeneration));     // reverse taper, assumed
        const auto pot = 500.0e3 * audioTaper (1.0 - c.rate);                                        // R32, the same
        rateOhms = 4.7e3 + pot * 200.0e3 / (pot + 200.0e3);                                          // R35, R33
    }

    /** The low-frequency oscillator, and the two transistors that turn its voltage into a current for the clock.
        A big capacitor charges and discharges between two thresholds. Equal steps of its voltage multiply the
        current by equal factors. C20 rounds the sweep, and makes it smaller when it is fast. */
    struct Sweep
    {
        double timing = 4.5, base = resting, diode = resting;       // volts at C18, C20 and Q4
        double output = high, minus = 4.5;                          // at the TL061

        /** Returns the current in Q5 after that time. */
        double advance (double seconds, double ohms)
        {
            // The output holds on to one end until the timing voltage passes the threshold. C17 slows it down.
            constexpr auto share = (1.0 / 470.0e3) / (1.0 / 470.0e3 + 2.0 / 1.0e6), shift = share * 470.0e3 * supplyVolts / 1.0e6;      // R36, R37, R38
            constexpr auto lag = 150.0e3 * 10.0e-9;                                                                                     // R31, C17
            const auto plus = share * output + shift;

            const auto free = output - seconds / lag * (timing - plus) / (1.0 - share);

            if ((output >= high && minus < plus) || (output <= low && minus > plus) || free > high || free < low)
            {
                output = output > 0.5 * (high + low) ? high : low;
                minus += seconds / lag * (timing - minus);
            }
            else
            {
                output = free;
                minus = share * output + shift;
            }

            timing += seconds / 15.0e-6 * ((output - timing) / ohms + (supplyVolts + base - 2.0 * timing) / 1.0e6);         // C18, R30, R41

            const auto inDiode = (supplyVolts - diode) / 1.0e6 + (base - diode) / 22.0e3;       // R39, R40
            diode = resting + thermal * std::log (juce::jmax (inDiode, 1.0e-9) / restingCurrent);

            const auto current = restingCurrent * std::exp ((base - resting) / thermal);
            base += seconds / 3.3e-6 * ((timing - base) / 1.0e6 - (base - diode) / 22.0e3 - current / gain);        // C20
            return current;
        }

        static constexpr double high = 8.2, low = 0.8;                                  // where the TL061 ends
        static constexpr double thermal = 0.02585, resting = 0.56, restingCurrent = 8.4e-6, gain = 500.0;       // ZTX109C
    };

    /** The current empties C15 until the inverters tip over, and Q3 fills it again. The chip divides the clock by two.
        MXR's specification of 4 ms at the slow end and 0.39 ms at the fast end settles the two unknowns:
        30 pF of stray capacitance and 85 ns to fill it. The two steps that the calculation itself takes are
        part of the delay. */
    double chipSamples (double current) const
    {
        constexpr auto charge = 80.0e-12 * 5.1, refill = 85.0e-9;
        const auto seconds = held > 0.0 ? held : 2.0 * chipLength * (charge / current + refill);
        return chipLength / (seconds - 2.0 / stepsPerSecond);
    }

    static constexpr double supplyVolts = 9.0, biasVolts = 4.4, bandwidth = 1.0e6;      // TL062
    static constexpr double chipLimit = 1.9;                                            // clean up to the specified -2 dBV
    static constexpr int chipLength = 256, clockInterval = 16;
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 0.95 };

    dsp::circuit::MultiSection<10, 2, 2, dsp::circuit::OutputLimit, dsp::circuit::OutputLimit> amplifiers { rails, rails };
    dsp::circuit::Section<3, dsp::circuit::DiodePair> before { dsp::circuit::DiodePair (dsp::circuit::DiodePair::silicon, 3, 100) };
    dsp::circuit::Section<3> after;
    dsp::circuit::BucketBrigade chip { chipLength, 0.0 };                               // SAD512D
    Sweep sweep;

    dsp::circuit::Pair fromChip { 0.0 };
    double stepsPerSecond = 192000.0, chipBias = 0.0, rateOhms = 1.0e5, held = 0.0;
    double ticks = 1.0, nextTicks = 1.0, perStep = 0.0;                                 // samples of the chip per step
    int regeneration = 0, untilClock = 0;
};
}
