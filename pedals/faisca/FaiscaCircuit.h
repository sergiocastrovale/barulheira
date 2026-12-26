#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss SD-1 Super Overdrive, part numbers as in the drawing by Boss.

    A transistor as input buffer, an amplifier with one diode one way and two the other way in its feedback, tone, level, and
    a second transistor. Everything runs from 9 volts and rests at half of that. The electronic bypass is left out.
    Volts in, volts out. tests/spice/faisca.py holds the same circuit for ngspice.
*/
class FaiscaCircuit
{
public:
    struct Controls { double drive, tone, level; };     // knobs 0...1

    FaiscaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), base = n.node(), emitter = n.node(), out = n.node();
            n.resistor (in, a, 10.0e3);                 // R1
            n.capacitor (a, base, 47.0e-9);             // C1
            n.resistor (base, half, 470.0e3);           // R2
            follower (n, base, emitter, vcc);           // Q5, R3
            n.capacitor (emitter, out, 18.0e-9);        // C2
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
            n.port (minus, out);                        // D4 this way, D5 and D6 back
            n.opAmp (plus, minus, out, bandwidth);      // IC
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto plus = n.node(), wiper = n.node(), minus = n.node(), leg = n.node(), out = n.node();
            n.resistor (in, plus, 10.0e3);              // R7
            n.capacitor (plus, half, 18.0e-9);          // C4
            toneLow = n.resistor (plus, wiper, 10.0e3); // VR3
            toneHigh = n.resistor (wiper, minus, 10.0e3);
            n.capacitor (wiper, leg, 27.0e-9);          // C5
            n.resistor (leg, ground, 470.0);            // R8
            n.resistor (minus, out, 10.0e3);            // R9
            n.capacitor (minus, out, 10.0e-9);          // C6
            n.opAmp (plus, minus, out, bandwidth);      // IC
            n.output (out);
        }
        {
            auto& n = level.net;
            const auto in = n.input(), vcc = n.supply (supplyVolts), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), top = n.node(), wiper = n.node(), b = n.node(), base = n.node(), emitter = n.node(), c = n.node(), out = n.node();
            n.capacitor (in, a, 1.0e-6);                // C7
            n.resistor (a, top, 4.7e3);                 // R10
            levelTop = n.resistor (top, wiper, 5.0e3);  // VR2
            levelBottom = n.resistor (wiper, half, 5.0e3);
            n.resistor (wiper, b, 22.0e3 + 300.0);      // R11 and Q1, which is switched on
            n.capacitor (b, base, 47.0e-9);             // C8
            n.resistor (base, half, 1.0e6);             // R12
            follower (n, base, emitter, vcc);           // Q6, R15
            n.resistor (emitter, c, 1.0e3);             // R16
            n.capacitor (c, out, 1.0e-6);               // C10
            n.resistor (out, ground, 100.0e3);          // R17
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
        tone.setOhms (toneLow, 20.0e3 * sTaper (c.tone));
        tone.setOhms (toneHigh, 20.0e3 * (1.0 - sTaper (c.tone)));
        level.setOhms (levelTop, 10.0e3 * (1.0 - c.level));
        level.setOhms (levelBottom, 10.0e3 * c.level);
    }

    static constexpr double supplyVolts = 9.0, bandwidth = 3.0e6;       // uPC4558C
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.16 };
    static inline const dsp::circuit::Bjt npn { 2.0e-14, 300.0, 1.0, 1.0e9 };       // 2SC732, 2SC945, an ordinary small transistor
    static inline const dsp::circuit::DiodePair diodes { dsp::circuit::DiodePair::silicon, 1, 2 };     // 1S2473

    dsp::circuit::Section<2, dsp::circuit::Bjt> buffer { npn };
    dsp::circuit::Section<2, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> clipper { diodes, rails };
    dsp::circuit::Section<4, dsp::circuit::OutputLimit> tone { rails };
    dsp::circuit::Section<3, dsp::circuit::Bjt> level { npn };
    int drive = 0, toneLow = 0, toneHigh = 0, levelTop = 0, levelBottom = 0;
};
}
