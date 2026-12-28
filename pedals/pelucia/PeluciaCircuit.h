#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an Electro-Harmonix Big Muff of 1978 with op amps instead of transistors, part numbers as in Aion's trace.

    An inverting amplifier, a low-pass filter with a hump at 1 kHz that also amplifies ten times, and a slow 741 with three
    diodes in a row each way across it. Then the usual tone control of a Big Muff. The foot of the Sustain pot is not at ground
    but at a capacitor that belongs to the filter, so filter and 741 are solved together.
    Volts in, volts out. tests/spice/pelucia.py holds the same circuit for ngspice.
*/
class PeluciaCircuit
{
public:
    struct Controls { double volume, tone, sustain; };      // knobs 0...1

    PeluciaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = input.net;
            const auto in = n.input(), half = n.supply (0.5 * supplyVolts);
            const auto a = n.node(), minus = n.node(), out = n.node();
            n.capacitor (in, a, 150.0e-9);                  // C1
            n.resistor (a, minus, 56.0e3);                  // R1
            n.resistor (minus, out, 330.0e3);               // R2
            n.port (opAmp (n, half, minus, out, half, dual, 100.0), ground);     // IC1A and its limits
            n.output (out);
        }
        {
            auto& n = fuzz.net;
            const auto in = n.input(), bias = n.supply (supplyVolts * 1.0e6 / 1.82e6);      // R18, R19
            const auto a = n.node(), plus = n.node(), minus = n.node(), out = n.node(), foot = n.node();
            n.resistor (in, a, 10.0e3);                     // R3
            n.resistor (a, plus, 47.0e3);                   // R4
            n.capacitor (plus, ground, 10.0e-9);            // C2
            n.capacitor (a, out, 4.7e-9);                   // C3
            n.resistor (minus, out, 560.0e3);               // R5
            n.resistor (minus, foot, 62.0e3);               // R6
            n.capacitor (foot, ground, 10.0e-6);            // C4
            n.port (opAmp (n, plus, minus, out, bias, dual, 100.0), ground);     // IC1B and its limits

            const auto wiper = n.node(), low = n.node(), b = n.node(), virtualGround = n.node(), result = n.node();
            sustainTop = n.resistor (out, wiper, 5.0e3);
            sustainBottom = n.resistor (wiper, low, 5.0e3);
            n.resistor (low, foot, 47.0);                   // R7
            n.capacitor (wiper, b, 1.0e-6);                 // C5
            n.resistor (b, virtualGround, 8.2e3);           // R8

            // IC2. The diodes keep it so far from its supply that the limits of its output do not matter.
            opAmp (n, bias, virtualGround, result, bias, single, 75.0);
            n.resistor (virtualGround, result, 470.0e3);    // R9
            n.capacitor (virtualGround, result, 330.0e-12); // C6
            n.port (virtualGround, result);                 // D2 to D7
            n.output (result);
        }
        {
            auto& n = tone.net;
            const auto in = n.input();
            const auto high = n.node(), a = n.node(), low = n.node(), wiper = n.node(), out = n.node();
            n.capacitor (in, high, 100.0e-9);               // C8
            n.resistor (high, ground, 1.2e3);               // R11
            n.capacitor (in, a, 1.0e-6);                    // C7
            n.resistor (a, low, 5.6e3);                     // R10
            n.capacitor (low, ground, 120.0e-9);            // C9
            toneHigh = n.resistor (high, wiper, 5.0e3);
            toneLow = n.resistor (wiper, low, 5.0e3);
            volumeTop = n.resistor (wiper, out, 50.0e3);
            volumeBottom = n.resistor (out, ground, 50.0e3);
            n.resistor (out, ground, 100.0e3);              // R14
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return tone.process (fuzz.process (input.process (volts))); }

    template <typename Function>
    void forAll (Function&& f)                          { f (input); f (fuzz); f (tone); }

private:
    /** Bandwidth in Hz, and the top speed in volts per second. */
    struct Chip { double bandwidth, speed; };
    static constexpr Chip dual { 3.0e6, 1.7e6 }, single { 1.0e6, 0.5e6 };           // RC4558, LM741

    /** Input stage, compensation capacitor and follower. Takes a port for the input stage. Returns the node of the capacitor. */
    static int opAmp (dsp::circuit::Netlist& n, int plus, int minus, int out, int rest, Chip chip, double ohms)
    {
        const auto inside = n.node();
        n.port (plus, minus, dsp::circuit::Netlist::ground, inside);
        n.capacitor (inside, dsp::circuit::Netlist::ground, compensation);
        n.resistor (inside, rest, openLoopGain / (juce::MathConstants<double>::twoPi * chip.bandwidth * compensation));
        n.resistor (n.copy (inside, 1.0), out, ohms);
        return inside;
    }

    static dsp::circuit::SlewLimit inputOf (Chip chip)  { return { chip.bandwidth, chip.speed, chip.speed, compensation }; }

    void set (const Controls& c)
    {
        fuzz.setOhms (sustainTop, 10.0e3 * (1.0 - c.sustain));
        fuzz.setOhms (sustainBottom, 10.0e3 * c.sustain);
        tone.setOhms (toneHigh, 10.0e3 * (1.0 - c.tone));
        tone.setOhms (toneLow, 10.0e3 * c.tone);
        tone.setOhms (volumeTop, 100.0e3 * (1.0 - c.volume));
        tone.setOhms (volumeBottom, 100.0e3 * c.volume);
    }

    static constexpr double supplyVolts = 9.0;
    static constexpr double openLoopGain = 200.0e3, compensation = 100.0e-12;       // only the ratio to the current counts
    static constexpr double room = 1.7;                                             // the output bends some 0.7 V beyond these
    static inline const dsp::circuit::Rails rails { room, supplyVolts - room };

    dsp::circuit::Section<2, dsp::circuit::SlewLimit, dsp::circuit::Rails> input { inputOf (dual), rails };
    dsp::circuit::Section<7, dsp::circuit::SlewLimit, dsp::circuit::Rails, dsp::circuit::SlewLimit, dsp::circuit::DiodePair> fuzz {
        inputOf (dual), rails, inputOf (single), { dsp::circuit::DiodePair::silicon, 3, 3 } };
    dsp::circuit::Section<3> tone;
    int sustainTop = 0, sustainBottom = 0, toneHigh = 0, toneLow = 0, volumeTop = 0, volumeBottom = 0;
};
}
