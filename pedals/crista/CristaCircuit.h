#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an EarthQuaker Devices Plumes, part numbers as in PedalPCB's trace.

    Input buffer, clipping amplifier with three choices of diodes, tone, level. The op amps run
    from +9 and -9 volts. Volts in, volts out. tests/spice/crista.py holds the same circuit for ngspice.
*/
class CristaCircuit
{
public:
    enum Clipping { leds, openLoop, silicon };
    struct Controls { double gain, tone, level; Clipping clipping; };     // knobs 0...1

    CristaCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), a1 = n.node(), a2 = n.node(), a3 = n.node();
            n.resistor (in, a1, 1.0e3);                 // R2
            n.capacitor (a1, a2, 33.0e-9);              // C1
            n.resistor (a2, ground, 10.0e6);            // R3
            n.opAmp (a2, a3, a3, bandwidth);            // IC1.1
            n.output (a3);
        }
        {
            auto& n = clipper.net;
            const auto in = n.input(), plus = n.node(), minus = n.node(), out = n.node(), leg = n.node();
            n.capacitor (in, plus, 1.0e-6);             // C2
            n.resistor (plus, ground, 10.0e3);          // R4
            treble = n.capacitor (minus, out, 56.0e-12);    // C3 and the diodes' own
            n.capacitor (minus, leg, 100.0e-9);         // C4
            n.resistor (leg, ground, 4.7e3);            // R6
            gain = n.resistor (minus, out, 47.0e3);     // R5 and GAIN
            n.port (minus, out);                        // D1...D5
            n.opAmp (plus, minus, out, bandwidth);      // IC2.1
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), plus = n.node(), wiper = n.node(), minus = n.node(), leg = n.node(), out = n.node();
            n.resistor (in, plus, 1.0e3);               // R7
            n.capacitor (plus, ground, 47.0e-9);        // C5
            n.resistor (plus, ground, 10.0e3);          // R8
            toneLow = n.resistor (plus, wiper, 10.0e3);
            toneHigh = n.resistor (wiper, minus, 10.0e3);
            n.capacitor (wiper, leg, 470.0e-9);         // C6
            n.resistor (leg, ground, 330.0);            // R9
            n.resistor (minus, out, 1.0e3);             // R10
            n.capacitor (minus, out, 56.0e-12);         // C7
            n.opAmp (plus, minus, out, bandwidth);      // IC2.2
            n.output (out);
        }
        {
            auto& n = level.net;
            const auto in = n.input(), a = n.node(), b = n.node(), wiper = n.node(), out = n.node();
            n.resistor (in, a, 1.0e3);                  // R11
            n.capacitor (a, b, 1.0e-6);                 // C8
            levelTop = n.resistor (b, wiper, 50.0e3);
            levelBottom = n.resistor (wiper, ground, 50.0e3);
            n.capacitor (wiper, out, 1.0e-6);           // C9
            n.resistor (out, ground, 1.0e6);            // R12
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
    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        clipper.setOhms (gain, 47.0e3 + 1.0e6 * audioTaper (c.gain));       // audio taper, after one builder's trace. Both schematics print B1M
        clipper.setFarads (treble, 56.0e-12 + (c.clipping == leds ? 30.0e-12 : c.clipping == silicon ? 6.0e-12 : 0.0));

        if (std::exchange (fitted, c.clipping) != c.clipping)
            clipper.setDevice<0> (c.clipping == leds ? DiodePair (DiodePair::redLed, 1, 1) : c.clipping == silicon ? DiodePair (DiodePair::silicon, 1, 2) : DiodePair::none());

        tone.setOhms (toneLow, 20.0e3 * sTaper (c.tone));
        tone.setOhms (toneHigh, 20.0e3 * (1.0 - sTaper (c.tone)));
        level.setOhms (levelTop, 100.0e3 * (1.0 - c.level));
        level.setOhms (levelBottom, 100.0e3 * c.level);
    }

    // TL072. The supply is 9 V less a Schottky diode, and what the TC1044 makes of it.
    static constexpr double bandwidth = 3.0e6;
    static inline const dsp::circuit::OutputLimit rails { -8.4, 8.75, 1.66 };

    dsp::circuit::Section<2, dsp::circuit::OutputLimit> buffer { rails };
    dsp::circuit::Section<4, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> clipper { dsp::circuit::DiodePair::none(), rails };
    dsp::circuit::Section<4, dsp::circuit::OutputLimit> tone { rails };
    dsp::circuit::Section<2> level;
    Clipping fitted = openLoop;
    int gain = 0, treble = 0, toneLow = 0, toneHigh = 0, levelTop = 0, levelBottom = 0;
};
}
