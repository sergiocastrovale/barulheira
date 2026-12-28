#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of the first Marshall Bluesbreaker pedal, part numbers as in the drawing of General Guitar Gadgets.

    Two amplifiers. The Gain pot belongs to both: what it adds to the feedback of the first, it takes from the input of the
    second. That one has two times two diodes in its feedback, with a resistor in front that keeps them soft. The second
    version has two smaller resistors in the first amplifier. Volts in, volts out. tests/spice/quebra.py holds the same for ngspice.
*/
class QuebraCircuit
{
public:
    enum Version { first, second };

    struct Controls { double gain, tone, volume; Version version; };        // knobs 0...1

    QuebraCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = amplifier.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto plus = n.node(), minus = n.node(), a = n.node(), x = n.node(), y = n.node();
            const auto b = n.node(), c = n.node(), d = n.node(), e = n.node(), m = n.node(), out = n.node(), f = n.node();
            n.capacitor (in, plus, 10.0e-9);            // C1
            n.resistor (plus, half, 1.0e6);             // R4

            n.capacitor (x, ground, 10.0e-9);           // C3
            r2 = n.resistor (x, minus, 27.0e3);
            n.capacitor (x, y, 10.0e-9);                // C2
            r3 = n.resistor (y, minus, 33.0e3);
            n.capacitor (minus, a, 47.0e-12);           // C4
            gainFirst = n.resistor (minus, a, 50.0e3);
            gainSecond = n.resistor (a, b, 50.0e3);
            n.opAmp (plus, minus, a, bandwidth);

            n.capacitor (b, c, 220.0e-9);               // C6
            n.resistor (c, d, 4.7e3);                   // R8
            n.capacitor (d, e, 220.0e-9);               // C7
            n.resistor (e, m, 4.7e3);                   // R7
            n.resistor (d, half, 1.0e9);                // between two capacitors: gives it a voltage at rest

            n.resistor (m, out, 220.0e3);               // R10
            n.resistor (m, f, 6.8e3);                   // R11
            n.port (f, out);                            // D1 to D4
            n.opAmp (half, m, out, bandwidth);
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto t = n.node(), wiper = n.node(), u = n.node(), v = n.node(), z = n.node(), out = n.node();
            n.resistor (in, t, 1.0e3);                  // R9
            toneTop = n.resistor (t, wiper, 12.5e3);
            toneBottom = n.resistor (wiper, u, 12.5e3);
            n.capacitor (u, half, 10.0e-9);             // C8
            n.resistor (wiper, v, 6.8e3);               // R12
            n.capacitor (v, half, 10.0e-9);             // C9
            volumeTop = n.resistor (v, z, 50.0e3);
            volumeBottom = n.resistor (z, half, 50.0e3);
            n.capacitor (z, out, 100.0e-9);             // C10
            n.resistor (out, ground, 1.5e6);            // R13
            n.resistor (out, ground, 1.0e6);            // the input of what comes next
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); tone.prepare (rate, amplifier.prepare (rate, 0.0)); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return tone.process (amplifier.process (volts)); }

    template <typename Function>
    void forAll (Function&& f)                          { f (amplifier); f (tone); }

private:
    void set (const Controls& c)
    {
        const auto volume = dsp::circuit::audioTaper (c.volume);
        amplifier.setOhms (r2, c.version == first ? 27.0e3 : 4.7e3);
        amplifier.setOhms (r3, c.version == first ? 33.0e3 : 3.3e3);
        amplifier.setOhms (gainFirst, 100.0e3 * c.gain);
        amplifier.setOhms (gainSecond, 100.0e3 * (1.0 - c.gain));
        tone.setOhms (toneTop, 25.0e3 * (1.0 - c.tone));
        tone.setOhms (toneBottom, 25.0e3 * c.tone);
        tone.setOhms (volumeTop, 100.0e3 * (1.0 - volume));
        tone.setOhms (volumeBottom, 100.0e3 * volume);
    }

    static constexpr double supplyVolts = 8.4, bandwidth = 3.0e6;       // 9 V less a 1N4001; TL072
    static inline const dsp::circuit::OutputLimit rails { 0.0, supplyVolts, 1.66 };

    dsp::circuit::Section<8, dsp::circuit::OutputLimit, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> amplifier {
        rails, { dsp::circuit::DiodePair::silicon, 2, 2 }, rails };
    dsp::circuit::Section<3> tone;

    int r2 = 0, r3 = 0, gainFirst = 0, gainSecond = 0, toneTop = 0, toneBottom = 0, volumeTop = 0, volumeBottom = 0;
};
}
