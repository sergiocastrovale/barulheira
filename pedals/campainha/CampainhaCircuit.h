#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Maestro RM-1A Ring Modulator.

    An op amp makes the guitar 48 times louder. A chip, the MC1495, multiplies it with the wave of an oscillator, which only
    leaves sums and differences of the two. A transistor holds the result down until the guitar is loud enough to hide what
    the oscillator leaks. At the end a slider goes from the guitar to the result.
    Volts in, volts out. tests/spice/campainha.py holds the same circuit for ngspice, with every transistor of the chip.
*/
class CampainhaCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    using Source = dsp::circuit::GuitarSource::Kind;

    /** Sliders 0...1. squelch: the trimmer TR1. leak: how many volts the trimmer TR4 is away from silence. */
    struct Controls { double volume, pitch, modulation; bool high; double squelch, leak; Source source; };

    CampainhaCircuit()
    {
        {
            auto& n = preamp.net;
            const auto plug = guitar.add (n, n.input()), chipSupply = n.supply (4.664);
            const auto a = n.node(), wiper = n.node(), plus = n.node(), minus = n.node(), b = n.node(), out = n.node(), y = n.node(), inside = n.node();
            n.capacitor (plug, a, 0.33e-6);                 // C1
            volume[0] = n.resistor (a, wiper, 25.0e3);
            volume[1] = n.resistor (wiper, ground, 25.0e3);
            n.resistor (wiper, plus, 10.0e3);               // R1
            n.capacitor (plus, ground, 200.0e-12);          // C2
            n.opAmp (plus, minus, out, bandwidth);          // IC1a
            n.resistor (minus, b, 1.0e3);                   // R2
            n.capacitor (b, ground, 20.0e-6);               // C3
            n.resistor (minus, out, 47.0e3);                // R3
            n.resistor (out, y, 18.0e3);                    // R40
            n.resistor (y, ground, 47.0e3);                 // R39
            n.port (y, inside);                             // pin 4 of the chip
            n.resistor (inside, chipSupply, feed);          // R24
            n.output (out);
            n.output (y);
            n.output (inside, chipSupply);
        }
        {
            auto& n = follower.net;
            const auto in = n.input(), negative = n.supply (-15.0);
            const auto minus = n.node(), out = n.node(), half = n.node(), sum = n.node(), trimmer = n.node(), loud = n.node(), a = n.node(), stored = n.node();
            n.resistor (in, minus, 10.0e3);                 // R4
            n.opAmp (ground, minus, out, bandwidth);        // IC1b
            n.port (out, minus);                            // D1
            n.resistor (minus, half, 10.0e3);               // R6
            n.port (half, out);                             // D2
            n.resistor (half, sum, 5.1e3);                  // R8
            n.resistor (in, sum, 10.0e3);                   // R7
            n.opAmp (ground, sum, loud, bandwidth);         // IC2a
            n.resistor (sum, loud, 100.0e3);                // R11
            n.resistor (sum, trimmer, 100.0e3);             // R9
            squelch[0] = n.resistor (negative, trimmer, 3.5e3);
            squelch[1] = n.resistor (trimmer, ground, 1.5e3);
            n.port (loud, a);                               // D3
            n.resistor (a, stored, 1.0e3);                  // R12
            n.capacitor (stored, ground, 20.0e-6);          // C4
            n.resistor (stored, ground, 10.0e3);            // R13
            n.output (stored);
        }
        {
            auto& n = oscillator.net;
            const auto startPlus = n.input(), startLeft = n.input(), plus = n.node(), minus = n.node(), out = n.node(), left = n.node(), between = n.node();
            n.opAmp (plus, minus, out, bandwidth);          // IC4
            n.resistor (out, ground, 94.0e3);               // R38 and R37, on the way to the chip
            n.resistor (out, ground, 14.7e3);               // R46 and R47, the socket for the oscillator
            n.resistor (plus, ground, 270.0e3);             // R43
            n.resistor (minus, out, 4.7e3);                 // R41
            n.resistor (minus, ground, 1165.0);             // TR5
            range[0] = n.capacitor (out, left, 15.0e-9);    // C8, and C7 in the low range
            pitch[0] = n.resistor (left, plus, 10.0e3);     // R44 and half of the Pitch slider
            range[1] = n.capacitor (plus, ground, 15.0e-9); // C10, and C9 in the low range
            pitch[1] = n.resistor (plus, ground, 10.0e3);   // R45 and the other half
            n.port (left, between);                         // D4
            n.port (ground, between);                       // D5
            n.resistor (between, ground, 1.0e9);            // far more than the leakage of the Zeners. The solver needs it.
            start[0] = n.resistor (startPlus, plus, closed);
            start[1] = n.resistor (startLeft, left, closed);
            n.output (out);
        }
        {
            auto& n = output.net;
            const auto product = n.input(), dry = n.input();
            const auto pin2 = n.node(), a = n.node(), b = n.node(), minus = n.node(), ring = n.node(), left = n.node(), right = n.node(), out = n.node();
            n.resistor (product, pin2, 3.3e3);              // R26
            n.capacitor (pin2, a, 20.0e-6);                 // C5
            n.resistor (a, ground, 47.0e3);                 // R28
            n.resistor (a, b, 47.0e3);                      // R27
            n.resistor (b, ground, 2.7e6);                  // R21
            n.port (b, ground);                             // T1
            n.opAmp (b, minus, ring, bandwidth);            // IC2b
            n.resistor (minus, ground, 1.0e3);              // R20
            n.resistor (minus, ring, 47.0e3);               // R19
            n.resistor (dry, left, 47.0e3);                 // R14
            n.resistor (left, out, 47.0e3);                 // R15
            n.resistor (ring, right, 47.0e3);               // R18
            n.resistor (right, out, 47.0e3);                // R17
            n.resistor (out, ground, 47.0e3);               // R16
            modulation[0] = n.resistor (left, ground, 25.0e3);
            modulation[1] = n.resistor (right, ground, 25.0e3);
            n.resistor (out, ground, 1.0e6);                // the input of what comes next
            n.output (out);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        rate = sampleRate;
        set (c);
        preamp.prepare (rate, { Pair (0.0) });
        prepareFollower();
        prepareOscillator();
        output.prepare (rate, { Pair (0.0), Pair (0.0) });
    }

    void reset (const Controls& c)
    {
        const auto before = std::pair { trimmed, farads };
        set (c);
        forAll ([] (auto& s) { s.reset(); });

        // These rest elsewhere with another trimmer or another range.
        if (! juce::exactlyEqual (before.first, trimmed))
            prepareFollower();

        if (! juce::exactlyEqual (before.second, farads))
            prepareOscillator();
    }

    void setControls (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.refresh(); });
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto [loud, y, pushed] = preamp.process ({ volts });
        x = oscillator.process ({ Pair (startPlusVolts), Pair (startLeftVolts) })[0] * Pair (0.5);      // R38, R37

        std::get<0> (output.devices).setGate (follower.process ({ loud })[0]);
        output.deviceChanged();
        return output.process ({ multiply (x, y, pushed * Pair (1.0 / feed)), loud })[0];
    }

    /** For tests: the oscillator where it enters the chip, test point A, in volts. */
    double getCarrier() const                           { return x.largest() > 0.0 ? x.largest() : -(Pair (0.0) - x).largest(); }

    template <typename Function>
    void forAll (Function&& f)                          { f (preamp); f (follower); f (oscillator); f (output); }

