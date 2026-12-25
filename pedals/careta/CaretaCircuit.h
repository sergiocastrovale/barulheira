#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/SlowTransistor.h"

namespace barulheira
{
/** The circuit of a Dallas Arbiter Fuzz Face, with silicon transistors as from about 1969 on, or germanium ones as from 1966 on.

    Two transistors, and a resistor that sets both. The first one is so hungry for current that the guitar becomes a part
    of the circuit, see GuitarSource. The germanium transistors are slow, and lose highs. Volts in, volts out.
    tests/spice/careta.py holds the same for ngspice.
*/
class CaretaCircuit
{
public:
    enum Version { silicon, germanium };
    using Source = dsp::circuit::GuitarSource::Kind;

    struct Controls { double volume, fuzz; Version version; Source source; };      // knobs 0...1

    void prepare (double rate, const Controls& c)
    {
        version = c.version;
        for (auto& f : fuzzes)
        {
            f.set (c);
            f.section.prepare (rate, 0.0);
        }
    }

    void reset (const Controls& c)
    {
        version = c.version;
        for (auto& f : fuzzes)
        {
            f.set (c);
            f.section.reset();
        }
    }

    void setControls (const Controls& c)
    {
        auto& f = fuzzes[(size_t) c.version];
        f.set (c);

        if (std::exchange (version, c.version) != c.version)
            f.section.reset();
        else
            f.section.refresh();
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)       { return fuzzes[(size_t) version].process (volts); }

    template <typename Function>
    void forAll (Function&& f)                                  { f (fuzzes[(size_t) version].section); }

private:
    using Transistor = dsp::circuit::SlowTransistor;

    /** One pedal. The battery of the germanium one is the other way round, so everything in it is upside down. */
    struct Fuzz
    {
        Fuzz (const Transistor& q1, const Transistor& q2, double r2, double turned) : section (q1.bjt(), q1.charge(), q2.bjt(), q2.charge()), polarity (turned)
        {
            constexpr auto ground = dsp::circuit::Netlist::ground;
            auto& n = section.net;
            const auto in = n.input(), vcc = n.supply (9.0), plug = guitar.add (n, in);
            const auto b1 = n.node(), c1 = n.node(), e2 = n.node(), c2 = n.node(), o = n.node(), wiper = n.node(), v = n.node(), out = n.node();
            n.capacitor (plug, b1, 2.2e-6);             // C1
            q1.add (n, b1, c1, ground);
            n.resistor (vcc, c1, 33.0e3);               // R1
            q2.add (n, c1, c2, e2);
            n.resistor (vcc, o, r2);                    // R2
            n.resistor (o, c2, 8.2e3);                  // R3
            n.resistor (e2, b1, 100.0e3);               // R4
            fuzzTop = n.resistor (e2, wiper, 500.0);
            fuzzBottom = n.resistor (wiper, ground, 500.0);
            n.capacitor (wiper, ground, 20.0e-6);       // C2
            n.capacitor (o, v, 10.0e-9);                // C3
            volumeTop = n.resistor (v, out, 250.0e3);
            volumeBottom = n.resistor (out, ground, 250.0e3);
            n.resistor (out, ground, 1.0e6);            // the input of what comes next
            n.output (out);
        }

        void set (const Controls& c)
        {
            const auto volume = dsp::circuit::audioTaper (c.volume);
            guitar.set (section, c.source);
            section.setOhms (fuzzTop, 1.0e3 * (1.0 - c.fuzz));
            section.setOhms (fuzzBottom, 1.0e3 * c.fuzz);
            section.setOhms (volumeTop, 500.0e3 * (1.0 - volume));
            section.setOhms (volumeBottom, 500.0e3 * volume);
        }

        forcedinline dsp::circuit::Pair process (dsp::circuit::Pair volts)
        {
            return section.process (volts * dsp::circuit::Pair (polarity)) * dsp::circuit::Pair (polarity);
        }

        dsp::circuit::GuitarSource guitar;
        dsp::circuit::FineSection<11, dsp::circuit::Bjt, dsp::circuit::JunctionCharge, dsp::circuit::Bjt, dsp::circuit::JunctionCharge> section;
        double polarity;
        int fuzzTop = 0, fuzzBottom = 0, volumeTop = 0, volumeBottom = 0;
    };

    /** AC128, from its data sheet: base voltage, leakage, 1.5 MHz, 100 pF at 5 V. Gains and leakage are those of good ones. */
    static constexpr Transistor ac128 (double gain)     { return { 19.0e-6, gain, 20.0, 50.0, 0.1e-6, 0.5e-6, 150.0e-12, 390.0e-12, 0.35 }; }
    static constexpr Transistor bc108c { 5.0e-14, 420.0, 5.0, 80.0, 0.5e-9, 10.0e-9, 9.0e-12, 7.0e-12, 0.6 };

    std::array<Fuzz, 2> fuzzes { Fuzz { bc108c, bc108c, 330.0, 1.0 }, Fuzz { ac128 (50.0), ac128 (100.0), 470.0, -1.0 } };
    Version version = silicon;
};
}
