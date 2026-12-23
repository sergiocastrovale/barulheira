#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Boss OC-2, part numbers as in the service notes of 1982. Volts in, volts out.

    The octaves are the guitar itself, not a synthesised tone: a diode moves the signal to one side of
    zero, and at every lowest point, where nothing can be heard, an amplifier turns it upside down or
    back. Two waves later it repeats, so it is an octave lower. The second octave does the same to the
    first. What turns it is a filter, two peak detectors, two comparators and three flip-flops.

    Voltages count from the bias of 4.9 V. tests/spice/abismo.py holds the same circuit for ngspice.
*/
class AbismoCircuit
{
public:
    static constexpr double wantedRate = 192000.0;      // nothing distorts on purpose, and the octaves are filtered
    struct Controls { double oct2, direct, oct1; };     // knobs 0...1

    AbismoCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), vcc = n.supply (positive), low = n.supply (negative);
            const auto a = n.node(), gate = n.node(), source = n.node(), out = n.node();
            n.resistor (in, a, 10.0e3);                 // R1
            n.capacitor (a, gate, 22.0e-9);             // C1
            n.resistor (gate, ground, 1.0e6);           // R3
            n.port (gate, source, vcc, source);         // Q1
            n.resistor (source, low, 10.0e3);           // R2
            n.capacitor (source, out, 1.0e-6);          // C2
            n.resistor (out, ground, 1.0e6);            // R4
            n.output (out);
        }
        {
            auto& n = boost.net;
            const auto plus = n.input(), minus = n.node(), leg = n.node(), slow = n.node(), out = n.node();
            n.port (plus, minus, ground, slow);         // IC1
            n.capacitor (slow, ground, compensation);
            n.resistor (slow, ground, 1.0e5 / (juce::MathConstants<double>::twoPi * bandwidth * compensation));
            n.port (slow, ground);
            n.idealOpAmp (slow, out, out);
            n.resistor (out, minus, 10.0e3);            // R7
            n.resistor (minus, leg, 2.7e3);             // R6
            n.capacitor (leg, ground, 10.0e-6);         // C3
            n.output (out);
        }
        {
            auto& n = listener.net;
            const auto in = n.input(), out = lowPass (n, in, 10.0e-9, 2.2e-9, 220.0e-12);      // C21, C5, C4
            const auto x = n.node(), y = n.node(), leg = n.node();
            n.resistor (out, x, 33.0e3);                // R10
            n.capacitor (x, ground, 330.0e-12);         // C20
            n.resistor (x, y, 33.0e3);                  // R32
            n.capacitor (y, leg, 10.0e-9);              // C18
            n.resistor (leg, ground, 68.0e3);           // R31
            n.output (x);                               // to the comparators
            n.output (y);                               // to the peak detectors
        }

        for (auto* s : { &clampFirst, &clampSecond })
        {
            auto& n = s->net;
            const auto in = n.input(), out = n.node();
            n.capacitor (in, out, 1.0e-6);              // C24, C29
            n.port (ground, out);                       // D10, D11
            n.port (out, ground);                       // the four resistors around the inputs of the op amp
            n.output (out);
        }

        firstFilter.net.output (lowPass (firstFilter.net, firstFilter.net.input(), 22.0e-9, 4.7e-9, 470.0e-12));       // C28, C26, C27
        secondFilter.net.output (lowPass (secondFilter.net, secondFilter.net.input(), 47.0e-9, 10.0e-9, 1.0e-9));      // C32, C31, C30

        {
            auto& n = output.net;
            const auto in = n.input(), mix = n.node(), a = n.node(), base = n.node(), emitter = n.node(), out = n.node();
            mixer = n.resistor (in, mix, 33.0e3);       // the three pots and R59...R61
            n.capacitor (mix, a, 1.0e-6);               // C6
            n.resistor (a, ground, 500.0e3);            // R12, R13
            n.capacitor (a, base, 47.0e-9);             // C8
            n.resistor (base, ground, 1.0e6);           // R20
            n.idealOpAmp (base, emitter, emitter);      // Q2
            n.capacitor (emitter, out, 1.0e-6);         // C11
            n.resistor (out, ground, 100.0e3);          // R14
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        perSecond = rate;
        set (c);
        const auto rest = buffer.prepare (rate, 0.0);
        boost.prepare (rate, rest);
        listener.prepare (rate, { dsp::circuit::Pair (0.0) });
        for (auto* s : { &clampFirst, &clampSecond })
            s->prepare (rate, 0.0);
        for (auto* s : { &firstFilter, &secondFilter })
            s->prepare (rate, 0.0);
        output.prepare (rate, 0.0);
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        divider = {};
        switched = false;
        turn (clampFirst, firstGain, &Divider::first, divider);
        turn (clampSecond, secondGain, &Divider::second, divider);
        forAll ([] (auto& s) { s.reset(); });
    }

    void setControls (const Controls& c)                { set (c); output.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;
        const auto direct = boost.process (buffer.process (volts));
        listen (listener.process ({ direct }));

        const auto first  = held (firstFilter.process (held (clampFirst.process (direct) * firstGain)));
        const auto second = held (secondFilter.process (held (clampSecond.process (first) * secondGain)));
        return output.process ((direct * Pair (directLevel) + first * Pair (firstLevel) + second * Pair (secondLevel)) * Pair (followerGain));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (boost); f (listener); f (clampFirst); f (firstFilter); f (clampSecond); f (secondFilter); f (output); }

