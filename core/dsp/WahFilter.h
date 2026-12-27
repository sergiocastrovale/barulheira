#pragma once

#include "GuitarSource.h"
#include "Section.h"

namespace barulheira::dsp::circuit
{
/** The wah of the V846, which most others have copied: a coil and a capacitor make the peak, and the treadle sets how much of the
    output comes back through that capacitor. Part numbers are those of the V846.
    memories: capacitors and coils, together with the two of a guitar if it is plugged straight in. */
template <size_t memories>
struct WahFilter
{
    struct Parts
    {
        double emitter, bias;                   // R4 and R8 in ohms
        double smoothing;                       // C3 in farads
        double coil, coilOhms;                  // L1 in henries, and its wire
        double entry = 10.0e-9, sweep = 10.0e-9;    // C1 and C2 in farads
    };

    explicit WahFilter (const Bjt& q) : section (q, q) {}

    void build (Netlist& n, int in, const Parts& p)
    {
        constexpr auto ground = Netlist::ground;
        const auto vcc = n.supply (9.0);
        const auto a = n.node(), b1 = n.node(), tank = n.node(), coil = n.node(), bias = n.node(), c1 = n.node(), e1 = n.node();
        const auto out = n.node(), wiper = n.node(), b2 = n.node(), c2 = n.node(), e2 = n.node();
        n.resistor (in, a, 68.0e3);
        n.capacitor (a, b1, p.entry);
        n.resistor (b1, tank, 1.5e3);
        n.resistor (tank, bias, 33.0e3);
        n.resistor (tank, coil, p.coilOhms);
        n.inductor (coil, bias, p.coil);
        n.resistor (bias, ground, p.bias);
        n.capacitor (bias, ground, p.smoothing);
        transistor (n, b1, c1, e1);                 // Q1
        n.resistor (e1, ground, p.emitter);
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
        n.capacitor (e2, tank, p.sweep);
        n.resistor (out, ground, 1.0e6);            // the input of what comes next
        n.output (out);
    }

    /** What the pot takes of the output: 1 with the heel down. */
    void set (double share)
    {
        section.setOhms (top, 100.0e3 * (1.0 - share));
        section.setOhms (bottom, 100.0e3 * share);
    }

    GuitarSource guitar;
    Section<memories, Bjt, Bjt> section;

private:
    static void transistor (Netlist& n, int base, int collector, int emitter)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    int top = 0, bottom = 0;
};
}
