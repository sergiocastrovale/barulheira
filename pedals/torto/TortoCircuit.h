#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/SlowTransistor.h"

namespace barulheira
{
/** The circuit of a Sola Sound Tone Bender Professional MkII of 1966/67, with three OC75.

    A gain stage in front of what is nearly a Fuzz Face. Nothing sets the current of the first transistor but its own
    leakage, so it only just conducts, and cuts off half of what comes in. Volts in, volts out.
    tests/spice/torto.py holds the same for ngspice.
*/
class TortoCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;
    struct Controls { double level, attack; Source source; };       // knobs 0...1

    TortoCircuit()
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        auto& n = section.net;
        const auto in = n.input(), vcc = n.supply (9.0), plug = guitar.add (n, in);
        const auto b1 = n.node(), c1 = n.node(), b2 = n.node(), c2 = n.node(), e3 = n.node(), c3 = n.node();
        const auto o = n.node(), wiper = n.node(), v = n.node(), out = n.node();
        n.capacitor (plug, ground, 10.0e-9);        // C1
        n.capacitor (plug, b1, 5.0e-6);             // C2
        n.resistor (b1, ground, 10.0e3);            // R1
        q1.add (n, b1, c1, ground);
        n.resistor (vcc, c1, 10.0e3);               // R2
        n.capacitor (c1, b2, 100.0e-9);             // C3
        q2.add (n, b2, c2, ground);
        n.resistor (vcc, c2, 47.0e3);               // R3
        q3.add (n, c2, c3, e3);
        n.resistor (vcc, o, 470.0);                 // R4
        n.resistor (o, c3, 8.2e3);                  // R5
        n.resistor (e3, b2, 100.0e3);               // R6
        attackTop = n.resistor (e3, wiper, 500.0);
        attackBottom = n.resistor (wiper, ground, 500.0);
        n.capacitor (wiper, ground, 5.0e-6);        // C4
        n.capacitor (o, v, 10.0e-9);                // C5
        levelTop = n.resistor (v, out, 50.0e3);
        levelBottom = n.resistor (out, ground, 50.0e3);
        n.resistor (out, ground, 1.0e6);            // the input of what comes next
        n.output (out);
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        section.prepare (rate, 0.0);
    }

    void reset (const Controls& c)
    {
        set (c);
        section.reset();
    }

    void setControls (const Controls& c)
    {
        set (c);
        section.refresh();
    }

    /** The battery is the other way round than drawn here, so everything in the real one is upside down. */
    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const dsp::circuit::Pair turned (-1.0);
        return section.process (volts * turned) * turned;
    }

    template <typename Function>
    void forAll (Function&& f)                      { f (section); }

private:
    void set (const Controls& c)
    {
        const auto level = dsp::circuit::audioTaper (c.level);
        guitar.set (section, c.source);
        section.setOhms (attackTop, 1.0e3 * (1.0 - c.attack));
        section.setOhms (attackBottom, 1.0e3 * c.attack);
        section.setOhms (levelTop, 100.0e3 * (1.0 - level));
        section.setOhms (levelBottom, 100.0e3 * level);
    }

    /** OC75. Gain and speed from its data sheet. The rest makes the voltages at rest those measured on a real unit:
        the third number sets the leakage, 4.5 microamperes in the first one, as in the data sheet, and 2.5 in the others. */
    static constexpr dsp::circuit::SlowTransistor oc75 (double gain, double reverse)
    {
        return { 10.0e-6, gain, reverse, 50.0, 0.22e-6, 1.0e-6, 100.0e-12, 156.0e-12, 0.35 };
    }

    const dsp::circuit::SlowTransistor q1 = oc75 (70.0, 2.29), q2 = oc75 (70.0, 4.24), q3 = oc75 (100.0, 4.16);

    using Bjt = dsp::circuit::Bjt;
    using Charge = dsp::circuit::JunctionCharge;

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::FineSection<16, Bjt, Charge, Bjt, Charge, Bjt, Charge> section { q1.bjt(), q1.charge(), q2.bjt(), q2.charge(), q3.bjt(), q3.charge() };
    int attackTop = 0, attackBottom = 0, levelTop = 0, levelBottom = 0;
};
}
