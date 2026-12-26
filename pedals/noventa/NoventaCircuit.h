#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an MXR Phase 90 with 741 amplifiers, part numbers as in the drawing of General Guitar Gadgets.

    Four stages turn the phase, and the sum with the clean signal has two notches. Four FETs work as resistors that all follow
    one oscillator. The later circuit, of the block logo pedals, also sends the end of the chain back to its second stage.
    Volts in, volts out. All voltages count from the 5 V that the pedal makes for itself.
    tests/spice/noventa.py holds the same circuit for ngspice.
*/
class NoventaCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;          // the FETs bend softly, so it needs less than the overdrives
    enum Version { script, block };
    struct Controls { double speed; Version version; };     // speed: 0...1

    NoventaCircuit()
    {
        {
            auto& n = input.net;
            const auto in = n.input(), a = n.node(), plus = n.node(), out = n.node();
            n.resistor (in, a, 10.0e3);                     // R1
            n.capacitor (a, plus, 10.0e-9);                 // C1
            n.resistor (plus, reference, 470.0e3);          // R2
            n.opAmp (plus, out, out, bandwidth);            // IC1
            n.output (out);
        }
        {
            auto& n = first.net;
            const auto in = n.input(), minus = n.node(), out = n.node();
            stage (n, in, minus, out);                      // R3, R7, R11, C2, Q1, IC2
            n.output (out);
        }
        {
            auto& n = others.net;
            const auto in = n.input(), minus2 = n.node(), out2 = n.node(), minus3 = n.node(), out3 = n.node(), minus4 = n.node(), out4 = n.node();
            stage (n, in, minus2, out2);                    // R4, R8, R12, C3, Q2, IC3
            stage (n, out2, minus3, out3);                  // R5, R9, R13, C4, Q3, IC4
            stage (n, out3, minus4, out4);                  // R6, R10, R14, C5, Q4, IC5
            feedback = n.resistor (out4, minus2, 22.0e3);   // R15
            n.output (out4);
        }
        {
            auto& n = mixer.net;
            const auto dry = n.input(), wet = n.input(), ground = n.supply (groundVolts), b = n.node(), c = n.node(), next = n.node(), out = n.node();
            n.resistor (dry, b, 150.0e3);                   // R27
            n.resistor (wet, b, 150.0e3);                   // R24
            n.resistor (b, c, 150.0e3);                     // R26
            n.port (reference, b, reference, b);            // Q5
            n.port (c, b, reference, c);
            n.resistor (c, ground, 56.0e3);                 // R28
            n.capacitor (c, next, 47.0e-9);                 // C9
            n.resistor (next, reference, 150.0e3);          // R29
            n.resistor (next, out, 10.0e3);                 // R30
            n.resistor (out, reference, 1.0e6);             // the input of what comes next
            n.output (out);
        }
        {
            auto& n = oscillator.net;
            const auto push = n.input(), ground = n.supply (groundVolts), plus = n.node(), minus = n.node(), out = n.node();
            const auto timing = n.node(), gates = n.node(), trimmer = n.node();
            n.resistor (push, plus, 150.0e3);               // R23
            n.resistor (plus, out, 470.0e3);                // R25
            n.resistor (timing, minus, 150.0e3);            // R19
            n.capacitor (minus, out, 10.0e-9);              // C8
            speed = n.resistor (out, timing, 100.0e3);      // R20, R21
            n.capacitor (timing, ground, 15.0e-6);          // C7
            n.opAmp (plus, minus, out, bandwidth);          // IC6
            n.resistor (timing, gates, 3.9e6);               // R18
            n.resistor (gates, trimmer, 1.0e6);              // R17
            n.capacitor (gates, reference, 47.0e-9);         // C10
            n.resistor (reference, trimmer, 250.0e3 * (1.0 - wiper));       // R22
            n.resistor (trimmer, ground, 250.0e3 * wiper);
            n.output (gates);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        nextGate = oscillator.prepare (rate / oscillatorInterval, 0.0);
        pushFor = juce::roundToInt (0.005 * rate / oscillatorInterval);
        setGates (nextGate);
        input.prepare (rate, 0.0);
        first.prepare (rate, 0.0);
        others.prepare (rate, 0.0);
        mixer.prepare (rate, { dsp::circuit::Pair (0.0), dsp::circuit::Pair (0.0) });
        restingGate = nextGate;
        reset (c);
    }

    /** Afterwards the oscillator starts as if the battery had just been connected: from the middle, upwards. */
    void reset (const Controls& c)
    {
        set (c);
        setGates (nextGate = restingGate);
        forAll ([] (auto& s) { s.reset(); });
        oscillator.reset();
        pushes = pushFor;
        untilOscillator = 0;
    }

    void setControls (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.refresh(); });
        oscillator.refresh();
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilOscillator-- == 0)
        {
            // The oscillator is slow, so it is calculated less often. The gates move in a straight line between two of its steps.
            untilOscillator = oscillatorInterval - 1;
            gate = nextGate;
            nextGate = held < 0.0 ? held : oscillator.process (Pair (pushes > 0 ? 1.0 : 0.0)).largest();
            pushes = juce::jmax (0, pushes - 1);
            perStep = (nextGate - gate) * (1.0 / oscillatorInterval);
            setGates (gate + perStep);
            first.deviceChanged();
            others.deviceChanged();
        }
        else
        {
            setGates (gate + perStep);
        }

        const auto dry = input.process (volts);
        return mixer.process ({ dry, others.process (first.process (dry)) })[0];
    }

    /** For tests: the gates stay at this voltage. 0: they move again. */
    void holdGates (double volts)                       { held = volts; }
    /** For tests: the voltage of the gates now. */
    double getGates() const                             { return gate; }

    template <typename Function>
    void forAll (Function&& f)                          { f (input); f (first); f (others); f (mixer); }

