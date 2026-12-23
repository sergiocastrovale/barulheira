#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Klon Centaur. Volts in, volts out.

    Three signals meet in front of the third amplifier: one that goes through the germanium diodes, a clean one
    that the other half of the GAIN pot fades out as the first one grows, and the bass of the clean one, which
    always passes. Part numbers are those of Martin Chittum's trace. tests/spice/quimera.py holds the same
    circuit for ngspice.
*/
class QuimeraCircuit
{
public:
    struct Controls { double gain, treble, output; };           // knobs 0...1

    QuimeraCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), half = n.supply (4.5);
            const auto a = n.node(), plus = n.node();
            n.resistor (in, a, 10.0e3);                 // R1
            n.capacitor (a, plus, 100.0e-9);            // C1
            n.resistor (plus, half, 1.0e6);             // R2
            n.output (plus);                            // U1A follows it
        }
        {
            auto& n = amplifier.net;
            const auto in = n.input(), half = n.supply (4.5);
            const auto a = n.node(), bass = n.node(), plus = n.node(), low = n.node(), leg = n.node(), minus = n.node(), out = n.node();
            n.capacitor (in, a, 100.0e-9);              // C3
            n.resistor (a, bass, 1.5e3);                // R7
            n.capacitor (bass, ground, 1.0e-6);         // C16
            n.resistor (bass, half, 15.0e3);            // R19. Its other end is held at half the supply by U2A
            n.resistor (a, plus, 10.0e3);               // R6
            n.capacitor (a, plus, 68.0e-9);             // C5
            gainTop = n.resistor (plus, half, 50.0e3);
            gainBottom = n.resistor (half, low, 50.0e3);
            n.resistor (low, leg, 2.0e3);               // R10
            n.resistor (leg, minus, 15.0e3);            // R11
            n.capacitor (leg, minus, 82.0e-9);          // C7
            n.resistor (minus, out, 422.0e3);           // R12
            n.capacitor (minus, out, 390.0e-12);        // C8

            // U1B hits the limits of its supply before the diodes have flattened everything. How softly it bends there
            // can be heard, so it is built from its input stage, its capacitor and its limits.
            const auto slow = n.node(), follower = n.node();
            n.port (plus, minus, ground, slow);
            n.capacitor (slow, ground, compensation);
            n.resistor (slow, ground, openLoopGain / (juce::MathConstants<double>::twoPi * bandwidth * compensation));
            n.port (slow, ground);
            n.idealOpAmp (slow, follower, follower);
            n.resistor (follower, out, 100.0);

            // What it has to drive: the way to the diodes, which the next section has again.
            const auto load = n.node(), clipped = n.node();
            n.capacitor (out, load, 1.0e-6);
            n.resistor (load, clipped, 1.0e3 + diodeOhms);
            n.port (clipped, ground);
            n.output (out);
            n.output (bass);
        }
        {
            auto& n = mixer.net;
            const auto driven = n.input(), clean = n.input(), bass = n.input(), half = n.supply (4.5);
            const auto a = n.node(), clipped = n.node(), inside = n.node(), b = n.node(), c = n.node(), sum = n.node(), out = n.node();
            const auto d = n.node(), e = n.node(), wiper = n.node(), f = n.node();
            n.capacitor (driven, a, 1.0e-6);            // C9
            n.resistor (a, clipped, 1.0e3);             // R13
            n.resistor (clipped, inside, diodeOhms);
            n.port (inside, ground);                    // D2, D3
            n.capacitor (clipped, b, 1.0e-6);           // C10
            n.capacitor (b, c, 2.2e-9);                 // C11
            n.resistor (c, wiper, 22.0e3);              // R15
            n.resistor (b, sum, 47.0e3);                // R16

            n.resistor (clean, d, 5.1e3);               // R5
            n.capacitor (clean, d, 68.0e-9);            // C4
            n.resistor (d, half, 1.5e3);                // R8
            n.capacitor (d, e, 390.0e-9);               // C6
            n.resistor (e, half, 1.0e3);                // R9
            cleanTop = n.resistor (d, wiper, 50.0e3);
            cleanBottom = n.resistor (wiper, half, 50.0e3);
            n.resistor (wiper, sum, 27.0e3);            // R17
            n.capacitor (wiper, f, 27.0e-9);            // C12
            n.resistor (f, sum, 12.0e3);                // R18

            n.resistor (bass, sum, 15.0e3);             // R19
            n.resistor (sum, out, 392.0e3);             // R20
            n.capacitor (sum, out, 820.0e-12);          // C13
            n.opAmp (half, sum, out, bandwidth);        // U2A
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), clean = n.input(), half = n.supply (4.5);
            const auto a = n.node(), wiper = n.node(), b = n.node(), minus = n.node(), out = n.node(), c = n.node(), top = n.node(), result = n.node(), d = n.node();
            n.resistor (in, minus, 100.0e3);            // R22
            n.resistor (in, a, 1.8e3);                  // R21
            trebleTop = n.resistor (a, wiper, 5.0e3);
            trebleBottom = n.resistor (wiper, b, 5.0e3);
            n.resistor (b, out, 4.7e3);                 // R23
            n.capacitor (wiper, minus, 3.9e-9);         // C14
            n.resistor (minus, out, 100.0e3);           // R24
            n.opAmp (half, minus, out, bandwidth);      // U2B
            n.capacitor (out, c, 4.7e-6);               // C15
            n.resistor (c, top, 560.0);                 // R25
            outputTop = n.resistor (top, result, 5.0e3);
            outputBottom = n.resistor (result, ground, 5.0e3);
            n.resistor (result, ground, 100.0e3);       // R28

            // The path that the bypass switch would choose stays connected.
            n.capacitor (clean, d, 4.7e-6);             // C2
            n.resistor (d, ground, 100.0e3);            // R3
            n.resistor (d, result, 68.56e3);            // R4, R26
            n.output (result);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        using dsp::circuit::Pair;
        set (c);
        const auto clean = Pair (buffer.prepare (rate, 0.0));
        const auto driven = amplifier.prepare (rate, { clean });
        const auto mixed = mixer.prepare (rate, { driven[0], clean, driven[1] });
        tone.prepare (rate, { mixed[0], clean });
    }

    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto clean = buffer.process (volts);
        const auto driven = amplifier.process ({ clean });
        return tone.process ({ mixer.process ({ driven[0], clean, driven[1] })[0], clean })[0];
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (amplifier); f (mixer); f (tone); }

