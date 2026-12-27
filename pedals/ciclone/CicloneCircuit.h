#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an MXR 117 Flanger, with the part numbers of the drawing "Collosalus 2022" by Madbean Pedals, which is a remake
    with another delay chip.

    Treble goes up eleven times before the delay chip and down again in the output mixer. Regeneration takes the delayed signal alone back to
    the chip. A triangle goes up and down between two voltages, Width mixes it with the steady voltage of Manual, and two transistors turn
    the result into a current for the clock: equal steps multiply it by equal factors. Volts in, volts out.
    tests/spice/ciclone.py holds the same circuit for ngspice, and tests/spice/ciclone_sweep.py the oscillator.
*/
class CicloneCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;
    struct Controls { double manual, width, speed, regeneration; };     // knobs 0...1

    CicloneCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = before.net;
            const auto in = n.input(), wet = n.input(), bias = n.supply (biasVolts);
            const auto a = n.node(), plus = n.node(), q = n.node(), minus = n.node(), first = n.node(), leg = n.node();
            const auto summing = n.node(), returned = n.node(), wiper = n.node(), top = n.node(), limited = n.node(), second = n.node(), corner = n.node(), toChip = n.node();

            n.capacitor (in, a, 33.0e-9);                   // C1
            n.resistor (a, plus, 1.0e3);                    // R2
            n.resistor (plus, bias, 470.0e3);               // R3
            n.capacitor (n.copy (plus, 1.0), q, 1.0e-6);    // IC1A, C3
            n.resistor (q, bias, 10.0e3);                   // R4
            n.resistor (minus, first, 10.0e3);              // R5
            n.resistor (minus, leg, 1.0e3);                 // R6
            n.capacitor (leg, ground, 33.0e-9);             // C4
            n.opAmp (q, minus, first, bandwidth);           // IC2A

            n.resistor (first, summing, 150.0e3);           // R7
            n.capacitor (wet, top, 100.0e-9);               // C17
            regenTop = n.resistor (top, wiper, 25.0e3);
            regenBottom = n.resistor (wiper, ground, 25.0e3);
            n.capacitor (wiper, returned, 15.0e-9);         // C18
            n.resistor (returned, summing, 120.0e3);        // R28
            n.capacitor (summing, second, 100.0e-12);       // C7
            n.resistor (summing, second, 100.0e3);          // R15
            n.resistor (summing, limited, 27.0e3);          // R16
            n.port (limited, second);                       // D1, D2
            n.idealOpAmp (bias, summing, second);           // IC2B
            n.resistor (second, corner, 1.0e3);             // R17
            n.capacitor (corner, ground, 10.0e-9);          // C8
            n.capacitor (corner, toChip, 100.0e-9);         // C9
            n.resistor (toChip, ground, 100.0e3);           // R18
            n.output (toChip);
            n.output (first);
        }
        {
            auto& n = after.net;
            const auto in = n.input(), bias = n.supply (biasVolts);
            const auto a = n.node(), b = n.node(), minus = n.node(), c = n.node(), d = n.node(), e = n.node(), wet = n.node();
            n.capacitor (in, a, 100.0e-9);                  // C12
            n.resistor (a, b, 30.0e3);                      // R21
            n.capacitor (b, bias, 6.8e-9);                  // C13
            n.resistor (b, c, 30.0e3);                      // R23
            n.resistor (b, minus, 5.1e3);                   // R22
            n.capacitor (minus, c, 150.0e-12);              // C14
            n.idealOpAmp (bias, minus, c);                  // IC4B
            n.resistor (c, d, 7.5e3);                       // R25
            n.capacitor (d, wet, 6.8e-9);                   // C15
            n.resistor (d, e, 2.4e3);                       // R26
            n.capacitor (e, bias, 3.3e-9);                  // C16
            n.idealOpAmp (e, wet, wet);                     // IC4A
            n.output (wet);
        }
        {
            auto& n = mixer.net;
            const auto first = n.input(), wet = n.input(), bias = n.supply (biasVolts);
            const auto summing = n.node(), corner = n.node(), mixed = n.node(), a = n.node(), out = n.node();
            n.resistor (first, summing, 150.0e3);           // R8
            n.resistor (wet, summing, 82.0e3);              // R27
            n.resistor (summing, mixed, 100.0e3);           // R10
            n.resistor (summing, corner, 10.0e3);           // R11
            n.capacitor (corner, mixed, 3.3e-9);            // C5
            n.opAmp (bias, summing, mixed, bandwidth);         // IC1B
            n.capacitor (mixed, a, 1.0e-6);                 // C6
            n.resistor (a, ground, 10.0e3);                 // R12
            n.resistor (a, out, 1.0e3);                     // R13
            n.resistor (out, ground, 1.0e6);                // what the pedal is plugged into
            n.output (out);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        set (c);
        const auto rest = Pair (after.prepare (sampleRate, 0.0));
        const auto first = before.prepare (sampleRate, { Pair (0.0), rest });
        mixer.prepare (sampleRate, { first[1], rest });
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

        // Long enough for C22 to follow.
        for (int i = 0; i < 3000; ++i)
            nextTicks = chipSamples (sweep.advance (0.001, settings)) / stepsPerSecond;
    }

    void setControls (const Controls& c)                { set (c); before.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilClock-- == 0)
        {
            // Slow parts are calculated less often, the clock moves in a straight line between two of them.
            untilClock = clockInterval - 1;
            ticks = nextTicks;
            nextTicks = chipSamples (sweep.advance (clockInterval / stepsPerSecond, settings)) / stepsPerSecond;
            perStep = (nextTicks - ticks) / clockInterval;
        }

        ticks += perStep;
        const auto wet = after.process (fromChip);
        const auto [toChip, first] = before.process ({ volts, wet });
        fromChip = chip.process (dsp::circuit::saturate (toChip, chipLimit), ticks) * Pair (level);
        return mixer.process ({ first, wet })[0];
    }

    /** For tests: the clock stands still at this delay in seconds. 0: it moves again. */
    void holdDelay (double seconds)                     { held = seconds; }
    /** For tests: seconds that the chip delays now. */
    double getDelay() const                             { return chipLength / (ticks * stepsPerSecond) + 2.0 / stepsPerSecond; }

    template <typename Function>
    void forAll (Function&& f)                          { f (before); f (after); f (mixer); }

