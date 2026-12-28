#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/SlowTransistor.h"

namespace barulheira
{
/** The circuit of a Dallas Rangemaster Treble Booster of 1965 with an OC44.

    One germanium transistor behind a very small capacitor. It takes so much current that the guitar becomes a part of the
    circuit, see GuitarSource. The pot is the load of the transistor. Plus is ground in the real one: here everything is
    drawn upside down, and turned back at both ends. Volts in, volts out. tests/spice/couteiro.py holds the same for ngspice.
*/
class CouteiroCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;

    struct Controls { double boost; Source source; };       // knob 0...1

    CouteiroCircuit()
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        auto& n = booster.net;
        const auto in = n.input(), vcc = n.supply (9.0), plug = guitar.add (n, in);
        const auto base = n.node(), collector = n.node(), emitter = n.node(), wiper = n.node(), out = n.node();
        n.capacitor (plug, base, 5.0e-9);               // C1
        n.resistor (vcc, base, 470.0e3);                // R1
        n.resistor (base, ground, 68.0e3);              // R2
        oc44.add (n, base, collector, emitter);
        n.resistor (emitter, ground, 3.9e3);            // R3
        n.capacitor (emitter, ground, 47.0e-6);         // C3
        boostTop = n.resistor (vcc, wiper, 5.0e3);
        boostBottom = n.resistor (wiper, collector, 5.0e3);
        n.capacitor (wiper, out, 10.0e-9);              // C2
        n.resistor (out, ground, 1.0e6);                // the input of what comes next
        n.output (out);
    }

    void prepare (double rate, const Controls& c)       { set (c); booster.prepare (rate, 0.0); }
    void reset (const Controls& c)                      { set (c); booster.reset(); }
    void setControls (const Controls& c)                { set (c); booster.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto turned = dsp::circuit::Pair (-1.0);
        return booster.process (volts * turned) * turned;
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (booster); }

private:
    void set (const Controls& c)
    {
        const auto share = dsp::circuit::audioTaper (c.boost);
        guitar.set (booster, c.source);
        booster.setOhms (boostTop, 10.0e3 * share);
        booster.setOhms (boostBottom, 10.0e3 * (1.0 - share));
    }

    /** 15 MHz and 10 pF at 6 V: Mullard. Gain, leakage and the first number are estimates, see docs/pedals/couteiro.md. */
    static constexpr dsp::circuit::SlowTransistor oc44 { 4.0e-6, 100.0, 8.0, 50.0, 10.0e-9, 50.0e-9, 40.0e-12, 42.0e-12, 0.35 };

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::FineSection<8, dsp::circuit::Bjt, dsp::circuit::JunctionCharge> booster { oc44.bjt(), oc44.charge() };
    int boostTop = 0, boostBottom = 0;
};
}
