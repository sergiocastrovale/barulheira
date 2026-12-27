#pragma once

#include "dsp/WahFilter.h"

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
            first.build (n, first.guitar.add (n, n.input()), { .emitter = 470.0, .bias = 100.0e3, .smoothing = 4.0e-6, .coil = 0.51, .coilOhms = 45.0 });
        }
        {
            auto& n = second.section.net;
            second.build (n, n.input(), { .emitter = 390.0, .bias = 82.0e3, .smoothing = 4.7e-6, .coil = 0.5, .coilOhms = 15.0 });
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

    dsp::circuit::WahFilter<8> first { Bjt { 5.0e-14, bc109, 5.0, 80.0 } };
    dsp::circuit::WahFilter<6> second { Bjt { 8.0e-14, mpsa18, 5.0, 80.0 } };
    dsp::circuit::GuitarSource guitar;
    dsp::circuit::Section<5, Bjt, Bjt> buffer { Bjt { 5.0e-14, mpsa13, 5.0, 80.0 }, Bjt { 5.0e-14, mpsa13, 5.0, 80.0 } };
    Version version = early;
};
}
