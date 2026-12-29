#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Marshall Shredmaster, part numbers as in the drawing of December 1994.

    Two amplifiers with the Gain pot between them, two silicon diodes to the reference, bass and treble, an amplifier, the
    Contour filter that takes out the middle, and a last amplifier. Volts in, volts out. tests/spice/triturador.py holds the
    same circuit for ngspice.
*/
class TrituradorCircuit
{
public:
    struct Controls { double gain, bass, contour, treble, volume; };        // knobs 0...1

    TrituradorCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = amplifier.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto plus = n.node(), minus = n.node(), leg = n.node(), a = n.node(), b = n.node(), c = n.node(), m = n.node(), out = n.node();
            n.capacitor (in, plus, 10.0e-9);            // C2
            n.resistor (plus, half, 1.0e6);             // R4
            n.resistor (minus, leg, 3.3e3);              // R6
            n.capacitor (leg, ground, 47.0e-9);         // C4
            n.capacitor (minus, a, 100.0e-12);          // C3
            gainFirst = n.resistor (minus, a, 50.0e3);
            gainSecond = n.resistor (a, b, 50.0e3);
            n.opAmp (plus, minus, a, bandwidth);

            n.capacitor (b, c, 1.0 / (1.0 / 220.0e-9 + 1.0 / 100.0e-9));     // C5 and C6
            n.resistor (c, m, 9.4e3);                  // R7 and R8
            n.resistor (m, out, 680.0e3);               // R9
            n.capacitor (m, out, 47.0e-12);            // C7
            n.opAmp (half, m, out, bandwidth);
            
            const auto o = n.node(), clip = n.node(), t = n.node(), p = n.node(), q = n.node(), s = n.node(), wiper = n.node();
            n.capacitor (out, o, 100.0e-9);             // C8
            n.resistor (o, clip, 10.0e3);               // R10
            n.port (clip, half);                        // D2, D3
            n.capacitor (clip, t, 22.0e-9);             // C11
            n.resistor (clip, p, 6.8e3);                // R11
            n.capacitor (p, q, 220.0e-9);               // C10
            n.capacitor (p, s, 22.0e-9);                // C9
            bass = n.resistor (q, s, 50.0e3);
            n.resistor (s, half, 1.0e3);                // R14
            trebleTop = n.resistor (t, wiper, 11.0e3);
            trebleBottom = n.resistor (wiper, q, 11.0e3);
            n.output (wiper);
        }
        {
            auto& n = contour.net;
            const auto plus = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto minus = n.node(), leg = n.node(), a = n.node(), x = n.node(), y = n.node(), z = n.node(), low = n.node(), high = n.node();
            const auto e = n.node(), m = n.node(), out = n.node();
            n.resistor (leg, half, 47.0e3);             // R15
            n.capacitor (leg, minus, 220.0e-9);         // C12
            n.resistor (minus, a, 220.0e3);             // R16
            n.capacitor (minus, a, 2.2e-9);             // C13
            n.opAmp (plus, minus, a, bandwidth);

            n.resistor (a, x, 100.0);                   // R17
            n.capacitor (x, low, 100.0e-9);             // C15
            n.resistor (x, y, 33.0e3);                  // R18
            n.resistor (y, z, 33.0e3);                  // R19
            n.capacitor (x, z, 1.0e-9);                 // C14
            n.capacitor (y, high, 47.0e-9);             // C16
            contourLow = n.resistor (low, half, 50.0e3);
            contourHigh = n.resistor (high, half, 50.0e3);

            n.capacitor (z, e, 220.0e-9);               // C17
            n.resistor (e, m, 100.0e3);                 // R20
            n.resistor (m, out, 100.0e3);               // R21
            n.capacitor (m, out, 1.0e-9);               // C18
            n.opAmp (half, m, out, bandwidth);
            n.output (out);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto w = n.node(), out = n.node();
            volumeTop = n.resistor (in, w, 50.0e3);
            volumeBottom = n.resistor (w, half, 50.0e3);
            n.capacitor (w, out, 220.0e-9);             // C19
            n.resistor (out, ground, 1.0e6);            // R22
            n.resistor (out, ground, 1.0e6);            // the input of what comes next
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return output.process (contour.process (amplifier.process (volts)));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (amplifier); f (contour); f (output); }

private:
    void set (const Controls& c)
    {
        const auto volume = dsp::circuit::audioTaper (c.volume);
        amplifier.setOhms (gainFirst, 100.0e3 * c.gain);
        amplifier.setOhms (gainSecond, 100.0e3 * (1.0 - c.gain));
        amplifier.setOhms (bass, 100.0e3 * dsp::circuit::audioTaper (c.bass));
        amplifier.setOhms (trebleTop, 22.0e3 * (1.0 - c.treble));
        amplifier.setOhms (trebleBottom, 22.0e3 * c.treble);
        contour.setOhms (contourLow, 100.0e3 * c.contour);
        contour.setOhms (contourHigh, 100.0e3 * (1.0 - c.contour));
        output.setOhms (volumeTop, 100.0e3 * (1.0 - volume));
        output.setOhms (volumeBottom, 100.0e3 * volume);
    }

    static constexpr double supplyVolts = 8.4, bandwidth = 3.0e6;       // 9 V less a 1N4007; TL072
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.66 };

    dsp::circuit::Section<11, dsp::circuit::OutputLimit, dsp::circuit::OutputLimit, dsp::circuit::DiodePair> amplifier { rails, rails, { dsp::circuit::DiodePair::silicon, 1, 1 } };
    dsp::circuit::Section<9, dsp::circuit::OutputLimit, dsp::circuit::OutputLimit> contour { rails, rails };
    dsp::circuit::Section<1> output;

    int gainFirst = 0, gainSecond = 0, bass = 0, trebleTop = 0, trebleBottom = 0, contourLow = 0, contourHigh = 0, volumeTop = 0, volumeBottom = 0;
};
}
