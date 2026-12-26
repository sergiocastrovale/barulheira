#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a ProCo RAT with an LM308. Volts in, volts out.

    One op amp with far more gain than it has speed for, two diodes, a filter that only takes treble
    away, and a FET that keeps the volume pot from loading the filter. The slowness of the LM308 is as
    much a part of the sound as the diodes, so the op amp is built from its input stage, its
    compensation capacitor and its supply limits. tests/spice/ferrugem.py holds the same for ngspice.
*/
class FerrugemCircuit
{
public:
    static constexpr bool neverRests = true;            // its diodes take minutes to empty the capacitor before them

    struct Controls { double distortion, filter, volume; };     // knobs 0...1

    FerrugemCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = clipper.net;
            const auto in = n.input(), half = n.supply (4.5);
            const auto a = n.node(), plus = n.node(), minus = n.node(), low = n.node(), lower = n.node();
            const auto slow = n.node(), follower = n.node(), out = n.node(), b = n.node(), diodes = n.node(), c = n.node(), gate = n.node();
            n.capacitor (in, a, 22.0e-9);
            n.resistor (a, half, 1.0e6);
            n.resistor (a, plus, 1.0e3);
            n.capacitor (plus, ground, 1.0e-9);

            // LM308
            n.port (plus, minus, ground, slow);
            n.capacitor (slow, ground, compensation);
            n.resistor (slow, half, openLoopGain / (juce::MathConstants<double>::twoPi * bandwidth * compensation));
            n.port (slow, ground);
            n.idealOpAmp (slow, follower, follower);
            n.resistor (follower, out, 400.0);

            distortion = n.resistor (out, minus, 50.0e3);
            n.capacitor (out, minus, 100.0e-12);
            n.resistor (minus, low, 47.0);
            n.capacitor (low, ground, 2.2e-6);
            n.resistor (minus, lower, 560.0);
            n.capacitor (lower, ground, 4.7e-6);

            n.capacitor (out, b, 4.7e-6);
            n.resistor (b, diodes, 1.0e3);
            n.port (diodes, ground);                    // D1, D2
            filter = n.resistor (diodes, c, 1.5e3);     // FILTER and 1.5k
            n.capacitor (c, ground, 3.3e-9);
            n.capacitor (c, gate, 22.0e-9);
            n.resistor (gate, ground, 1.0e6);
            n.output (gate);
        }
        {
            auto& n = output.net;
            const auto gate = n.input(), vcc = n.supply (9.0);
            const auto source = n.node(), top = n.node(), wiper = n.node();
            n.port (gate, source, vcc, source);         // Q2
            n.resistor (source, ground, 10.0e3);
            n.capacitor (source, top, 1.0e-6);
            volumeTop = n.resistor (top, wiper, 50.0e3);
            volumeBottom = n.resistor (wiper, ground, 50.0e3);
            n.output (wiper);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return output.process (clipper.process (volts));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (clipper); f (output); }

private:
    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        clipper.setOhms (distortion, 100.0e3 * audioTaper (c.distortion));
        clipper.setOhms (filter, 1.5e3 + 100.0e3 * audioTaper (c.filter));
        output.setOhms (volumeTop, 100.0e3 * (1.0 - audioTaper (c.volume)));
        output.setOhms (volumeBottom, 100.0e3 * audioTaper (c.volume));
    }

    // LM308 with 30 pF, read from the curves of its data sheet. docs/pedals/ferrugem.md tells how.
    static constexpr double bandwidth = 420.0e3, risingSpeed = 0.20e6, fallingSpeed = 0.28e6;       // Hz, volts per second
    static constexpr double openLoopGain = 316.0e3, compensation = 100.0e-12;                       // only the ratio to the current counts
    static constexpr double bend = 0.63, room = 0.7;    // volts that the clamping diodes need, and what stays between the output and the supply

    dsp::circuit::Section<9, dsp::circuit::SlewLimit, dsp::circuit::Rails, dsp::circuit::DiodePair> clipper {
        { bandwidth, risingSpeed, fallingSpeed, compensation }, { room + bend, 9.0 - room - bend }, { dsp::circuit::DiodePair::silicon, 1, 1 } };
    dsp::circuit::Section<1, dsp::circuit::Jfet> output { dsp::circuit::Jfet { 0.49e-3, -3.5 } };       // 2N5458: 6 mA, -3.5 V

    int distortion = 0, filter = 0, volumeTop = 0, volumeBottom = 0;
};
}
