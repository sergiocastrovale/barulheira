#pragma once

#include "core/dsp/GuitarSource.h"
#include "core/dsp/Section.h"

namespace barulheira
{
/** A compressor like the Xotic SP. Its drawing is not public, so this is the circuit that the whole family comes from, the MXR
    Dyna Comp, with the controls that Xotic describes: the clean guitar can be mixed in, the sustain has three steps, and four
    small switches are inside. Volts in, volts out. tests/spice/abraco.py holds the same for ngspice.
*/
class AbracoCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;
    enum Sustain { high, low, middle };          // from top to bottom, as the lever stands

    struct Controls
    {
        double volume, blend;                   // knobs 0...1
        int sustain, speed;                     // speed: how many of the two attack switches count, 0 to 3
        bool highCut, pad;
        Source source;
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double loudest = 5.62;     // Xotic: 15 dB of boost
    static constexpr double makeup = 0.5;       // so that the compressed guitar is about as loud as the clean one

    AbracoCircuit()
    {
        {
            auto& n = buffer.net;
            const auto plug = guitar.add (n, n.input()), vcc = n.supply (9.0), half = n.supply (bias);
            const auto a = n.node(), b = n.node(), base = n.node(), emitter = n.node(), minus = n.node(), plus = n.node(), wiper = n.node(), leg = n.node();
            n.capacitor (plug, a, 10.0e-9);             // C1
            n.capacitor (a, b, 1.1e-9);                 // the pad: this one, and more resistance behind it
            padShort = n.resistor (a, b, 1.0);
            padOhms = n.resistor (b, base, 10.0e3);     // R1
            n.resistor (base, half, 1.0e6);             // R2
            n.port (base, emitter, base, emitter);      // Q1
            n.port (base, vcc, vcc, emitter);
            n.resistor (emitter, n.ground, 10.0e3);     // R3
            n.capacitor (emitter, minus, 1.0e-6);       // C2
            n.resistor (minus, n.ground, 1.0e6);        // R4
            n.resistor (minus, wiper, 1.0e3);           // trimmer, in the middle
            n.resistor (wiper, plus, 1.0e3);
            n.resistor (wiper, vcc, 470.0e3);           // R5
            n.resistor (plus, n.ground, 1.0e6);         // R6
            n.resistor (plus, leg, 15.0e3);             // R7
            n.capacitor (plus, leg, 10.0e-9);           // C4
            n.capacitor (leg, n.ground, 1.0e-6);        // C3
            n.output (minus);
            n.output (plus);
        }
        {
            auto& n = splitter.net;
            const auto amplifier = n.input(), vcc = n.supply (9.0), highest = n.supply (7.0), lowest = n.supply (1.1);
            const auto base = n.node(), collector = n.node(), emitter = n.node(), cut = n.node(), upper = n.node(), lower = n.node(), out = n.node();
            n.resistor (amplifier, base, load);         // R8: a current into it is a voltage behind it
            n.capacitor (base, n.ground, 780.0e-12);    // C5
            n.capacitor (base, cut, 220.0e-12);
            highCut = n.resistor (cut, n.ground, 1.0);
            n.port (base, emitter, base, emitter);      // Q2
            n.port (base, collector, collector, emitter);
            n.port (base, highest);                     // the amplifier cannot get further than this
            n.port (lowest, base);
            n.resistor (vcc, collector, 10.0e3);        // R9
            n.resistor (emitter, n.ground, 10.0e3);     // R10
            n.capacitor (collector, upper, 10.0e-9);    // C6
            n.resistor (upper, n.ground, 1.0e6);        // R11
            n.port (upper, n.ground);                   // Q3
            n.port (n.ground, upper);                   // D1
            n.capacitor (emitter, lower, 10.0e-9);      // C7
            n.resistor (lower, n.ground, 1.0e6);        // R12
            n.port (lower, n.ground);                   // Q4
            n.port (n.ground, lower);                   // D2
            n.capacitor (emitter, out, 50.0e-9);        // C9
            n.resistor (out, n.ground, 60.0e3);         // R14 and the volume knob of the original
            n.output (upper);
            n.output (lower);
            n.output (out);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        rate = sampleRate;
        set (c);
        resting = buffer.prepare (rate, { Pair (0.0) })[0];
        splitter.prepare (rate, { Pair (bias) });
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        buffer.reset();
        splitter.reset();
        ohms = wantedOhms;
        for (auto& side : sides)
        {
            side = { 8.0, 1.0e-5 };
            for (int i = 0; i < 200; ++i)
            {
                side.volts = supplyVolts - release * side.amperes / gain;
                control (side);
            }
        }
    }

    void setControls (const Controls& c)
    {
        set (c);
        buffer.refresh();
        splitter.refresh();
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto inputs = buffer.process ({ volts });
        ohms += (wantedOhms - ohms) * juce::jmin (1.0, 200.0 / rate);

        std::array<double, Pair::size> difference;
        (inputs[0] - inputs[1]).store (difference.data());
        for (size_t s = 0; s < difference.size(); ++s)
        {
            control (sides[s]);
            difference[s] = bias + load * sides[s].amperes * std::tanh (difference[s] / (2.0 * dsp::circuit::thermalVoltage));
        }

        const auto outputs = splitter.process ({ Pair::load (difference.data()) });
        std::array<double, Pair::size> upper, lower;
        outputs[0].store (upper.data());
        outputs[1].store (lower.data());
        for (size_t s = 0; s < difference.size(); ++s)
            charge (sides[s], collectorCurrent (upper[s]) + collectorCurrent (lower[s]));

        return (inputs[0] - resting) * Pair (clean) + outputs[2] * Pair (squeezed);
    }

    /** For tests: what the amplifier gets, in amperes. */
    double getCurrent() const                           { return sides[0].amperes; }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (splitter); }

private:
    using Pair = dsp::circuit::Pair;
    using Bjt = dsp::circuit::Bjt;
    using Diode = dsp::circuit::Diode;

