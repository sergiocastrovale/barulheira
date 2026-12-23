#pragma once

#include "Drift.h"
#include "dsp/BucketBrigade.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Fairfield Shallow Water. Volts in, volts out.

    A delay chip with 1024 stages, moved by random steps (see Drift), and after it a low-pass that opens and
    closes with the level of the guitar. Part numbers and values are those of the PedalPCB Low Tide, a clone.
    tests/spice/deriva.py holds the same circuit for ngspice, with the clock standing still.
*/
class DerivaCircuit
{
public:
    static constexpr double wantedRate = 192000.0;
    struct Controls { double rate, damp, depth, lpg, mix, volume; };     // knobs 0...1

    DerivaCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = front.net;
            const auto in = n.input(), vcc = n.supply (supply);
            const auto a = n.node(), gate = n.node(), source = n.node(), leg = n.node(), drain = n.node();
            n.capacitor (in, a, 47.0e-9);               // C1
            n.resistor (a, gate, 100.0e3);              // R2
            n.resistor (gate, ground, 2.0e6);           // R5
            n.port (gate, source);                      // Q1
            n.port (drain, source);
            n.resistor (vcc, drain, 10.0e3);            // R4
            n.resistor (source, ground, 2.2e3);         // R3
            n.capacitor (source, leg, 22.0e-6);         // C19
            n.resistor (leg, ground, 1.0e3);            // R52, the boost switch is on
            n.output (drain);                           // Q2 follows it
        }
        {
            auto& n = before.net;
            const auto in = n.input(), a = n.node(), b = n.node(), minus = n.node(), high = n.node(), out = n.node();
            n.capacitor (in, a, 100.0e-9);              // C2
            n.resistor (a, b, 100.0e3);                 // R8
            n.capacitor (b, ground, 1.0e-9);            // C3
            n.resistor (b, high, 12.0e3);               // R9
            n.resistor (b, minus, 68.0e3);              // R10
            n.capacitor (minus, high, 220.0e-12);       // C4
            n.idealOpAmp (ground, minus, high);         // IC4.2
            n.resistor (high, out, 16.0e3);             // R11
            n.capacitor (out, ground, 1.0e-9);          // C23
            n.output (out);
        }
        {
            auto& n = after.net;
            const auto in = n.input(), a = n.node(), b = n.node(), out = n.node();
            n.resistor (in, a, 5.0e3);                  // R58 and R59
            n.capacitor (a, ground, 1.0e-9);            // C26
            n.capacitor (a, b, 1.0e-6);                 // C25
            n.resistor (b, out, 10.0e3);                // R57
            n.resistor (out, ground, 10.0e3);           // R24
            n.output (out);
        }
        {
            auto& n = sense.net;
            const auto in = n.input(), a = n.node(), wiper = n.node(), b = n.node(), base = n.node();
            n.capacitor (in, a, 10.0e-9);               // C18
            gateTop = n.resistor (a, wiper, 50.0e3);
            gateBottom = n.resistor (wiper, ground, 50.0e3);
            n.resistor (wiper, b, 470.0e3);             // R51
            n.capacitor (b, base, 100.0e-9);            // C17
            n.capacitor (wiper, base, 1.0e-9);          // C15
            n.resistor (base, ground, 240.0e3);         // R48, R49 and Q3 itself
            n.output (base);
        }
        {
            auto& n = rectifier.net;
            const auto up = n.input(), down = n.input(), a = n.node(), b = n.node(), both = n.node(), out = n.node();
            n.capacitor (up, a, 100.0e-9);              // C14
            n.resistor (a, ground, 10.0e3);             // R66
            n.port (a, both);                           // D2
            n.capacitor (down, b, 100.0e-9);            // C12
            n.resistor (b, ground, 10.0e3);             // R47
            n.port (b, both);                           // D1
            n.resistor (both, out, 4.7e3);              // R44
            n.capacitor (out, ground, 1.0e-6);          // C11
            n.resistor (out, ground, 100.0e3);          // R45
            n.output (out);
        }
        {
            auto& n = mixer.net;
            const auto wet = n.input(), dry = n.input(), vcc = n.supply (supply);
            const auto a = n.node(), b = n.node(), wiper = n.node(), gate = n.node(), source = n.node(), drain = n.node(), emitter = n.node(), out = n.node();
            n.capacitor (wet, a, 1.0e-6);               // C8
            n.capacitor (dry, b, 1.0e-6);               // C7
            mixTop = n.resistor (a, wiper, 50.0e3);
            mixBottom = n.resistor (wiper, b, 50.0e3);
            volumeTop = n.resistor (wiper, gate, 50.0e3);
            volumeBottom = n.resistor (gate, ground, 50.0e3);
            n.resistor (gate, ground, 100.0e3);         // R16
            n.port (gate, source);                      // Q4
            n.port (drain, source);
            n.resistor (source, ground, 1.0e3);         // R14
            n.resistor (vcc, drain, 16.0e3);            // R15
            n.idealOpAmp (drain, emitter, emitter);     // Q5
            n.capacitor (emitter, out, 100.0e-9);       // C6
            n.resistor (out, ground, 220.0e3);          // R19
            n.output (out);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        drift.prepare (sampleRate);
        set (c);
        const auto rest = front.prepare (sampleRate, 0.0);
        before.prepare (sampleRate, rest);
        after.prepare (sampleRate, 0.0);
        sense.prepare (sampleRate, rest);
        rectifier.prepare (sampleRate, { Pair (0.0), Pair (0.0) });
        mixer.prepare (sampleRate, { Pair (0.0), Pair (rest * dryShare) });
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.reset(); });
        chip.reset();
        drift.reset();
        control = dsp::circuit::Pair (controlRest);
        held1 = held2 = lastError1 = lastError2 = dsp::circuit::Pair (0.0);
    }

    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;
        const auto strong = front.process (volts);
        const auto delayed = saturate (chip.process (saturate (before.process (strong), chipLimit), nextTicks()), chipLimit);
        follow (strong);
        return mixer.process ({ lowPassGate (after.process (delayed)), strong * Pair (dryShare) })[0];
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (front); f (before); f (after); f (sense); f (rectifier); f (mixer); }

    static constexpr int samples = 512;                 // a V3207 has 1024 stages

