#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of the Seymour Duncan Pickup Booster of 2015: an amplifier of five transistors that takes back as much of its
    output as the GAIN pot says. Volts in, volts out.

    The switch puts a capacitor across the guitar. With the coil of the pickup it makes a lower and stronger resonance, so the
    pickup is part of the circuit, see GuitarSource. Part numbers are those of the trace by Aion FX. tests/spice/impulso.py holds
    the same for ngspice.
*/
class ImpulsoCircuit
{
public:
    static constexpr double wantedRate = 192000.0;      // clean most of the time, and too steep to fold back much when it is not

    enum Resonance { one, off, two };                   // as on the box, from top to bottom
    using Source = dsp::circuit::GuitarSource::Kind;

    struct Controls { double gain; Resonance resonance; Source source; };       // gain: 0...1

    ImpulsoCircuit()
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        auto& n = section.net;
        const auto plug = guitar.add (n, n.input()), vcc = n.supply (9.0);
        const auto r1 = n.node(), r2 = n.node(), a = n.node(), b1 = n.node(), vb = n.node(), c1 = n.node(), e = n.node(), fb = n.node();
        const auto top = n.node(), d = n.node(), low = n.node(), e4 = n.node(), e5 = n.node(), middle = n.node(), leg = n.node(), c6 = n.node(), c7 = n.node(), out = n.node();
        n.resistor (plug, ground, 1.0e6);               // RPD
        humbucker = n.resistor (plug, r1, 4.7e6);       // R1, which the switch bridges
        n.capacitor (r1, ground, 3.3e-9);               // C1
        vintage = n.resistor (plug, r2, 4.7e6);         // R2
        n.capacitor (r2, ground, 820.0e-12);            // C2
        n.capacitor (plug, a, 47.0e-9);                 // C3
        n.resistor (a, b1, 1.0e3);                      // R3
        n.capacitor (b1, ground, 120.0e-12);            // C4
        n.resistor (vcc, vb, 182.0e3);                  // R14
        n.resistor (vb, ground, 162.0e3);               // R15. C10 across it has no connection to ground in the real one
        n.resistor (vb, b1, 475.0e3);                   // R4

        // The input pair. None of the four that follow a voltage ever runs out of it, so the junction to the collector is left out.
        follower (n, 0, b1, e, c1, e, npnGain);         // Q1
        follower (n, 1, fb, e, vcc, e, npnGain);        // Q2
        n.resistor (e, ground, 30.1e3);                 // R5
        n.resistor (vcc, c1, 30.1e3);                   // R9
        n.port (vcc, c1, vcc, c1);                      // Q3, which does all the amplifying
        n.port (top, c1, vcc, top);
        n.capacitor (c1, top, 120.0e-12);               // C8
        n.resistor (top, d, 294.0);                     // R10
        n.port (d, low);                                // D2, D3
        n.resistor (low, ground, 3.83e3);               // R11
        follower (n, 5, top, e4, vcc, e4, outputGain);  // Q4
        follower (n, 6, e5, low, e5, ground, outputGain);       // Q5
        n.resistor (e4, middle, 49.9);                  // R13
        n.resistor (e5, middle, 49.9);                  // R12

        n.capacitor (middle, fb, 47.0e-12);             // C5
        upper = n.resistor (middle, fb, 5.0e3);
        lower = n.resistor (fb, leg, 5.0e3);
        n.resistor (leg, c6, 549.0);                    // R6
        n.capacitor (c6, ground, 10.0e-6);              // C6
        n.resistor (middle, c7, 100.0);                 // R7
        n.capacitor (c7, out, 1.0e-6);                  // C7
        n.resistor (out, ground, 100.0e3);              // R8
        n.resistor (out, ground, 1.0e6);                // the input of what comes next
        n.output (out);
        section.highVoltage = true;                     // it is not, but with its gain one would hear the rest of the way to the resting point
    }

    void prepare (double rate, const Controls& c)       { set (c); section.prepare (rate, 0.0); }
    void reset (const Controls& c)                      { set (c); section.reset(); }
    void setControls (const Controls& c)                { set (c); section.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return section.process (volts); }

    template <typename Function>
    void forAll (Function&& f)                          { f (section); }

private:
    using Bjt = dsp::circuit::Bjt;
    using Diode = dsp::circuit::Diode;

    /** A transistor whose current runs from one node to another and only depends on the voltage from plus to minus. */
    static void follower (dsp::circuit::Netlist& n, int port, int plus, int minus, int from, int to, double gain)
    {
        n.port (plus, minus, from, to);
        n.echo (port, plus, minus, 1.0 / gain);
    }

    void set (const Controls& c)
    {
        // A pot that is logarithmic the other way round.
        const auto rest = dsp::circuit::audioTaper (1.0 - c.gain);
        guitar.set (section, c.source);
        section.setOhms (humbucker, c.resonance == two ? 1.0 : 4.7e6);
        section.setOhms (vintage, c.resonance == one ? 1.0 : 4.7e6);
        section.setOhms (upper, 10.0e3 * (1.0 - rest));
        section.setOhms (lower, 10.0e3 * rest);
    }

    static constexpr double npnGain = 600.0, outputGain = 200.0;            // 2N5089, 2N3904 and 2N3906
    static constexpr dsp::circuit::DiodePair::Type npn { 5.9e-15, 1.0 }, output { 6.7e-15, 1.0 }, two914 { 2.52e-9, 2.0 * 1.752 };

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::Section<10, Diode, Diode, Bjt, Diode, Diode, Diode> section { npn, npn, Bjt { 6.7e-15, 350.0, 5.0, 60.0 }, two914, output, output };
    int humbucker = 0, vintage = 0, upper = 0, lower = 0;
};
}
