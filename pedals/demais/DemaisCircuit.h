#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an MXR Distortion+ of the late seventies, part numbers as in Aion's trace of 2024.

    One 741 with two germanium diodes behind it. The Distortion pot sits in the leg of the feedback, together with a
    capacitor, so more gain also means less bass. The 741 is slow, so it is built from its input stage, its compensation
    capacitor and its supply limits. Volts in, volts out. tests/spice/demais.py holds the same circuit for ngspice.
*/
class DemaisCircuit
{
public:
    struct Controls { double output, distortion; };     // knobs 0...1

    /** What differs in other pedals with the same circuit. */
    struct Parts
    {
        double bias = 1.0e6, coupling = 1.0e-6, volume = 50.0e3;    // R2, C7, the Output pot
        dsp::circuit::DiodePair::Type diode = dsp::circuit::DiodePair::germanium;
    };

    DemaisCircuit() : DemaisCircuit (Parts {}) {}

    explicit DemaisCircuit (const Parts& parts)
        : volumeOhms (parts.volume), clipper { { bandwidth, speed, speed, compensation }, { room + bend, supplyVolts - room - bend }, { parts.diode, 1, 1 } }
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        auto& n = clipper.net;
        const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
        const auto a = n.node(), plus = n.node(), minus = n.node(), b = n.node(), leg = n.node();
        const auto slow = n.node(), follower = n.node(), out = n.node(), c = n.node(), diodes = n.node(), wiper = n.node();
        n.capacitor (in, a, 10.0e-9);                   // C4
        n.resistor (a, plus, 10.0e3);                   // R1
        n.resistor (plus, half, parts.bias);            // R2

        // IC1, a 741
        n.port (plus, minus, ground, slow);
        n.capacitor (slow, ground, compensation);
        n.resistor (slow, half, openLoopGain / (juce::MathConstants<double>::twoPi * bandwidth * compensation));
        n.port (slow, ground);
        n.idealOpAmp (slow, follower, follower);
        n.resistor (follower, out, 75.0);

        n.resistor (minus, out, 1.0e6);                 // R3
        n.capacitor (minus, b, 47.0e-9);                // C6
        n.resistor (b, leg, 4.7e3);                     // R4
        distortion = n.resistor (leg, ground, 250.0e3);

        n.capacitor (out, c, parts.coupling);           // C7
        n.resistor (c, diodes, 10.0e3);                 // R5
        n.capacitor (diodes, ground, 1.0e-9);           // C8
        n.port (diodes, ground);                        // D2, D3
        outputTop = n.resistor (diodes, wiper, 25.0e3);
        outputBottom = n.resistor (wiper, ground, 25.0e3);
        n.output (wiper);
    }

    void prepare (double rate, const Controls& c)       { set (c); clipper.prepare (rate, 0.0); }
    void reset (const Controls& c)                      { set (c); clipper.reset(); }
    void setControls (const Controls& c)                { set (c); clipper.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return clipper.process (volts); }

    template <typename Function>
    void forAll (Function&& f)                          { f (clipper); }

private:
    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        clipper.setOhms (distortion, 500.0e3 * audioTaper (1.0 - c.distortion));
        clipper.setOhms (outputTop, volumeOhms * (1.0 - audioTaper (c.output)));
        clipper.setOhms (outputBottom, volumeOhms * audioTaper (c.output));
    }

    static constexpr double supplyVolts = 9.0;
    static constexpr double bandwidth = 1.0e6, speed = 0.5e6;                       // Hz, volts per second: LM741, see docs/pedals/demais.md
    static constexpr double openLoopGain = 200.0e3, compensation = 100.0e-12;       // only the ratio to the current counts
    static constexpr double bend = 0.63, room = 1.0;    // volts that the clamping diodes need, and what stays between the output and the supply

    double volumeOhms;
    dsp::circuit::Section<5, dsp::circuit::SlewLimit, dsp::circuit::Rails, dsp::circuit::DiodePair> clipper;

    int distortion = 0, outputTop = 0, outputBottom = 0;
};
}
