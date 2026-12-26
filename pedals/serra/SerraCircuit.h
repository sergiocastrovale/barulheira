#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss HM-2 as made in Japan, part numbers as in the factory drawing.

    Input buffer, two transistor boosters, an amplifier with one diode one way and two the other, a pair of germanium
    diodes in the way of the signal, two silicon ones to ground, and a mixer with three gyrators. Volts in, volts out.
    tests/spice/serra.py holds the same for ngspice.
*/
class SerraCircuit
{
public:
    static constexpr bool neverRests = true;            // parts of it go on settling for longer than that

    struct Controls { double low, high, level, dist; };     // knobs 0...1

    SerraCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = boosters.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), gate = n.node(), source = n.node(), b = n.node(), c = n.node(), d = n.node();
            n.resistor (in, a, 10.0e3);                 // R1
            n.capacitor (a, gate, 47.0e-9);             // C1
            n.resistor (gate, half, 1.0e6);             // R8
            n.port (gate, source, vcc, source);         // Q1
            n.resistor (source, ground, 10.0e3);        // R7
            n.capacitor (source, b, 1.0e-6);            // C4
            n.resistor (b, half, 1.0e6);                // R11
            n.resistor (b, c, switchOhms);              // Q4
            n.resistor (c, half, 1.0e6);                // R15
            n.capacitor (c, d, 47.0e-9);                // C6

            const auto supply = n.node(), base = n.node(), collector = n.node(), emitter = n.node(), e = n.node(), f = n.node();
            n.resistor (vcc, supply, 1.0e3);            // R10
            n.capacitor (supply, ground, 47.0e-6);      // C5
            n.resistor (d, base, 22.0e3);               // R19
            n.resistor (base, ground, 100.0e3);         // R21
            n.resistor (collector, base, 470.0e3);      // R16
            n.capacitor (collector, base, 100.0e-12);   // C10
            n.resistor (supply, collector, 10.0e3);     // R17
            n.port (base, emitter, base, emitter);      // Q6
            n.port (base, collector, collector, emitter);
            n.resistor (emitter, ground, 22.0);         // R18
            n.resistor (collector, e, 150.0);           // R49
            n.capacitor (e, f, 10.0e-6);                // C31
            distLoad = n.resistor (f, ground, 125.0e3);

            const auto g = n.node(), base2 = n.node(), collector2 = n.node(), emitter2 = n.node();
            n.capacitor (collector, g, 47.0e-9);        // C11
            n.resistor (g, base2, 22.0e3);              // R22
            n.resistor (supply, base2, 100.0e3);        // R26
            n.resistor (supply, emitter2, 120.0);       // R28
            n.port (emitter2, base2, emitter2, base2);  // Q7
            n.port (collector2, base2, emitter2, collector2);
            n.resistor (collector2, base2, 470.0e3);    // R29
            n.capacitor (collector2, base2, 100.0e-12); // C14
            n.resistor (collector2, ground, 10.0e3);    // R27
            n.resistor (vcc, collector2, 68.0e3);       // R25
            n.output (collector2);
        }
        {
            auto& n = clipper.net;
            const auto plus = n.input(), minus = n.node(), out = n.node(), a = n.node(), b = n.node();
            chip (n, plus, minus, out);                 // 1b
            n.resistor (minus, out, 220.0e3);           // R20
            n.capacitor (minus, out, 100.0e-12);        // C9
            n.port (minus, out);                        // D3 one way, D4 and D5 the other
            n.capacitor (minus, a, 47.0e-9);            // C22
            n.resistor (a, b, 47.0e3);                  // R42
            distLeg = n.resistor (b, ground, 125.0e3);
            n.output (out);
        }
        {
            auto& n = diodes.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), b = n.node(), c = n.node(), d = n.node(), out = n.node();
            n.capacitor (in, a, 1.0e-6);                // C12
            n.resistor (a, b, 10.0e3);                  // R23
            n.port (b, c);                              // D6, D7
            n.resistor (c, d, 10.0e3);                  // R30
            n.port (d, ground);                         // D8, D9
            n.capacitor (d, ground, 1.0e-9);            // C16
            n.capacitor (d, out, 1.0e-6);               // C15
            n.resistor (out, half, 68.0e3);             // R24
            n.output (out);                             // 1a passes it on unchanged
        }
        {
            auto& n = mixer.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts), plus = n.node(), minus = n.node(), out = n.node();
            n.resistor (in, plus, 3.3e3);               // R54
            chip (n, plus, minus, out);                 // 3a
            n.resistor (minus, out, 3.3e3);             // R52
            n.capacitor (minus, out, 470.0e-12);        // C33

            // Each of these is a coil and a capacitor in series. Towards plus they take their tones away, towards minus they lift them.
            const auto lows = n.node(), highs = n.node();
            lowCut = n.resistor (plus, lows, 5.0e3);
            lowBoost = n.resistor (lows, minus, 5.0e3);
            highCut = n.resistor (plus, highs, 5.0e3);
            highBoost = n.resistor (highs, minus, 5.0e3);
            gyrator (n, lows, half, 1.5e-6, 68.0e-9, 100.0e3);      // C35, C30, R51, R47
            gyrator (n, highs, half, 0.15e-6, 6.8e-9, 82.0e3);      // C28, C27, R43, R41
            gyrator (n, highs, half, 0.1e-6, 4.7e-9, 100.0e3);      // C29, C26, R44, R45
            n.output (out);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), b = n.node(), wiper = n.node(), c = n.node(), d = n.node(), base = n.node(), emitter = n.node(), e = n.node(), out = n.node();
            n.capacitor (in, a, 10.0e-6);               // C34
            n.resistor (a, b, 10.0e3);                  // R53
            levelTop = n.resistor (b, wiper, 5.0e3);
            levelBottom = n.resistor (wiper, ground, 5.0e3);
            n.capacitor (wiper, c, 1.0e-6);             // C32
            n.resistor (c, half, 1.0e6);                // R60
            n.resistor (c, d, switchOhms);              // Q10
            n.resistor (d, half, 1.0e6);                // R48
            n.capacitor (d, base, 47.0e-9);             // C7
            n.resistor (base, half, 470.0e3);           // R12
            n.port (base, emitter);                     // Q3. It never saturates, so its emitter current says it all,
            n.echo (0, vcc, base, gain / (gain + 1.0)); // and most of that comes from the collector
            n.resistor (emitter, ground, 10.0e3);       // R13
            n.resistor (emitter, e, 1.0e3);             // R4
            n.capacitor (e, out, 1.0e-6);               // C3
            n.resistor (out, ground, 100.0e3);          // R3
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return output.process (mixer.process (diodes.process (clipper.process (boosters.process (volts)))));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (boosters); f (clipper); f (diodes); f (mixer); f (output); }

