#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Marshall Guv'nor, part numbers as in the drawing by Michael Burgundy.

    Two amplifiers. The Gain pot belongs to both: what it adds to the feedback of the first, it takes from the input of the
    second. Then two red LEDs to ground, and tone controls like those of an amp, all of it without another amplifier.
    Volts in, volts out. tests/spice/chefia.py holds the same circuit for ngspice.
*/
class ChefiaCircuit
{
public:
    struct Controls { double gain, bass, middle, treble, level; };        // knobs 0...1

    ChefiaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = pedal.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto plus = n.node(), minus = n.node(), leg = n.node(), a = n.node(), b = n.node(), c = n.node(), m = n.node(), out = n.node();
            n.capacitor (in, plus, 10.0e-9);            // C5
            n.resistor (plus, half, 1.0e6);             // R3
            n.resistor (minus, leg, 2.2e3);              // R1
            n.capacitor (leg, ground, 100.0e-9);         // C1
            n.capacitor (minus, a, 120.0e-12);          // C2
            gainFirst = n.resistor (minus, a, 50.0e3);
            gainSecond = n.resistor (a, b, 50.0e3);
            n.opAmp (plus, minus, a, bandwidth);

            n.capacitor (b, c, 1.0 / (1.0 / 220.0e-9 + 1.0 / 100.0e-9));     // C3 and C4
            n.resistor (c, m, 10.0e3);                  // R2
            n.resistor (m, out, 680.0e3);               // R6
            n.capacitor (m, out, 220.0e-12);            // C8
            n.opAmp (half, m, out, bandwidth);
            
            // The LEDs draw more than the amplifier in front of them can give without bending, so all of it is one piece.
            const auto o = n.node(), clip = n.node(), t = n.node(), p = n.node(), q = n.node(), wiper = n.node(), k = n.node(), u = n.node(), low = n.node();
            const auto v = n.node(), w = n.node(), last = n.node();
            n.capacitor (out, o, 220.0e-9);             // C9
            n.resistor (o, clip, 1.0e3);                // R7
            n.port (clip, ground);                      // the LEDs
            n.capacitor (clip, t, 4.7e-9);              // C13
            n.capacitor (t, p, 10.0e-9);                // C12
            n.resistor (p, q, 100.0);                   // R11
            middleTop = n.resistor (q, wiper, 5.0e3);
            middleBottom = n.resistor (wiper, ground, 5.0e3);
            n.resistor (clip, k, 1.5e3);                // R9
            n.capacitor (k, wiper, 220.0e-9);           // C11
            n.resistor (k, u, 680.0);                   // R10
            n.capacitor (u, ground, 68.0e-9);           // C6
            n.capacitor (k, low, 100.0e-9);             // C10
            n.resistor (low, ground, 680.0);            // R8
            bassTop = n.resistor (u, low, 5.0e3);
            bassBottom = n.resistor (low, ground, 5.0e3);
            trebleTop = n.resistor (t, v, 5.0e3);
            trebleBottom = n.resistor (v, u, 5.0e3);
            levelTop = n.resistor (v, w, 50.0e3);
            levelBottom = n.resistor (w, ground, 50.0e3);
            n.resistor (w, last, 22.0e3);               // R12
            n.capacitor (last, ground, 470.0e-12);      // C14
            n.resistor (last, ground, 1.0e6);           // the input of what comes next
            n.output (last);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return pedal.process (volts); }

    template <typename Function>
    void forAll (Function&& f)                          { f (pedal); }

private:
    void set (const Controls& c)
    {
        const auto divide = [this] (int top, int bottom, double ohms, double at) { pedal.setOhms (top, ohms * (1.0 - at)); pedal.setOhms (bottom, ohms * at); };
        pedal.setOhms (gainFirst, 100.0e3 * c.gain);
        pedal.setOhms (gainSecond, 100.0e3 * (1.0 - c.gain));
        divide (middleTop, middleBottom, 10.0e3, c.middle);
        divide (bassTop, bassBottom, 10.0e3, 1.0 - c.bass);     // turned up, it takes the tone controls off the ground and C10 to it
        divide (trebleTop, trebleBottom, 10.0e3, c.treble);
        divide (levelTop, levelBottom, 100.0e3, dsp::circuit::audioTaper (c.level));
    }

    static constexpr double supplyVolts = 9.0, bandwidth = 3.0e6;       // TL072
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.66 };

    dsp::circuit::Section<14, dsp::circuit::OutputLimit, dsp::circuit::OutputLimit, dsp::circuit::DiodePair> pedal { rails, rails, { dsp::circuit::DiodePair::redLed, 1, 1 } };

    int gainFirst = 0, gainSecond = 0, middleTop = 0, middleBottom = 0, bassTop = 0, bassBottom = 0, trebleTop = 0, trebleBottom = 0, levelTop = 0, levelBottom = 0;
};
}