private:
    double nextTicks()                                  { return samples / (samples / drift.next() * stepsPerSecond - 2.0); }      // the calculation itself takes two

    /** The level of the guitar becomes the control voltage of the filter, from nothing to all in 30 mV. */
    void follow (dsp::circuit::Pair strong)
    {
        using dsp::circuit::Pair;
        const auto phase = saturate (sense.process (strong), splitterLimit);        // Q3 puts it out upright and upside down
        const auto level = rectifier.process ({ phase, Pair (0.0) - phase })[0];
        const auto wanted = max (min (Pair (controlRest) + Pair (1.0 + 1.0e6 / (4.7e3 * 470.0e3 / 474.7e3)) * level, Pair (supply - 1.5)), Pair (0.0));     // IC4.1, R30, R31, R46
        control = control + (wanted - control) * Pair (juce::jmin (1.0, juce::MathConstants<double>::twoPi * 3.2e3 / stepsPerSecond));
    }

    /** Two amplifiers of an LM13700, whose gain is a current, charge two capacitors. The larger the current, the higher the
        corner of this low-pass, up to 24 kHz. Without a current nothing gets through. Voltages count from half the supply.

        The corner moves, so this does not fit into a Netlist, whose matrices are expensive to change. */
    dsp::circuit::Pair lowPassGate (dsp::circuit::Pair input)
    {
        using dsp::circuit::Pair;
        const auto one = Pair (1.0), open = control - Pair (1.25);
        const auto amps = (open + sqrt (open * open + Pair (4.0e-4))) * Pair (0.5 / (2.0 * 2.2e3));       // R29 feeds both

        // The diodes inside keep the amplifiers linear until all of their current is used up. How far that is comes
        // from the step before.
        const auto share = [] (Pair error, double limit) { const auto r = error * Pair (1.0 / limit), r2 = r * r; return Pair (1.0) / (Pair (limit) * sqrt (sqrt (Pair (1.0) + r2 * r2))); };
        const auto g1 = amps * share (lastError1, 0.331) * Pair (0.5 / (1.0e-9 * stepsPerSecond));        // C9
        const auto g2 = amps * share (lastError2, 0.389) * Pair (0.5 / (4.7e-9 * stepsPerSecond) / 11.0); // C24

        // held1 is the voltage across C9, held2 the one across C24, which is the output.
        const auto across = (held1 + g1 * (input - held2 * Pair (1.0 / 11.0))) / (one + (g1 + g1 * g2) * Pair (1.0 / 11.0));
        const auto out = held2 + g2 * across;
        held1 = across + across - held1;
        held2 = out + out - held2;
        lastError1 = input - (across + out) * Pair (1.0 / 11.0);
        lastError2 = across * Pair (1.0 / 11.0);
        return out;
    }

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        drift.set ({ c.rate, c.damp, c.depth });
        sense.setOhms (gateTop, 100.0e3 * (1.0 - audioTaper (c.lpg)));
        sense.setOhms (gateBottom, 100.0e3 * audioTaper (c.lpg));
        mixer.setOhms (mixTop, 100.0e3 * (1.0 - c.mix));
        mixer.setOhms (mixBottom, 100.0e3 * c.mix);
        mixer.setOhms (volumeTop, 100.0e3 * (1.0 - audioTaper (c.volume)));
        mixer.setOhms (volumeBottom, 100.0e3 * audioTaper (c.volume));
    }

    static constexpr double supply = 8.6;               // 9 V behind a diode
    static constexpr double dryShare = 1.8 / 5.1;       // R6, R7
    static constexpr double chipLimit = 0.7;            // of a V3207 with 5 V
    static constexpr double splitterLimit = 1.0;        // of Q3
    static constexpr double controlRest = 1.0;          // volts, set by TRIM2: just closed

    dsp::circuit::Section<2, dsp::circuit::JfetAmplifier> front { dsp::circuit::JfetAmplifier { 1.2e-3, -1.3 } };        // 2SK208-Y
    dsp::circuit::Section<4> before;
    dsp::circuit::Section<2> after;
    dsp::circuit::Section<3> sense;
    dsp::circuit::MultiSection<3, 2, 1, dsp::circuit::Diode, dsp::circuit::Diode> rectifier { dsp::circuit::DiodePair::schottky, dsp::circuit::DiodePair::schottky };
    dsp::circuit::MultiSection<3, 2, 1, dsp::circuit::JfetAmplifier> mixer { dsp::circuit::JfetAmplifier { 0.94e-3, -0.8 } };       // J201
    dsp::circuit::BucketBrigade chip { samples, 0.035 };
    Drift drift;

    dsp::circuit::Pair control { controlRest }, held1 { 0.0 }, held2 { 0.0 }, lastError1 { 0.0 }, lastError2 { 0.0 };
    double stepsPerSecond = 192000.0;
    int gateTop = 0, gateBottom = 0, mixTop = 0, mixBottom = 0, volumeTop = 0, volumeBottom = 0;
};
}
