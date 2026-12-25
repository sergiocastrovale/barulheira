#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss DS-1 as built from 1978 to 1994, part numbers as in the factory drawing.

    Input buffer, a transistor that lifts and bends the signal, a TA7136 with the DIST pot, two diodes, a tone control that
    fades between a dark and a bright branch, level, output buffer. The TA7136 is not a common op amp. When it is driven
    hard, its input takes current from the booster, and the pulses get narrower on one side. So it is built from what its
    data sheet shows, see docs/pedals/brasa.md. Volts in, volts out. tests/spice/brasa.py holds the same for ngspice.
*/
class BrasaCircuit
{
public:
    struct Controls { double tone, level, dist; };      // knobs 0...1

    BrasaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = amplifier.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a1 = n.node(), first = n.node(), a = n.node();
            n.resistor (in, a1, 1.0e3);                 // R1
            n.capacitor (a1, first, 47.0e-9);           // C1
            n.resistor (first, half, 470.0e3);          // R2
            n.port (first, a);                          // Q1. It never saturates, so its emitter current says it all,
            n.echo (0, vcc, first, gain / (gain + 1.0)); // and most of that comes from the collector
            n.resistor (a, ground, 10.0e3);             // R3

            const auto b = n.node(), c = n.node(), base = n.node(), collector = n.node(), emitter = n.node(), plus = n.node();
            n.capacitor (a, b, 470.0e-9);               // C2
            n.resistor (b, half, 100.0e3);              // R4
            n.resistor (b, c, switchOhms);              // Q6
            n.resistor (c, half, 1.0e6);                // R5
            n.capacitor (c, base, 47.0e-9);             // C3
            n.resistor (base, ground, 100.0e3);         // R6
            n.resistor (collector, base, 470.0e3);      // R7
            n.capacitor (collector, base, 250.0e-12);   // C4
            transistor (n, base, collector, emitter);   // Q2
            n.resistor (vcc, collector, 10.0e3);        // R8
            n.resistor (emitter, ground, 22.0);         // R9
            n.capacitor (collector, plus, 470.0e-9);    // C5
            n.resistor (plus, half, 100.0e3);           // R10

            // TA7136
            const auto pin1 = n.node(), minus = n.node(), slow = n.node(), last = n.node(), out = n.node(), rest = n.supply (7.93), top = n.supply (8.25);
            n.port (plus, minus, pin1, ground);         // the input pair, port 3
            n.echo (3, plus, minus, 1.0 / 300.0);       // its base currents: what one side takes more, the other takes less
            n.current (plus, ground, 0.31e-6);
            n.current (minus, ground, 0.31e-6);
            n.port (plus, pin1);                        // from base to collector of the first one of the pair
            n.port (pin1, top);                         // the current mirror cannot lift pin 1 any further
            n.steer (rest, pin1, ground, slow, 0.0126); // the stages behind pin 1, good for 20 MHz
            n.capacitor (slow, ground, 100.0e-12);
            n.port (slow, ground);                      // how far the output can go
            n.idealOpAmp (slow, last, last);
            n.resistor (last, out, 400.0);
            n.capacitor (out, pin1, 150.0e-12);         // C6
            n.capacitor (pin1, ground, 150.0e-12);      // C24

            const auto wiper = n.node(), leg = n.node(), low = n.node();
            n.resistor (minus, wiper, 100.0e3);         // R11
            n.capacitor (out, wiper, 250.0e-12);        // C7
            distTop = n.resistor (out, wiper, 50.0e3);
            distBottom = n.resistor (wiper, leg, 50.0e3);
            n.resistor (leg, low, 4.7e3);               // R13
            n.capacitor (low, ground, 1.0e-6);          // C8