private:
    static constexpr double supplyVolts = 15.0, biasVolts = 7.5, bandwidth = 3.0e6;     // 4558

    struct Oscillator { double triangleOhms, manualVolts, width; };

    void set (const Controls& c)
    {
        before.setOhms (regenTop, 50.0e3 * (1.0 - c.regeneration));
        before.setOhms (regenBottom, 50.0e3 * c.regeneration);

        // Manual with R34, R35 and R36: never closer than 2.2 V to either end.
        const auto source = 100.0e3 + 50.0e3 * c.manual * (1.0 - c.manual);
        settings.manualVolts = (supplyVolts * c.manual / source + supplyVolts / 470.0e3) / (1.0 / source + 2.0 / 470.0e3);
        settings.width = c.width;
        settings.triangleOhms = 4.7e3 + 500.0e3 * dsp::circuit::audioTaper (1.0 - c.speed);       // R31 and the pot, which has a reverse taper
    }

    /** The low-frequency oscillator, and the two transistors that turn its voltage into a current for the clock. */
    struct Sweep
    {
        double triangle = middle, base = resting, diode = resting;      // volts at IC5B, C22 and Q2
        double past = 0.0;                                              // seconds since the triangle has reached its end
        bool high = true;                                               // the output of IC5A

        /** Returns the current in Q4 after that time. */
        double advance (double seconds, const Oscillator& o)
        {
            const auto output = high ? supplyVolts - 1.0 : 1.0;
            triangle += seconds * (middle - output) / (o.triangleOhms * 7.5e-6);                    // C20 and C21 in series

            // R29 and R30 set the ends. From there on C19 lets the comparator tip over ever faster, which takes a moment.
            const auto end = middle + 0.75 * (middle - output);
            past = (high ? triangle <= end : triangle >= end) ? past + seconds : 0.0;
            if (past > 0.0033)
            {
                high = ! high;
                past = 0.0;
            }

            const auto wiper = o.manualVolts + o.width * (triangle - o.manualVolts);
            const auto inDiode = (trimmerVolts - diode) / trimmerOhms + (base - diode) / 22.0e3;    // R40, R39
            diode = resting + thermal * std::log (juce::jmax (inDiode, 1.0e-9) / restingCurrent);
            const auto current = restingCurrent * std::exp ((base - resting) / thermal);
            base += seconds / 10.0e-6 * ((wiper - base) / 1.0e6 - (base - diode) / 22.0e3 - current / gain);        // C22, R38
            return current;
        }

        static constexpr double middle = supplyVolts * 16.0 / 31.0;                                 // R33, R37
        static constexpr double thermal = 0.02585, resting = 0.56, restingCurrent = 8.4e-6, gain = 400.0;       // 2N5088
        static constexpr double trimmer = 0.33, trimmerVolts = supplyVolts * trimmer, trimmerOhms = 470.0e3 + 500.0e3 * trimmer * (1.0 - trimmer);
    };

    /** The current empties C23 until the flip-flop tips over, and Q5 fills it again. The other half of the flip-flop divides by two.
        The two steps that the calculation itself takes are part of the delay. */
    double chipSamples (double current) const
    {
        constexpr auto charge = 55.0e-12 * 8.1, refill = 0.3e-6;        // 47 pF and strays, from 15.6 V down to half the supply
        const auto seconds = held > 0.0 ? held : 2.0 * chipLength * (charge / current + refill);
        return chipLength / (seconds - 2.0 / stepsPerSecond);
    }

    static constexpr double chipLimit = 1.9;
    static constexpr double level = 1.2;                                                // the trimmer behind the chip: a little below 1.24, where it starts to howl
    static constexpr int chipLength = 512, clockInterval = 16;
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.5 };

    dsp::circuit::MultiSection<9, 2, 2, dsp::circuit::OutputLimit, dsp::circuit::DiodePair> before { rails, dsp::circuit::DiodePair (dsp::circuit::DiodePair::silicon, 1, 1) };
    dsp::circuit::Section<5> after;
    dsp::circuit::MultiSection<3, 2, 1, dsp::circuit::OutputLimit> mixer { rails };
    dsp::circuit::BucketBrigade chip { chipLength, 0.0 };                               // SAD1024, both halves in a row
    Sweep sweep;
    Oscillator settings { 1.0e5, 7.5, 0.5 };

    dsp::circuit::Pair fromChip { 0.0 };
    double stepsPerSecond = 192000.0, held = 0.0;
    double ticks = 1.0, nextTicks = 1.0, perStep = 0.0;                                 // samples of the chip per step
    int regenTop = 0, regenBottom = 0, untilClock = 0;
};
}
