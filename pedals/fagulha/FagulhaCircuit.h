#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss OD-1 Over Drive with the small chip, part numbers as in the drawing by Boss.

    A transistor as input buffer, an amplifier with one diode one way and two the other way in its feedback, an amplifier
    without gain that takes highs away, level, and a second transistor. Everything runs from 9 volts and rests at half of that.
    The electronic bypass is left out. Volts in, volts out. tests/spice/fagulha.py holds the same circuit for ngspice.
*/
class FagulhaCircuit
{
public:
    struct Controls { double drive, level; };     // knobs 0...1

    FagulhaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), base = n.node(), emitter = n.node(), out = n.node();
            n.resistor (in, a, 1.0e3);                  // R1
            n.capacitor (a, base, 47.0e-9);             // C1
            n.resistor (base, half, 470.0e3);           // R2
            follower (n, base, emitter, vcc);           // Q6, R3
            n.capacitor (emitter, out, 4.7e-9);         // C2
            n.resistor (out, half, 100.0e3);            // R4
            n.output (out);
        }
        {
            auto& n = clipper.net;
            const auto plus = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto minus = n.node(), out = n.node(), leg = n.node();
            n.resistor (minus, leg, 4.7e3);             // R6
            n.capacitor (leg, half, 47.0e-9);           // C3
            drive = n.resistor (minus, out, 33.0e3);    // R5, VR1
            n.port (minus, out);                        // D5 this way, D6 and D7 back
            n.opAmp (plus, minus, out, bandwidth);      // IC
            n.output (out);
        }
        {
            auto& n = filter.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto minus = n.node(), out = n.node();
            n.resistor (in, minus, 10.0e3);             // R7
            n.resistor (minus, out, 10.0e3);            // R8
            n.capacitor (minus, out, 18.0e-9);          // C4
            n.opAmp (half, minus, out, bandwidth);      // IC
            n.output (out);
        }
        {
            auto& n = level.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), top = n.node(), wiper = n.node(), b = n.node(), base = n.node(), emitter = n.node(), c = n.node(), out = n.node();
            n.capacitor (in, a, 1.0e-6);                // C5
            n.resistor (a, top, 4.7e3);                 // R10
            levelTop = n.resistor (top, wiper, 5.0e3);  // VR2
            levelBottom = n.resistor (wiper, half, 5.0e3);
            n.resistor (wiper, b, 300.0);               // Q1, which is switched on
            n.capacitor (b, base, 47.0e-9);             // C7
            n.resistor (base, half, 1.0e6);             // R12
            follower (n, base, emitter, vcc);           // Q7, R13
            n.resistor (emitter, c, 1.0e3);             // R14
            n.capacitor (c, out, 1.0e-6);               // C8
            n.resistor (out, ground, 100.0e3);          // R15
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return level.process (filter.process (clipper.process (buffer.process (volts))));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (clipper); f (filter); f (level); }

private:
    static void follower (dsp::circuit::Netlist& n, int base, int emitter, int vcc)
    {
        n.resistor (emitter, dsp::circuit::Netlist::ground, 10.0e3);
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, vcc, vcc, emitter);               // collector current
    }

    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        clipper.setOhms (drive, 33.0e3 + 1.0e6 * c.drive);
        level.setOhms (levelTop, 10.0e3 * (1.0 - c.level));
        level.setOhms (levelBottom, 10.0e3 * c.level);
    }

    static constexpr double supplyVolts = 9.0, bandwidth = 3.0e6;       // JRC4558D
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.16 };
    static inline const dsp::circuit::Bjt npn { 2.0e-14, 300.0, 1.0, 1.0e9 };       // an ordinary small transistor
    static inline const dsp::circuit::DiodePair diodes { dsp::circuit::DiodePair::silicon, 1, 2 };     // 1S2473

    dsp::circuit::Section<2, dsp::circuit::Bjt> buffer { npn };
    dsp::circuit::Section<2, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> clipper { diodes, rails };
    dsp::circuit::Section<2, dsp::circuit::OutputLimit> filter { rails };
    dsp::circuit::Section<3, dsp::circuit::Bjt> level { npn };
    int drive = 0, levelTop = 0, levelBottom = 0;
};
}