            // About what the diodes take from the output. It matters where the output has reached its limit.
            const auto load = n.node(), d = n.node();
            n.resistor (out, load, 2.7e3);
            n.capacitor (load, d, 470.0e-9);
            n.resistor (d, half, 100.0);
            n.output (out);
            amplifier.tolerance = 2.0e-3;               // costs less, and changes nothing below -80 dB
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), d = n.node(), dark = n.node(), b = n.node(), bright = n.node(), toneWiper = n.node(), levelWiper = n.node(), e = n.node(), out = n.node(), next = n.node();
            n.resistor (in, a, 2.2e3);                  // R14
            n.capacitor (a, d, 470.0e-9);               // C9
            n.port (d, half);                           // D4, D5
            n.capacitor (d, half, 10.0e-9);             // C10
            n.resistor (d, dark, 6.8e3);                // R16
            n.capacitor (dark, half, 100.0e-9);         // C12
            n.capacitor (d, b, 22.0e-9);                // C11
            n.resistor (b, bright, 2.2e3);              // R15
            n.resistor (bright, half, 6.8e3);           // R17
            toneLow = n.resistor (dark, toneWiper, 10.0e3);
            toneHigh = n.resistor (toneWiper, bright, 10.0e3);
            levelTop = n.resistor (toneWiper, levelWiper, 50.0e3);
            levelBottom = n.resistor (levelWiper, half, 50.0e3);
            n.resistor (levelWiper, e, 10.0e3);         // R18
            n.resistor (e, out, switchOhms);            // Q7
            n.resistor (out, half, 1.0e6);              // R19
            n.capacitor (out, next, 47.0e-9);           // what the output buffer looks like from here
            n.resistor (next, half, 730.0e3);
            n.output (out);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto base = n.node(), emitter = n.node(), a = n.node(), out = n.node();
            n.capacitor (in, base, 47.0e-9);            // C13
            n.resistor (base, half, 1.0e6);             // R20
            transistor (n, base, vcc, emitter);         // Q3
            n.resistor (emitter, ground, 10.0e3);       // R21
            n.resistor (emitter, a, 1.0e3);             // R22
            n.capacitor (a, out, 1.0e-6);               // C14
            n.resistor (out, ground, 100.0e3);          // R23
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return output.process (tone.process (amplifier.process (volts)));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (amplifier); f (tone); f (output); }

private:
    static void transistor (dsp::circuit::Netlist& n, int base, int collector, int emitter)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    void set (const Controls& c)
    {
        amplifier.setOhms (distTop, 100.0e3 * c.dist);
        amplifier.setOhms (distBottom, 100.0e3 * (1.0 - c.dist));
        tone.setOhms (toneLow, 20.0e3 * c.tone);
        tone.setOhms (toneHigh, 20.0e3 * (1.0 - c.tone));
        tone.setOhms (levelTop, 100.0e3 * (1.0 - c.level));
        tone.setOhms (levelBottom, 100.0e3 * c.level);
    }

    static constexpr double supplyVolts = 9.0, switchOhms = 300.0;      // 2SK30A, switched on
    static constexpr double saturation = 2.0e-14, gain = 300.0;
    static constexpr double pairCurrent = 95.0e-6, compensation = 150.0e-12;

    static inline const dsp::circuit::Bjt npn { saturation, gain, 1.0, 100.0 };       // 2SC2240, 2SC732
    static inline const dsp::circuit::Diode follower { { saturation * (1.0 + 1.0 / gain) * (1.0 + 4.5 / 100.0), 1.0 } };    // with some 4.5 V across it
    static inline const dsp::circuit::DiodePair diodes { dsp::circuit::DiodePair::silicon, 1, 1 };
    static inline const dsp::circuit::Diode inside { { 8.0e-16, 1.0 } };
    static inline const dsp::circuit::SlewLimit pair { pairCurrent / 0.0517 / (juce::MathConstants<double>::twoPi * compensation), pairCurrent / compensation, pairCurrent / compensation, compensation };
    static inline const dsp::circuit::Rails rails { 0.85, 6.31 };

    dsp::circuit::FineSection<11, dsp::circuit::Diode, dsp::circuit::Bjt, dsp::circuit::SlewLimit, dsp::circuit::Diode, dsp::circuit::Diode, dsp::circuit::Rails> amplifier {
        follower, npn, pair, inside, inside, rails };
    dsp::circuit::Section<5, dsp::circuit::DiodePair> tone { diodes };
    dsp::circuit::Section<2, dsp::circuit::Bjt> output { npn };
    int distTop = 0, distBottom = 0, toneLow = 0, toneHigh = 0, levelTop = 0, levelBottom = 0;
};
}