private:
    using Clamp = dsp::circuit::Section<1, dsp::circuit::Diode, dsp::circuit::Load>;

    /** One side of the logic, and the capacitors of its two peak detectors. */
    struct Divider
    {
        double top = 0.0, bottom = 0.0;                 // C22, C23
        bool wave = false, first = true, second = false;    // outputs of the latch, of the first flip-flop (inverted) and of the second
        double margin = 0.0;                            // how far the signal was above the lower peak detector
        double turned = 1.0;                            // share of this sample that comes after the flip-flops have switched
    };

    /** 22k and a capacitor, then a Sallen-Key filter with two of 330k. */
    static int lowPass (dsp::circuit::Netlist& n, int in, double c1, double c2, double c3)
    {
        const auto a = n.node(), b = n.node(), plus = n.node(), out = n.node();
        n.resistor (in, a, 22.0e3);
        n.capacitor (a, dsp::circuit::Netlist::ground, c1);
        n.resistor (a, b, 330.0e3);
        n.capacitor (b, out, c2);
        n.resistor (b, plus, 330.0e3);
        n.capacitor (plus, dsp::circuit::Netlist::ground, c3);
        n.idealOpAmp (plus, out, out);
        return out;
    }

    /** What the supply lets an op amp put out. The filters behind it round off the corners. */
    static dsp::circuit::Pair held (dsp::circuit::Pair v)
    {
        using dsp::circuit::Pair;
        return max (min (v, Pair (positive - room)), Pair (negative + room));
    }

    void listen (const std::array<dsp::circuit::Pair, 2>& filtered)
    {
        std::array<double, 2> x, y;
        filtered[0].store (x.data());
        filtered[1].store (y.data());
        const auto before = divider;
        auto changes = false;

        for (size_t side = 0; side < 2; ++side)
        {
            // An op amp takes the voltage of the diodes away, so these detectors are exact: they charge through 1k
            // and discharge through 11k, always towards the signal.
            auto& d = divider[side];
            const auto fast = 1.0 / (1.0e3 * 1.0e-6 * perSecond), slow = 1.0 / (11.0e3 * 1.0e-6 * perSecond);
            d.top    += (y[side] > d.top    ? fast : slow) * (y[side] - d.top);
            d.bottom += (y[side] < d.bottom ? fast : slow) * (y[side] - d.bottom);

            const auto margin = x[side] - d.bottom + offset, last = std::exchange (d.margin, margin);
            const auto low = margin < 0.0, high = x[side] > d.top + offset;
            const auto rises = low && ! d.wave;
            d.wave = low || (d.wave && ! high);
            d.turned = 1.0;

            if (rises)
            {
                d.first = ! d.first;
                if (! d.first)      // the BA634 takes the falling edge
                    d.second = ! d.second;

                d.turned = juce::jlimit (0.0, 1.0, margin / (margin - last));
            }

            changes = changes || rises;
        }

        // The sample in which they switch gets a mix of both gains. Without it the octaves of high notes would jitter.
        if (changes || switched)
        {
            turn (clampFirst, firstGain, &Divider::first, before);
            turn (clampSecond, secondGain, &Divider::second, before);
            switched = changes;
        }
    }

    /** The FET shorts the 100k at the positive input: the amplifier inverts. Without it the signal passes upright. */
    void turn (Clamp& clamp, dsp::circuit::Pair& gain, bool Divider::*on, const std::array<Divider, 2>& before)
    {
        std::array<double, 2> gains, siemens;
        auto same = true;

        for (size_t side = 0; side < 2; ++side)
        {
            const auto share = [] (bool closed) { const auto toBias = closed ? 100.0e3 * fetOhms / (100.0e3 + fetOhms) : 100.0e3; return toBias / (47.0e3 + toBias); };
            const auto now = divider[side].*on, then = before[side].*on;
            const auto mean = share (then) + (share (now) - share (then)) * divider[side].turned;
            gains[side] = mean * (1.0 + 27.0 / 47.0) - 27.0 / 47.0;
            siemens[side] = 2.0 * (1.0 - share (now)) / 47.0e3;
            same = same && now == then;
        }

        gain = dsp::circuit::Pair::load (gains.data());
        clamp.template setDevice<1> (dsp::circuit::Load { dsp::circuit::Pair::load (siemens.data()) });
        if (! same)
            clamp.refresh();
    }

    /** Three linear pots of 100k. Each wiper goes on through 100k to the same point, so they pull at each other. */
    void set (const Controls& c)
    {
        const auto siemens = [] (double turn) { return 1.0 / (100.0e3 + 100.0e3 * turn * (1.0 - turn)); };
        const auto ohms = 1.0 / (siemens (c.oct2) + siemens (c.direct) + siemens (c.oct1));
        secondLevel = c.oct2 * siemens (c.oct2) * ohms;
        directLevel = c.direct * siemens (c.direct) * ohms;
        firstLevel = c.oct1 * siemens (c.oct1) * ohms;
        output.setOhms (mixer, ohms);
    }

    static constexpr double positive = 4.1, negative = -4.9, room = 1.0;        // a supply of 9 V, seen from the bias
    static constexpr double bandwidth = 0.5e6, speed = 0.5e6, compensation = 100.0e-12;        // TL022
    static constexpr double bend = 0.65;                // volts that the clamping diodes of the op amp model need
    static constexpr double fetOhms = 500.0;            // 2SK30A with 4.5 V at its gate
    static constexpr double offset = 0.001;             // of the comparators. It keeps them quiet when nobody plays
    static constexpr double followerGain = 0.994;       // Q2

    dsp::circuit::Section<2, dsp::circuit::Jfet> buffer { dsp::circuit::Jfet { 1.2e-3, -1.3 } };                // 2SK30A-Y: 2 mA, -1.3 V
    dsp::circuit::Section<2, dsp::circuit::SlewLimit, dsp::circuit::Rails> boost { { bandwidth, speed, speed, compensation }, { negative + room + bend, positive - room - bend } };
    dsp::circuit::MultiSection<5, 1, 2> listener;
    Clamp clampFirst { dsp::circuit::DiodePair::germanium, dsp::circuit::Load { dsp::circuit::Pair (0.0) } }, clampSecond { dsp::circuit::DiodePair::germanium, dsp::circuit::Load { dsp::circuit::Pair (0.0) } };
    dsp::circuit::Section<3> firstFilter, secondFilter;
    dsp::circuit::Section<3> output;

    std::array<Divider, 2> divider;
    bool switched = false;                              // in the sample before
    dsp::circuit::Pair firstGain { 0.0 }, secondGain { 0.0 };
    int mixer = 0;
    double perSecond = 192000.0, secondLevel = 0.0, directLevel = 0.0, firstLevel = 0.0;
};
}
