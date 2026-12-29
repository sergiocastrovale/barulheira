#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an Electro-Harmonix Electric Mistress, version 2 of 1976, as Ralf Metzger drew it from his unit. The drawing has
    no part numbers.

    Treble goes up fourteen times before the delay chip and comes down again behind it. Color takes the delayed signal back to the chip.
    A triangle moves the clock, and Range sets how far. With the switch at Filter Matrix a steady voltage takes its place: then
    Range moves the clock by hand. Volts in, volts out.
    tests/spice/amante.py holds the same circuit for ngspice, and tests/spice/amante_sweep.py the oscillator.
*/
class AmanteCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;
    struct Controls { double rate, range, color; bool matrix; };        // knobs 0...1

    AmanteCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        auto& n = sound.net;
        const auto in = n.input(), late = n.input(), bias = n.supply (biasVolts);
        const auto a = n.node(), plus = n.node(), b = n.node(), minus = n.node(), returned = n.node(), first = n.node();
        const auto chipOut = n.node(), wet = n.node(), top = n.node(), wiper = n.node(), c = n.node();
        const auto d = n.node(), out = n.node(), e = n.node();

        n.capacitor (in, a, 100.0e-9);
        n.resistor (a, plus, 5.6e3);
        n.resistor (plus, bias, 100.0e3);
        n.resistor (n.copy (plus, 1.0), b, 470.0);      // IC1a
        n.resistor (b, minus, 4.7e3);
        n.capacitor (b, minus, 47.0e-9);
        n.resistor (minus, first, 6.8e3);
        n.resistor (returned, bias, 100.0e3);
        n.capacitor (returned, wiper, 4.7e-9);
        n.opAmp (returned, minus, first, bandwidth);    // IC1b

        n.resistor (late, chipOut, chipOhms);
        n.resistor (chipOut, ground, 10.0e3);
        n.capacitor (chipOut, ground, 3.3e-9);
        n.capacitor (chipOut, wet, 47.0e-9);
        n.resistor (wet, top, 7.5e3);
        n.resistor (wet, top, trimmerOhms);             // VR2
        colorTop = n.resistor (top, wiper, 5.0e3);
        colorBottom = n.resistor (wiper, ground, 5.0e3);
        n.resistor (top, c, 470.0);
        n.capacitor (c, ground, 47.0e-9);

        n.capacitor (first, d, 47.0e-9);
        n.resistor (d, out, 13.0e3);
        n.resistor (wet, out, 10.0e3);
        n.resistor (out, e, 470.0);
        n.capacitor (e, ground, 47.0e-9);
        n.resistor (out, ground, 1.0e6);                // what the pedal is plugged into
        n.output (first);
        n.output (out);
    }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        set (c);
        sound.prepare (sampleRate, { Pair (0.0), Pair (0.0) });
        reset (c);
    }

    /** Afterwards the triangle starts at its lower end and rises. */
    void reset (const Controls& c)
    {
        set (c);
        sound.reset();
        chip.reset();
        fromChip = dsp::circuit::Pair (0.0);
        triangle = lowest;
        rises = true;
        clockVolts = wiperVolts();
        ticks = nextTicks = chipSamples();
        untilClock = 0;
    }

    void setControls (const Controls& c)                { set (c); sound.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilClock-- == 0)
        {
            // Slow parts are calculated less often, the clock moves in a straight line between two of them.
            untilClock = clockInterval - 1;
            ticks = nextTicks;
            advance (clockInterval / stepsPerSecond);
            nextTicks = chipSamples();
            perStep = (nextTicks - ticks) / clockInterval;
        }

        ticks += perStep;
        const auto [first, out] = sound.process ({ volts, fromChip });
        fromChip = chip.process (dsp::circuit::saturate (first - Pair (biasVolts), chipLimit), ticks);
        return out;
    }

    /** For tests: the clock stands still at this delay in seconds. 0: it moves again. */
    void holdDelay (double seconds)                     { held = seconds; }
    /** For tests: seconds that the chip delays now. */
    double getDelay() const                             { return chipLength / (ticks * stepsPerSecond) + 2.0 / stepsPerSecond; }

    template <typename Function>
    void forAll (Function&& f)                          { f (sound); }

private:
    void set (const Controls& c)
    {
        sound.setOhms (colorTop, 10.0e3 * (1.0 - c.color));
        sound.setOhms (colorBottom, 10.0e3 * c.color);
        range = c.range;
        matrix = c.matrix;

        // The flip-flop pulls one end of Rate up and the other down, through 33k and 10k.
        const auto ohms = 1.0e6 * dsp::circuit::audioTaper (1.0 - c.rate) + 33.4e3 * 10.4e3 / 43.8e3;
        rising = (middle - supplyVolts * 10.4 / 43.8) / (ohms * 2.25e-6);
        falling = (supplyVolts * 33.4 / 43.8 - middle) / (ohms * 2.25e-6);
    }

    /** IC4a turns the flip-flop's voltage into a slope, and its own output flips it at both ends. */
    void advance (double seconds)
    {
        triangle += (rises ? rising : -falling) * seconds;

        // What is too much goes the other way, at the speed of that way.
        const auto beyond = rises ? triangle - highest : lowest - triangle;
        if (beyond > 0.0)
        {
            triangle = rises ? highest - beyond * falling / rising : lowest + beyond * rising / falling;
            rises = ! rises;
        }

        // The pot with 0.1 uF at its wiper.
        const auto below = 100.0e3 * range + 4.7e3, whole = matrix ? 143.7e3 : 104.7e3;
        clockVolts += (wiperVolts() - clockVolts) * juce::jmin (1.0, seconds / (below * (1.0 - below / whole) * 100.0e-9 + seconds));
    }

    double wiperVolts() const
    {
        const auto below = 100.0e3 * range + 4.7e3;
        return matrix ? foot + (supplyVolts - foot) * below / 143.7e3 : foot + (triangle - foot) * below / 104.7e3;
    }

    /** A constant current fills 470 pF up to the voltage at the wiper, then the comparators empty it, and a flip-flop divides by two.
        The curve is the one that Metzger measured. The two steps that the calculation itself takes are part of the delay. */
    double chipSamples() const
    {
        const auto seconds = held > 0.0 ? held : 1.0e-3 * (0.50 + clockVolts * (1.27 - 0.0205 * clockVolts));
        return chipLength / (seconds * stepsPerSecond - 2.0);
    }

    static constexpr double supplyVolts = 13.0, biasVolts = 6.0, bandwidth = 3.0e6;     // 4558
    static constexpr double chipLimit = 1.9, chipOhms = 1.0e3;
    static constexpr double trimmerOhms = 12.0e3;                                       // a little above 10k, where it starts to howl
    static constexpr double middle = 6.66, foot = 0.08;                                 // volts of the divider at IC4
    static constexpr double lowest = 0.60, highest = 10.64;                             // of the triangle, as measured
    static constexpr int chipLength = 512, clockInterval = 16;                          // SAD1024, both halves in turn
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.5 };

    dsp::circuit::MultiSection<9, 2, 2, dsp::circuit::OutputLimit> sound { rails };
    dsp::circuit::BucketBrigade chip { chipLength, 0.0 };

    dsp::circuit::Pair fromChip { 0.0 };
    double stepsPerSecond = wantedRate, held = 0.0;
    double range = 0.5, rising = 1.0, falling = 1.0, triangle = lowest, clockVolts = 0.0;
    double ticks = 1.0, nextTicks = 1.0, perStep = 0.0;                                 // samples of the chip per step
    bool matrix = false, rises = true;
    int colorTop = 0, colorBottom = 0, untilClock = 0;
};
}
