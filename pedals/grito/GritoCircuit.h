#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an Ibanez TS808 Tube Screamer with a JRC4558D.

    A transistor as input buffer, an amplifier with two diodes in its feedback, tone, level, and a second transistor.
    Everything runs from 9 volts and rests at half of that. The parts have no numbers in the drawings, so here they are
    named by what they do. Volts in, volts out. tests/spice/grito.py holds the same circuit for ngspice.
*/
class GritoCircuit
{
public:
    struct Controls { double drive, tone, level; };     // knobs 0...1

    GritoCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a1 = n.node(), base = n.node(), emitter = n.node(), out = n.node();
            n.capacitor (in, a1, 20.0e-9);
            n.resistor (a1, base, 1.0e3);
            follower (n, base, emitter, vcc, half);
            n.capacitor (emitter, out, 1.0e-6);
            n.resistor (out, half, 10.0e3);
            n.output (out);
        }
        {
            auto& n = clipper.net;
            const auto plus = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto minus = n.node(), out = n.node(), leg = n.node();
            n.capacitor (minus, leg, 47.0e-9);
            n.resistor (leg, half, 4.7e3);              // to ground in one of the drawings, which is the same for the signal
            n.capacitor (minus, out, 51.0e-12);
            drive = n.resistor (minus, out, 51.0e3);
            n.port (minus, out);                        // the diodes
            n.opAmp (plus, minus, out, bandwidth);
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto plus = n.node(), wiper = n.node(), minus = n.node(), leg = n.node(), out = n.node();
            n.resistor (in, plus, 1.0e3);
            n.capacitor (plus, ground, 220.0e-9);
            n.resistor (plus, half, 10.0e3);
            toneLow = n.resistor (plus, wiper, 10.0e3);
            toneHigh = n.resistor (wiper, minus, 10.0e3);
            n.capacitor (wiper, leg, 220.0e-9);
            n.resistor (leg, ground, 220.0);
            n.resistor (minus, out, 1.0e3);
            n.opAmp (plus, minus, out, bandwidth);
            n.output (out);
        }
        {
            auto& n = level.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), top = n.node(), wiper = n.node(), base = n.node(), emitter = n.node(), b = n.node(), out = n.node();
            n.capacitor (in, a, 1.0e-6);
            n.resistor (a, top, 1.0e3);
            levelTop = n.resistor (top, wiper, 50.0e3);
            levelBottom = n.resistor (wiper, half, 50.0e3);
            n.capacitor (wiper, base, 100.0e-9);
            follower (n, base, emitter, vcc, half);
            n.resistor (emitter, b, 100.0);
            n.capacitor (b, out, 10.0e-6);
            n.resistor (out, ground, 10.0e3);
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return level.process (tone.process (clipper.process (buffer.process (volts))));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (clipper); f (tone); f (level); }

private:
    static void follower (dsp::circuit::Netlist& n, int base, int emitter, int vcc, int half)
    {
        n.resistor (base, half, 510.0e3);
        n.resistor (emitter, dsp::circuit::Netlist::ground, 10.0e3);
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, vcc, vcc, emitter);               // collector current
    }

    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        clipper.setOhms (drive, 51.0e3 + 500.0e3 * audioTaper (c.drive));
        tone.setOhms (toneLow, 20.0e3 * sTaper (c.tone));
        tone.setOhms (toneHigh, 20.0e3 * (1.0 - sTaper (c.tone)));
        level.setOhms (levelTop, 100.0e3 * (1.0 - c.level));
        level.setOhms (levelBottom, 100.0e3 * c.level);
    }

    static constexpr double supplyVolts = 9.0, bandwidth = 3.0e6;       // JRC4558D
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.16 };
    static inline const dsp::circuit::Bjt npn { 2.0e-14, 300.0, 1.0, 1.0e9 };       // 2SC1815, an ordinary small transistor
    static inline const dsp::circuit::DiodePair diodes { dsp::circuit::DiodePair::silicon, 1, 1 };

    dsp::circuit::Section<2, dsp::circuit::Bjt> buffer { npn };
    dsp::circuit::Section<3, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> clipper { diodes, rails };
    dsp::circuit::Section<3, dsp::circuit::OutputLimit> tone { rails };
    dsp::circuit::Section<3, dsp::circuit::Bjt> level { npn };
    int drive = 0, toneLow = 0, toneHigh = 0, levelTop = 0, levelBottom = 0;
};
}