    struct Side { double volts, amperes; };             // of the capacitor that remembers how loud it is, and into the amplifier

    void set (const Controls& c)
    {
        guitar.set (buffer, c.source);
        buffer.setOhms (padShort, c.pad ? 1.0e9 : 1.0);
        buffer.setOhms (padOhms, c.pad ? 470.0e3 : 10.0e3);
        splitter.setOhms (highCut, c.highCut ? 1.0 : 1.0e9);
        wantedOhms = 27.0e3 + std::array { 10.0e3, 470.0e3, 120.0e3 }[(size_t) c.sustain];
        farads = std::array { 10.0e-6, 4.7e-6, 2.2e-6, 1.0e-6 }[(size_t) c.speed];
        const auto volume = loudest * dsp::circuit::audioTaper (c.volume);
        clean = volume * (1.0 - c.blend);
        squeezed = volume * c.blend * makeup;
    }

    static double collectorCurrent (double baseVolts)
    {
        return saturation * (std::exp (juce::jmin (0.9, baseVolts) / dsp::circuit::thermalVoltage) - 1.0);
    }

    /** Q3 and Q4 empty C8, R13 fills it. The voltage across a transistor lifts its current a little, and none flows from an empty C8. */
    void charge (Side& side, double amperes) const
    {
        const auto step = 1.0 / (rate * farads), lifted = juce::jmax (0.0, amperes) * (1.0 + juce::jmax (0.0, side.volts - 0.6) / early);
        side.volts = juce::jmax (0.0, side.volts + step * ((supplyVolts - side.volts) / release - side.amperes / gain)) / (1.0 + step * lifted / juce::jmax (0.05, side.volts));
    }

    /** Q5 and the input of the amplifier: two junctions and a resistor in a row. One step of Newton's method, because C8 moves slowly. */
    void control (Side& side) const
    {
        constexpr auto junctions = 2.0 * dsp::circuit::thermalVoltage;
        const auto beyond = side.amperes * ohms + junctions * std::log1p (side.amperes / saturation) - side.volts;
        side.amperes = juce::jmax (0.1 * side.amperes, side.amperes - beyond / (ohms + junctions / (side.amperes + saturation)), 1.0e-15);
    }

    static constexpr double bias = 2.54, supplyVolts = 9.0, load = 150.0e3, release = 150.0e3;      // R8, R13
    static constexpr double saturation = 6.734e-15, gain = 300.0, early = 74.0;                     // of a 2N3904
    static inline const Bjt npn { saturation, gain, 4.0, early };
    static inline const Diode junction { { saturation / gain, 1.0 } }, silicon { { 2.52e-9, 1.752 } };

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::MultiSection<7, 1, 2, Bjt> buffer { npn };
    dsp::circuit::MultiSection<5, 1, 3, Bjt, Diode, Diode, Diode, Diode, Diode, Diode> splitter { npn, silicon, silicon, junction, silicon, junction, silicon };
    std::array<Side, 2> sides {};
    Pair resting { 0.0 };
    double rate = wantedRate, ohms = 27.0e3, wantedOhms = 27.0e3, farads = 10.0e-6, clean = 0.0, squeezed = 1.0;
    int padShort = 0, padOhms = 0, highCut = 0;
};
}
