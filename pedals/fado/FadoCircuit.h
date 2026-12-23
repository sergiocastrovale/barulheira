#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss BD-2, part numbers as in the factory drawing.

    Input buffer, two amplifiers made of two FETs and a transistor each, a fixed tone stack and diodes
    between them, tone, level, and an op amp that lifts the lows with a simulated coil. Volts in, volts
    out. tests/spice/fado.py holds the same circuit for ngspice.
*/
class FadoCircuit
{
public:
    struct Controls { double gain, tone, level; };      // knobs 0...1

    FadoCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), vcc = n.supply (8.0), half = n.supply (4.0);
            const auto a1 = n.node(), gate = n.node(), source = n.node(), a4 = n.node(), out = n.node();
            n.resistor (in, a1, 10.0e3);                // R18
            n.capacitor (a1, gate, 47.0e-9);            // C14
            n.resistor (gate, half, 1.0e6);             // R15
            n.port (gate, source, vcc, source);         // Q3
            n.resistor (source, ground, 10.0e3);        // R19
            n.capacitor (source, a4, 10.0e-6);          // C15
            n.resistor (a4, half, 50.0e3);              // R17, R22
            n.capacitor (a4, out, 100.0e-9);            // C18
            n.resistor (out, half, 220.0e3);            // R23
            n.output (out);
        }
        {
            auto& n = first.net;
            const auto gate = n.input(), vcc = n.supply (8.0), half = n.supply (4.0);
            const auto drain = n.node(), source = n.node(), back = n.node(), out = n.node(), leg = n.node();
            amplifier (n, gate, vcc, drain, source, back, out);
            n.capacitor (drain, out, 47.0e-12);         // C21
            n.capacitor (back, out, 47.0e-12);          // C23
            gainFirst = n.resistor (back, out, 22.0e3); // R29 and GAIN
            n.resistor (back, leg, 1.5e3);              // R31
            n.capacitor (leg, ground, 150.0e-9);        // C22

            const auto c1 = n.node(), c2 = n.node(), c3 = n.node(), c4 = n.node(), d1 = n.node();
            n.capacitor (out, c1, 220.0e-12);           // C26
            n.resistor (c1, c2, 330.0e3);               // R37
            n.resistor (out, c3, 100.0e3);              // R36
            n.capacitor (c3, c2, 100.0e-9);             // C34
            n.capacitor (c3, c4, 47.0e-9);              // C35
            n.resistor (c2, c4, 1.0e6);                 // R50
            n.resistor (c4, ground, 15.0e3);            // R51
            n.port (c2, ground);                        // D7...D10
            n.capacitor (c2, d1, 2.2e-9);               // C27
            n.resistor (d1, half, 1.0e6);               // R35
            n.output (d1);
        }
        {
            auto& n = second.net;
            const auto gate = n.input(), vcc = n.supply (8.0), half = n.supply (4.0);
            const auto drain = n.node(), source = n.node(), back = n.node(), out = n.node(), leg = n.node();
            amplifier (n, gate, vcc, drain, source, back, out);
            n.capacitor (drain, out, 100.0e-12);        // C20
            n.capacitor (back, out, 100.0e-12);         // C25
            gainSecond = n.resistor (back, out, 33.0e3);    // R27 and GAIN
            n.resistor (back, leg, 2.2e3);              // R34
            n.capacitor (leg, ground, 1.0e-6);          // C24
            const auto f1 = toneAndLevel (n, out, second.controls);
            n.resistor (f1, half, 470.0e3);             // R13
            n.output (out);
        }
        {
            // The tone network once more, now with what the op amp does to it.
            auto& n = lows.net;
            const auto in = n.input(), vcc = n.supply (8.0), half = n.supply (4.0);
            const auto plus = toneAndLevel (n, in, lows.controls);
            const auto minus = n.node(), out = n.node(), f4 = n.node(), emitter = n.node(), base = n.node();
            n.resistor (plus, half, 470.0e3);           // R13
            n.port (plus, minus);                       // D1, D3
            n.resistor (minus, out, 6.8e3);             // R9
            n.capacitor (minus, out, 2.2e-9);           // C8
            n.capacitor (minus, f4, 56.0e-9);           // C9
            n.resistor (f4, emitter, 1.2e3);            // R21
            n.capacitor (f4, base, 56.0e-9);            // C16
            n.resistor (base, half, 470.0e3);           // R10
            n.resistor (emitter, ground, 10.0e3);       // R20
            n.port (base, emitter, base, emitter);      // Q7, base current
            n.port (base, vcc, vcc, emitter);           // collector current
            n.opAmp (plus, minus, out, 7.0e6);          // IC1B
            n.output (out, half);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), out = n.node();
            n.capacitor (in, out, 10.0e-6);             // C7
            n.resistor (out, ground, 33.3e3);           // R11, R8, R7
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return output.process (lows.process (second.process (first.process (buffer.process (volts)))));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (first); f (second); f (lows); f (output); }

