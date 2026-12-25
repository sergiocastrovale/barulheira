#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Vox V846 wah of 1967, or of a Cry Baby as built since 1991, which has a buffer in front.

    A coil and a capacitor make the peak. The treadle sets how much of the output comes back through that capacitor. That makes
    it look up to 27 times as large to the coil, so the peak moves without any part of it changing. Without the buffer the
    pickup is part of the filter, see GuitarSource. Volts in, volts out. tests/spice/birra.py holds the same for ngspice.
*/
class BirraCircuit
{
public:
    enum Version { early, buffered };
    using Source = dsp::circuit::GuitarSource::Kind;

    struct Controls { double pedal; Version version; Source source; };      // pedal: 0 = heel down, 1 = toe down

    BirraCircuit()
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;

        {
            auto& n = first.section.net;
            first.build (n, first.guitar.add (n, n.input()), 470.0, 100.0e3, 4.0e-6, 0.51, 45.0);
        }
        {
            auto& n = second.section.net;
            second.build (n, n.input(), 390.0, 82.0e3, 4.7e-6, 0.5, 15.0);
        }
        {
            auto& n = buffer.net;
            const auto plug = guitar.add (n, n.input()), vcc = n.supply (9.0), b = n.node(), c = n.node(), inside = n.node(), e = n.node(), next = n.node();
            n.capacitor (plug, b, 10.0e-9);             // Cin1
            n.resistor (b, ground, 2.2e6);              // Rin1
            n.resistor (c, b, 1.8e6);                   // Rin2
            n.capacitor (b, ground, 22.0e-12);          // Cin2
            transistor (n, b, c, inside);               // Q0, two transistors in one case
            transistor (n, inside, c, e);
            n.resistor (inside, e, 100.0e6);            // the matrix needs something here
            n.resistor (vcc, c, 1.0e3);                 // Rin3
            n.resistor (e, ground, 10.0e3);             // Rin4
            n.resistor (e, next, 68.0e3);               // about what the filter takes from it
            n.capacitor (next, ground, 10.0e-9);
            n.output (e);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        first.section.prepare (rate, 0.0);
        second.section.prepare (rate, buffer.prepare (rate, 0.0));
    }

    void reset (const Controls& c)
    {
        set (c);
        forBoth ([] (auto& s) { s.reset(); });
    }

    void setControls (const Controls& c)
    {
        const auto same = version == c.version;
        set (c);
        forBoth ([same] (auto& s) { same ? s.refresh() : s.reset(); });
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return version == early ? first.section.process (volts) : second.section.process (buffer.process (volts));
    }

    template <typename Function>
    void forAll (Function&& f)
    {
        if (version == early)
            return f (first.section);

        f (buffer);
        f (second.section);
    }

private:
    using Bjt = dsp::circuit::Bjt;

    static void transistor (dsp::circuit::Netlist& n, int base, int collector, int emitter)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    template <size_t memories>
    struct Filter
    {
        explicit Filter (const Bjt& q) : section (q, q) {}

        void build (dsp::circuit::Netlist& n, int in, double r4, double r8, double c3, double henries, double coilOhms)
        {
            constexpr auto ground = dsp::circuit::Netlist::ground;
            const auto vcc = n.supply (9.0);
            const auto a = n.node(), b1 = n.node(), tank = n.node(), coil = n.node(), bias = n.node(), c1 = n.node(), e1 = n.node();
            const auto out = n.node(), wiper = n.node(), b2 = n.node(), c2 = n.node(), e2 = n.node();
            n.resistor (in, a, 68.0e3);
            n.capacitor (a, b1, 10.0e-9);
            n.resistor (b1, tank, 1.5e3);
            n.resistor (tank, bias, 33.0e3);
            n.resistor (tank, coil, coilOhms);
            n.inductor (coil, bias, henries);
            n.resistor (bias, ground, r8);
            n.capacitor (bias, ground, c3);
            transistor (n, b1, c1, e1);                 // Q1
            n.resistor (e1, ground, r4);
            n.resistor (vcc, c1, 22.0e3);
            n.resistor (c1, bias, 470.0e3);
            n.capacitor (c1, out, 220.0e-9);
            top = n.resistor (out, wiper, 50.0e3);
            bottom = n.resistor (wiper, ground, 50.0e3);
            n.capacitor (wiper, b2, 220.0e-9);
            n.resistor (c1, b2, 470.0e3);
            transistor (n, b2, c2, e2);                 // Q2
            n.resistor (vcc, c2, 1.0e3);
            n.resistor (e2, ground, 10.0e3);
            n.capacitor (e2, tank, 10.0e-9);
            n.resistor (out, ground, 1.0e6);            // the input of what comes next
            n.output (out);
        }

        void set (double share)
        {
            section.setOhms (top, 100.0e3 * (1.0 - share));
            section.setOhms (bottom, 100.0e3 * share);
        }

        dsp::circuit::GuitarSource guitar;
        dsp::circuit::Section<memories, Bjt, Bjt> section;
        int top = 0, bottom = 0;
    };

    void set (const Controls& c)
    {
        version = c.version;
        first.guitar.set (first.section, c.source);
        guitar.set (buffer, c.source);

        // The old pots are marked as linear. The new ones move most in the middle, and stand at 31 % there.
        const auto up = 1.0 - c.pedal;
        first.set (up);
        second.set (std::pow (up * up * (3.0 - 2.0 * up), 1.7));
    }

    template <typename Function>
    void forBoth (Function&& f)                 { f (first.section); f (buffer); f (second.section); }

    static constexpr double bc109 = 420.0, mpsa18 = 900.0, mpsa13 = 100.0;      // their gains

    Filter<8> first { Bjt { 5.0e-14, bc109, 5.0, 80.0 } };
    Filter<6> second { Bjt { 8.0e-14, mpsa18, 5.0, 80.0 } };
    dsp::circuit::GuitarSource guitar;
    dsp::circuit::Section<5, Bjt, Bjt> buffer { Bjt { 5.0e-14, mpsa13, 5.0, 80.0 }, Bjt { 5.0e-14, mpsa13, 5.0, 80.0 } };
    Version version = early;
};
}