private:
    /** The channel of a 2N5952. The textbook formula closes at one certain voltage, a real one gradually. The current is the
        difference between two sides that look the same, so it also bends the signal the way a real one does.
        Fitted to the curves that Eichas, Fink, Holters and Zoelzer measured, and to the sweep of their pedal.
        Port: drain - source. */
    struct Channel
    {
        static constexpr size_t ports = 1;
        static constexpr double beta = 0.91e-3, threshold = -2.7, softness = 0.155;         // A/V^2, V, V

        void setGate (double volts)
        {
            open = volts - threshold;
            const auto atSource = softness * std::log1p (std::exp (open / softness));
            source = beta * atSource * atSource;
        }

        void evaluate (const dsp::circuit::Pair* v, dsp::circuit::Slopes<1>& s) const
        {
            using dsp::circuit::Pair;
            const auto one = Pair (1.0), e = dsp::circuit::junctionExp ((Pair (open) - v[0]) * Pair (1.0 / softness));
            std::array<double, Pair::size> l;
            e.store (l.data());
            for (auto& x : l)
                x = std::log1p (x);

            const auto atDrain = Pair::load (l.data()) * Pair (softness);
            s.current[0] = Pair (source) - Pair (beta) * atDrain * atDrain;
            s.slope[0][0] = Pair (2.0 * beta) * atDrain * e / (one + e);
        }

        void limit (dsp::circuit::Pair*, const dsp::circuit::Pair*) const {}

        double open = 0.0, source = 0.0;
    };

    static void stage (dsp::circuit::Netlist& n, int in, int minus, int out)
    {
        const auto plus = n.node();
        n.resistor (in, minus, 10.0e3);
        n.resistor (minus, out, 10.0e3);
        n.capacitor (in, plus, 47.0e-9);
        n.resistor (plus, reference, 22.0e3);
        n.port (plus, reference);
        n.opAmp (plus, minus, out, bandwidth);
    }

    void set (const Controls& c)
    {
        oscillator.setOhms (speed, 4.7e3 + 500.0e3 * dsp::circuit::audioTaper (1.0 - c.speed));
        others.setOhms (feedback, c.version == block ? 22.0e3 : 1.0e12);
    }

    void setGates (double volts)
    {
        gate = volts;
        std::get<0> (first.devices).setGate (volts);
        const auto same = std::get<0> (first.devices);
        std::get<0> (others.devices) = std::get<2> (others.devices) = std::get<4> (others.devices) = same;
    }

    using Limit = dsp::circuit::OutputLimit;

    static constexpr int reference = dsp::circuit::Netlist::ground, oscillatorInterval = 8;
    static constexpr double groundVolts = -5.0, batteryVolts = 4.0, bandwidth = 1.0e6;
    static constexpr double wiper = 0.337;                  // the trimmer, set for the sweep of a measured pedal
    static inline const Limit rails { groundVolts, batteryVolts, 1.0 };                     // 741

    dsp::circuit::Section<2, Limit> input { rails };
    dsp::circuit::Section<2, Channel, Limit> first { Channel(), rails };
    dsp::circuit::Section<6, Channel, Limit, Channel, Limit, Channel, Limit> others { Channel(), rails, Channel(), rails, Channel(), rails };
    dsp::circuit::MultiSection<1, 2, 1, dsp::circuit::Bjt> mixer { dsp::circuit::Bjt { 1.41e-15, 100.0, 5.0, 18.7 } };      // 2N4125
    dsp::circuit::Section<4, Limit> oscillator { rails };

    double gate = 0.0, nextGate = 0.0, restingGate = 0.0, perStep = 0.0, held = 0.0;
    int speed = 0, feedback = 0, untilOscillator = 0, pushes = 0, pushFor = 0;
};
}