private:
    using Netlist = dsp::circuit::Netlist;
    struct ToneAndLevel { int toneTop = 0, toneBottom = 0, levelTop = 0, levelBottom = 0; };

    template <size_t S, typename... Devices>
    struct WithControls : dsp::circuit::Section<S, Devices...>
    {
        using dsp::circuit::Section<S, Devices...>::Section;
        ToneAndLevel controls;
    };

    /** The two FETs and the transistor. Both amplifiers use the same ones. */
    static void amplifier (Netlist& n, int gate, int vcc, int drain, int source, int back, int out)
    {
        n.resistor (vcc, drain, 2.2e3);                 // R28, R33
        n.resistor (source, Netlist::ground, 4.7e3);    // R30, R38
        n.resistor (out, Netlist::ground, 2.2e3);       // R32, R25
        n.port (gate, source, drain, source);           // Q10, Q14
        n.port (back, source, vcc, source);             // Q11, Q13
        n.port (vcc, drain, vcc, drain);                // Q9, Q12, base current
        n.port (out, drain, vcc, out);                  // collector current
    }

    /** Returns the node behind the last capacitor. */
    static int toneAndLevel (Netlist& n, int in, ToneAndLevel& controls)
    {
        const auto e1 = n.node(), e2 = n.node(), e3 = n.node(), e4 = n.node(), e5 = n.node(), f1 = n.node();
        n.resistor (in, e1, 5.6e3);                     // R26
        n.capacitor (in, e1, 6.8e-9);                   // C17
        n.capacitor (e1, Netlist::ground, 5.6e-9);      // C19
        n.capacitor (e1, e2, 18.0e-9);                  // C100
        controls.toneTop = n.resistor (e2, e3, 5.0e3);
        controls.toneBottom = n.resistor (e3, e4, 5.0e3);
        n.capacitor (e4, Netlist::ground, 18.0e-9);     // C101
        controls.levelTop = n.resistor (e3, e5, 50.0e3);
        controls.levelBottom = n.resistor (e5, Netlist::ground, 50.0e3);
        n.capacitor (e5, f1, 47.0e-9);                  // C10
        return f1;
    }

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        const auto gain = 250.0e3 * audioTaper (c.gain), level = 100.0e3 * audioTaper (c.level);
        first.setOhms (gainFirst, 22.0e3 + gain);
        second.setOhms (gainSecond, 33.0e3 + gain);

        const auto apply = [&] (auto& section)
        {
            const auto& at = section.controls;
            section.setOhms (at.toneTop, 10.0e3 * (1.0 - c.tone));
            section.setOhms (at.toneBottom, 10.0e3 * c.tone);
            section.setOhms (at.levelTop, 100.0e3 - level);
            section.setOhms (at.levelBottom, level);
        };

        apply (second);
        apply (lows);
    }

    // 2SK184-GR: 4.1 mA at 0 V, inside the 2.6 to 6.5 mA of its data sheet, and 15 mS. 2SA1335 and 2SC2459: ordinary small transistors with a gain of 300.
    static constexpr dsp::circuit::Jfet fet { 13.6e-3, -0.55 };
    static inline const dsp::circuit::Bjt pnp { 2.0e-14, 300.0, 4.0, 100.0 }, npn { 2.0e-14, 300.0, 1.0, 1.0e9 };
    static inline const dsp::circuit::DiodePair diodes { dsp::circuit::DiodePair::silicon, 2, 2 }, protection { dsp::circuit::DiodePair::silicon, 1, 1 };

    dsp::circuit::Section<3, dsp::circuit::Jfet> buffer { fet };
    dsp::circuit::Section<7, dsp::circuit::Jfet, dsp::circuit::Jfet, dsp::circuit::Bjt, dsp::circuit::DiodePair> first { fet, fet, pnp, diodes };
    WithControls<8, dsp::circuit::Jfet, dsp::circuit::Jfet, dsp::circuit::Bjt> second { fet, fet, pnp };
    WithControls<9, dsp::circuit::DiodePair, dsp::circuit::Bjt, dsp::circuit::OutputLimit> lows { protection, npn, dsp::circuit::OutputLimit (0.0, 8.0, 1.16) };
    dsp::circuit::Section<1> output;
    int gainFirst = 0, gainSecond = 0;
};
}
