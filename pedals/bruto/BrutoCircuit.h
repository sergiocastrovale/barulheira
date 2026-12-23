#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Friedman BE-OD, part numbers as in PedalPCB's trace.

    Input amplifier, tight filter, three clipping stages (LEDs in the feedback, silicon in the feedback,
    LEDs to ground), presence, treble, bass, volume. All voltages are measured from the reference at half
    the supply. Volts in, volts out. tests/spice/bruto.py holds the same circuit for ngspice.
*/
class BrutoCircuit
{
public:
    struct Controls { double gain, tight, bass, treble, presence, volume, trim; };     // knobs 0...1

    BrutoCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = input.net;
            const auto in = n.input(), a1 = n.node(), a2 = n.node(), a3 = n.node(), out = n.node();
            n.capacitor (in, a1, 22.0e-9);              // C1
            n.resistor (a1, ground, 470.0e3);           // R2
            n.resistor (a1, a2, 10.0e3);                // R3
            n.capacitor (a2, ground, 47.0e-12);         // C2
            n.resistor (a3, ground, 22.0e3);            // R4
            n.resistor (a3, out, 39.0e3);               // R5
            n.opAmp (a2, a3, out, bandwidth);           // IC1.1
            n.output (out);
        }
        {
            auto& n = first.net;
            const auto in = n.input(), b1 = n.node(), plus = n.node(), minus = n.node(), leg = n.node(), b6 = n.node(), out = n.node();
            n.capacitor (in, b1, 10.0e-9);              // C3
            tight = n.resistor (b1, ground, 4.7e3);     // R7 and TIGHT
            n.resistor (b1, plus, 10.0e3);              // R8
            n.capacitor (plus, ground, 1.0e-9);         // C4
            n.resistor (minus, leg, 22.0e3);            // R9
            n.capacitor (leg, ground, 100.0e-9);        // C8
            n.capacitor (minus, out, 47.0e-12);         // C9
            n.resistor (minus, b6, 22.0e3);             // R10
            gain = n.resistor (b6, out, 1.0e6);
            n.capacitor (b6, out, 30.0e-12);            // the LEDs' own
            n.port (b6, out);                           // LED1, LED2
            n.opAmp (plus, minus, out, bandwidth);      // IC1.2
            n.output (out);
        }
        {
            auto& n = second.net;
            const auto in = n.input(), c1 = n.node(), minus = n.node(), c4 = n.node(), out = n.node();
            n.capacitor (in, c1, 47.0e-9);              // C11
            n.resistor (c1, minus, 22.0e3);             // R11
            n.resistor (minus, out, 220.0e3);           // R13
            n.resistor (minus, c4, 22.0e3);             // R12
            n.capacitor (c4, out, 121.5e-12);           // C12 and the diodes' own
            n.port (c4, out);                           // D2...D5
            n.opAmp (ground, minus, out, bandwidth);    // IC2.1
            n.output (out);
        }
        {
            auto& n = trimmer.net;
            const auto in = n.input(), minus = n.node(), d3 = n.node(), out = n.node();
            n.resistor (in, minus, 10.0e3);             // R14
            n.resistor (minus, d3, 10.0e3);             // R15
            trim = n.resistor (d3, out, 50.0e3);
            n.capacitor (d3, out, 100.0e-12);           // C13
            n.opAmp (ground, minus, out, bandwidth);    // IC2.2
            n.output (out);
        }
        {
            auto& n = third.net;
            const auto in = n.input(), e2 = n.node(), wiper = n.node(), e4 = n.node();
            presence = n.resistor (in, e2, 2.2e3);      // PRESENCE and R18
            n.capacitor (e2, ground, 10.03e-9);         // C14 and the LEDs' own
            n.port (e2, ground);                        // LED3, LED4
            trebleTop = n.resistor (e2, wiper, 50.0e3);
            trebleBottom = n.resistor (wiper, e4, 50.0e3);
            n.capacitor (e4, ground, 4.7e-9);           // C15
            n.output (wiper);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), minus = n.node(), f3 = n.node(), f4 = n.node(), out = n.node(), g1 = n.node(), wiper = n.node();
            n.capacitor (minus, out, 22.0e-9);          // C16
            n.resistor (minus, f3, 33.0e3);             // R19
            n.resistor (f3, out, 33.0e3);               // R20
            n.capacitor (f3, f4, 220.0e-9);             // C17
            bass = n.resistor (f4, ground, 50.0e3);
            n.capacitor (out, g1, 220.0e-9);            // C18
            volumeTop = n.resistor (g1, wiper, 35.0e3); // R21 and VOLUME
            volumeBottom = n.resistor (wiper, ground, 25.0e3);
            n.opAmp (in, minus, out, bandwidth);        // IC3.1
            n.output (wiper);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        return output.process (third.process (trimmer.process (second.process (first.process (input.process (volts))))));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (input); f (first); f (second); f (trimmer); f (third); f (output); }

private:
    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        first.setOhms (tight, 4.7e3 + 100.0e3 * audioTaper (1.0 - c.tight));
        first.setOhms (gain, 1.0e6 * c.gain);
        trimmer.setOhms (trim, 100.0e3 * c.trim);
        third.setOhms (presence, 2.2e3 + 10.0e3 * audioTaper (1.0 - c.presence));
        third.setOhms (trebleTop, 100.0e3 * (1.0 - c.treble));
        third.setOhms (trebleBottom, 100.0e3 * c.treble);
        output.setOhms (bass, 100.0e3 * audioTaper (1.0 - c.bass));
        output.setOhms (volumeTop, 10.0e3 + 50.0e3 * (1.0 - audioTaper (c.volume)));
        output.setOhms (volumeBottom, 50.0e3 * audioTaper (c.volume));
    }

    // TL072 on 9 V less a Schottky diode and 10 ohms.
    static constexpr double bandwidth = 3.0e6;
    static inline const dsp::circuit::OutputLimit rails { -4.335, 4.335, 1.66 };
    static inline const dsp::circuit::DiodePair leds { dsp::circuit::DiodePair::redLed, 1, 1 }, diodes { dsp::circuit::DiodePair::silicon, 2, 2 };

    dsp::circuit::Section<3, dsp::circuit::OutputLimit> input { rails };
    dsp::circuit::Section<6, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> first { leds, rails };
    dsp::circuit::Section<3, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> second { diodes, rails };
    dsp::circuit::Section<2, dsp::circuit::OutputLimit> trimmer { rails };
    dsp::circuit::Section<2, dsp::circuit::DiodePair> third { leds };
    dsp::circuit::Section<4, dsp::circuit::OutputLimit> output { rails };
    int tight = 0, gain = 0, trim = 0, presence = 0, trebleTop = 0, trebleBottom = 0, bass = 0, volumeTop = 0, volumeBottom = 0;
};
}