private:
    void set (const Controls& c)
    {
        // Both halves of GAIN turn together. All pots are linear.
        amplifier.setOhms (gainTop, 100.0e3 * c.gain);
        amplifier.setOhms (gainBottom, 100.0e3 * (1.0 - c.gain));
        mixer.setOhms (cleanTop, 100.0e3 * c.gain);
        mixer.setOhms (cleanBottom, 100.0e3 * (1.0 - c.gain));
        tone.setOhms (trebleTop, 10.0e3 * (1.0 - c.treble));
        tone.setOhms (trebleBottom, 10.0e3 * c.treble);
        tone.setOhms (outputTop, 10.0e3 * (1.0 - c.output));
        tone.setOhms (outputBottom, 10.0e3 * c.output);
    }

    // TL072
    static constexpr double bandwidth = 3.0e6, speed = 13.0e6;                                      // Hz, volts per second
    static constexpr double openLoopGain = 2.0e5, compensation = 100.0e-12;                         // only the ratio to the current counts

    // 0.35 V at 5 mA, as measured in originals. docs/pedals/quimera.md tells where the shape of the curve comes from.
    static constexpr dsp::circuit::DiodePair::Type germanium { 4.25e-7, 1.3 };
    static constexpr double diodeOhms = 7.0;

    // The first chip runs from 9 V, the second one from what a charge pump makes of that.
    static constexpr double room = 2.2;                 // volts between the supply and the point where an amplifier begins to bend
    static inline const dsp::circuit::OutputLimit pumped { -8.6, 16.4, 1.66 };

    dsp::circuit::Section<1> buffer;
    dsp::circuit::MultiSection<7, 1, 2, dsp::circuit::SlewLimit, dsp::circuit::Rails, dsp::circuit::DiodePair> amplifier { { bandwidth, speed, speed, compensation }, { room, 9.0 - room }, { germanium, 1, 1 } };
    dsp::circuit::MultiSection<8, 3, 1, dsp::circuit::DiodePair, dsp::circuit::OutputLimit> mixer { { germanium, 1, 1 }, pumped };
    dsp::circuit::MultiSection<4, 2, 1, dsp::circuit::OutputLimit> tone { pumped };

    int gainTop = 0, gainBottom = 0, cleanTop = 0, cleanBottom = 0, trebleTop = 0, trebleBottom = 0, outputTop = 0, outputBottom = 0;
};
}