private:
    /** One half of an M5218. */
    static void chip (dsp::circuit::Netlist& n, int plus, int minus, int out)
    {
        const auto inside = n.node(), last = n.node();
        n.port (plus, minus, dsp::circuit::Netlist::ground, inside);
        n.capacitor (inside, dsp::circuit::Netlist::ground, insideFarads);
        n.port (inside, dsp::circuit::Netlist::ground);         // how far the output can go
        n.idealOpAmp (inside, last, last);
        n.resistor (last, out, 100.0);
    }

    /** An op amp that makes a coil out of a capacitor. These three never reach their limits. */
    static void gyrator (dsp::circuit::Netlist& n, int from, int half, double series, double farads, double ohms)
    {
        const auto a = n.node(), plus = n.node(), out = n.node();
        n.capacitor (from, a, series);
        n.capacitor (a, plus, farads);
        n.resistor (plus, half, ohms);
        n.idealOpAmp (plus, out, out);
        n.resistor (a, out, 330.0);
    }

    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        const auto dist = audioTaper (c.dist, 0.08), level = audioTaper (c.level), low = sTaper (c.low), high = sTaper (c.high);
        boosters.setOhms (distLoad, 250.0e3 * dist);
        clipper.setOhms (distLeg, 250.0e3 * (1.0 - dist));
        mixer.setOhms (lowCut, 10.0e3 * low);
        mixer.setOhms (lowBoost, 10.0e3 * (1.0 - low));
        mixer.setOhms (highCut, 10.0e3 * high);
        mixer.setOhms (highBoost, 10.0e3 * (1.0 - high));
        output.setOhms (levelTop, 10.0e3 * (1.0 - level));
        output.setOhms (levelBottom, 10.0e3 * level);
    }

    static constexpr double supplyVolts = 9.0, switchOhms = 300.0;                  // 2SK30A, switched on
    static constexpr double saturation = 2.0e-14, gain = 300.0;                     // 2SC2240, 2SA970
    static constexpr double bandwidth = 7.0e6, speed = 3.0e6, insideFarads = 100.0e-12;

    static inline const dsp::circuit::Jfet fet { 0.89e-3, -1.5 };                   // 2SK30A-Y
    static inline const dsp::circuit::Bjt transistor { saturation, gain, 1.0, 100.0 };
    static inline const dsp::circuit::Diode follower { { saturation * (1.0 + 1.0 / gain) * (1.0 + 5.5 / 100.0), 1.0 } };    // with some 5.5 V across it
    static inline const dsp::circuit::SlewLimit input { bandwidth, speed, speed, insideFarads };
    static inline const dsp::circuit::Rails rails { 1.99, 7.76 };                   // the output bends some 0.7 V beyond these
    static inline const dsp::circuit::DiodePair feedback { dsp::circuit::DiodePair::silicon, 1, 2 }, silicon { dsp::circuit::DiodePair::silicon, 1, 1 };
    static inline const dsp::circuit::DiodePair germanium { dsp::circuit::DiodePair::germanium, 1, 1 };

    dsp::circuit::FineSection<8, dsp::circuit::Jfet, dsp::circuit::Bjt, dsp::circuit::Bjt> boosters { fet, transistor, transistor };
    dsp::circuit::FineSection<3, dsp::circuit::SlewLimit, dsp::circuit::Rails, dsp::circuit::DiodePair> clipper { input, rails, feedback };
    dsp::circuit::FineSection<3, dsp::circuit::DiodePair, dsp::circuit::DiodePair> diodes { germanium, silicon };
    dsp::circuit::Section<8, dsp::circuit::SlewLimit, dsp::circuit::Rails> mixer { input, rails };
    dsp::circuit::Section<4, dsp::circuit::Diode> output { follower };
    int distLoad = 0, distLeg = 0, lowCut = 0, lowBoost = 0, highCut = 0, highBoost = 0, levelTop = 0, levelBottom = 0;
};
}
