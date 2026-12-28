#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/SlowTransistor.h"

namespace barulheira
{
/** The circuit of a ZVEX Fuzz Factory with two AC128. No part has a number in the drawings.

    A silicon transistor as a booster, and two germanium ones behind it that set each other. Four of the five knobs are the
    resistors around those two, so each changes what the others do. Stab starves the whole circuit through a resistor without
    a capacitor behind it, so its own signal reaches all of it over the supply: then it squeals. Volts in, volts out.
    tests/spice/fabrica.py holds the same for ngspice.
*/
class FabricaCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;
    static constexpr bool neverRests = true;            // it can play on its own

    struct Controls { double volume, gate, comp, drive, stab; Source source; };     // knobs 0...1

    FabricaCircuit()
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        auto& n = fuzz.net;
        const auto in = n.input(), battery = n.supply (9.0), plug = guitar.add (n, in);
        const auto supply = n.node(), b1 = n.node(), c1 = n.node(), b2 = n.node(), c2 = n.node(), gated = n.node();
        const auto e3 = n.node(), c3 = n.node(), wiper = n.node(), top = n.node(), v = n.node(), o = n.node(), out = n.node();
        stab = n.resistor (battery, supply, 1.0);

        n.capacitor (plug, b1, 10.0e-6);
        n.resistor (c1, b1, 220.0e3);
        n.resistor (supply, c1, 10.0e3);
        n.port (b1, ground, b1, ground);                // 2N3904, base current
        n.port (b1, c1, c1, ground);                    // collector current

        n.capacitor (c1, b2, 100.0e-9);
        n.resistor (b2, e3, 47.0e3);
        q2.addPnp (n, b2, c2, supply);
        n.resistor (c2, gated, 470.0);
        gate = n.resistor (gated, ground, 5.0e3);

        q3.addPnp (n, c2, c3, e3);
        comp = n.resistor (supply, e3, 5.0e3);
        driveTop = n.resistor (supply, wiper, 5.0e3);
        driveBottom = n.resistor (wiper, e3, 5.0e3);
        n.capacitor (supply, wiper, 10.0e-6);

        n.resistor (c3, top, 5.1e3);
        volumeTop = n.resistor (top, v, 2.5e3);
        volumeBottom = n.resistor (v, ground, 2.5e3);
        n.capacitor (v, o, 10.0e-6);
        n.resistor (o, ground, 220.0e3);
        // The input of what comes next. Its capacitor keeps away the voltage that the one before holds for seconds after a turn of Volume.
        n.capacitor (o, out, 100.0e-9);
        n.resistor (out, ground, 1.0e6);
        n.output (out);
    }

    void prepare (double rate, const Controls& c)       { set (c); fuzz.prepare (rate, 0.0); }
    void reset (const Controls& c)                      { set (c); fuzz.reset(); }
    void setControls (const Controls& c)                { set (c); fuzz.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return fuzz.process (volts); }

    template <typename Function>
    void forAll (Function&& f)                          { f (fuzz); }

private:
    void set (const Controls& c)
    {
        guitar.set (fuzz, c.source);
        fuzz.setOhms (stab, 5.0e3 * (1.0 - c.stab));
        fuzz.setOhms (gate, 10.0e3 * (1.0 - c.gate));
        fuzz.setOhms (comp, 10.0e3 * (1.0 - c.comp));
        fuzz.setOhms (driveTop, 10.0e3 * c.drive);
        fuzz.setOhms (driveBottom, 10.0e3 * (1.0 - c.drive));
        fuzz.setOhms (volumeTop, 5.0e3 * (1.0 - c.volume));
        fuzz.setOhms (volumeBottom, 5.0e3 * c.volume);
    }

    /** The AC128 of Careta. Its gains are within what builders of this pedal recommend. */
    static constexpr dsp::circuit::SlowTransistor q2 { 19.0e-6, 80.0, 20.0, 50.0, 0.1e-6, 0.5e-6, 150.0e-12, 390.0e-12, 0.35 },
                                                  q3 { 19.0e-6, 120.0, 20.0, 50.0, 0.1e-6, 0.5e-6, 150.0e-12, 390.0e-12, 0.35 };

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::FineSection<13, dsp::circuit::Bjt, dsp::circuit::Bjt, dsp::circuit::JunctionCharge, dsp::circuit::Bjt, dsp::circuit::JunctionCharge> fuzz {
        { 6.7e-15, 250.0, 0.7, 74.0 }, q2.bjt(), q2.charge(), q3.bjt(), q3.charge() };
    int stab = 0, gate = 0, comp = 0, driveTop = 0, driveBottom = 0, volumeTop = 0, volumeBottom = 0;
};
}