private:
    using Pair = dsp::circuit::Pair;
    using Limit = dsp::circuit::OutputLimit;
    using Diode = dsp::circuit::Diode;

    /** Pin 4 of the chip. When it gets close to what the chip's own diodes leave of the 12 volts, the first transistor behind
        it no longer amplifies: its base simply conducts into its collector. */
    struct Pin
    {
        static constexpr size_t ports = 1;
        static constexpr double amperes = 1.025e-3;

        void evaluate (const Pair* v, dsp::circuit::Slopes<1>& s) const
        {
            s.current[0] = dsp::circuit::junctionExp (v[0] * Pair (1.0 / junction.vt)) * Pair (amperes);
            s.slope[0][0] = s.current[0] * Pair (1.0 / junction.vt) + Pair (1.0e-12);
        }

        void limit (Pair* next, const Pair* last) const { next[0] = dsp::circuit::limitJunction (junction, next[0], last[0]); }

        dsp::circuit::JunctionLimit junction { 1.0, amperes };
    };

    /** A 1N746. Diodes for 3.3 volts do not break through at one voltage: the current grows with the seventh power of it. That
        gives the 2.15 V at 1 mA, the 3.3 V at 20 mA and the impedances of Fairchild's data sheet. Port: anode - cathode. */
    struct Zener
    {
        static constexpr size_t ports = 1;
        static constexpr double is = 1.0e-14;

        void evaluate (const Pair* v, dsp::circuit::Slopes<1>& s) const
        {
            const auto forward = dsp::circuit::junctionExp (v[0] * Pair (1.0 / junction.vt)) * Pair (is);
            const auto backward = max (Pair (0.0) - v[0], Pair (0.0)) * Pair (1.0 / 2.15);
            const auto cube = backward * backward * backward, sixth = cube * cube * Pair (1.0e-3);
            s.current[0] = forward - Pair (is) - sixth * backward;
            s.slope[0][0] = forward * Pair (1.0 / junction.vt) + sixth * Pair (7.0 / 2.15) + Pair (1.0e-12);
        }

        void limit (Pair* next, const Pair* last) const { next[0] = dsp::circuit::limitJunction (junction, next[0], last[0]); }

        dsp::circuit::JunctionLimit junction { 1.0, is };
    };

    /** The 2N4360, a P-channel junction FET between the signal and ground. No voltage at its gate leaves it open, and then
        nothing gets past it. The way it closes little by little is that of the transistor in Noventa.
        Port: signal - ground. */
    struct Gate
    {
        static constexpr size_t ports = 1;
        static constexpr double beta = 0.42e-3, threshold = 4.75, softness = 0.155;         // A/V^2, V, V

        static Pair above (Pair e)
        {
            std::array<double, Pair::size> l;
            e.store (l.data());
            for (auto& x : l)
                x = std::log1p (x);
            return Pair::load (l.data()) * Pair (softness);
        }

        void setGate (Pair volts)
        {
            open = Pair (threshold) - volts;
            const auto atGround = above (dsp::circuit::junctionExp (open * Pair (1.0 / softness)));
            ground = atGround * atGround;
        }

        void evaluate (const Pair* v, dsp::circuit::Slopes<1>& s) const
        {
            const auto one = Pair (1.0), e = dsp::circuit::junctionExp ((open + v[0]) * Pair (1.0 / softness)), atSignal = above (e);
            s.current[0] = (atSignal * atSignal - ground) * Pair (beta);
            s.slope[0][0] = Pair (2.0 * beta) * atSignal * e / (one + e);
        }

        void limit (Pair*, const Pair*) const {}

        Pair open { threshold }, ground { threshold * threshold };
    };

    /** What the chip makes at pin 2. Up to 4.5 volts at pin 4 it is a clean product, to a few parts in ten thousand. The
        numbers follow from the chip's own circuit in Motorola's data sheet. */
    Pair multiply (Pair carrier, Pair y, Pair intoPin) const
    {
        const auto stolen = intoPin * Pair (1.0304);
        return carrier * Pair (0.32695) * ((y + Pair (leak)) * Pair (2.0 / 10.05e3) - stolen) / (Pair (2.0 * 1.14e-3) - stolen);
    }

    void set (const Controls& c)
    {
        guitar.set (preamp, c.source);
        const auto below = 50.0e3 * dsp::circuit::audioTaper (c.volume);
        preamp.setOhms (volume[0], juce::jmax (closed, 50.0e3 - below));
        preamp.setOhms (volume[1], juce::jmax (closed, below));

        trimmed = c.squelch;
        follower.setOhms (squelch[0], juce::jmax (closed, 5.0e3 * (1.0 - trimmed)));
        follower.setOhms (squelch[1], juce::jmax (closed, 5.0e3 * trimmed));

        farads = c.high ? 0.015e-6 : 0.165e-6;
        for (const auto capacitor : range)
            oscillator.setFarads (capacitor, farads);
        for (const auto resistor : pitch)
            oscillator.setOhms (resistor, 4.7e3 + 50.0e3 * dsp::circuit::audioTaper (1.0 - c.pitch));

        output.setOhms (modulation[0], juce::jmax (closed, 50.0e3 * (1.0 - c.modulation)));
        output.setOhms (modulation[1], juce::jmax (closed, 50.0e3 * c.modulation));
        leak = c.leak;
    }

    void prepareFollower()                              { follower.prepare (rate, { Pair (0.0) }); }

    /** The oscillator is held where its wave passes zero and then let go. */
    void prepareOscillator()
    {
        for (const auto resistor : start)
            oscillator.setOhms (resistor, closed);

        oscillator.prepare (rate, { Pair (startPlusVolts), Pair (startLeftVolts) });

        for (const auto resistor : start)
            oscillator.setOhms (resistor, open);

        oscillator.refresh();
    }

    static constexpr int ground = dsp::circuit::Netlist::ground;
    static constexpr double open = 1.0e12, closed = 1.0, feed = 3.3e3, bandwidth = 1.0e6;   // MC1458 and 741
    static constexpr double startPlusVolts = 0.0, startLeftVolts = 2.4;
    static inline const Limit rails { -15.0, 15.0, 1.14 };
    static inline const Diode silicon { dsp::circuit::DiodePair::silicon };                 // 1N4148

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::MultiSection<6, 1, 3, Limit, Pin> preamp { rails, Pin() };
    dsp::circuit::MultiSection<3, 1, 1, Limit, Diode, Diode, Limit, Diode> follower { rails, silicon, silicon, rails, silicon };
    dsp::circuit::MultiSection<3, 2, 1, Limit, Zener, Zener> oscillator { rails, Zener(), Zener() };
    dsp::circuit::MultiSection<2, 2, 1, Gate, Limit> output { Gate(), rails };

    std::array<int, 2> volume {}, squelch {}, range {}, pitch {}, start {}, modulation {};
    Pair x { 0.0 };
    double rate = 384.0e3, leak = 0.0, trimmed = 0.3, farads = 0.015e-6;
};
}
