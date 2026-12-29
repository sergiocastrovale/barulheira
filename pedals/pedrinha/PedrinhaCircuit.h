#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an Electro-Harmonix Small Stone, issue J, part numbers as in the drawing of General Guitar Gadgets.

    Four stages turn the phase, and the sum with the clean signal has two notches. Each stage is an amplifier whose strength
    follows a current, with a capacitor that it charges and a follower behind it. All four get the same current from one
    oscillator. Color sends the end of the chain back to the input and makes the sweep wider and slower.
    Volts in, volts out. tests/spice/pedrinha.py holds the same circuit for ngspice.
*/
class PedrinhaCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;
    struct Controls { double rate; bool color; };       // rate: 0...1

    PedrinhaCircuit()
    {
        auto& n = chain.net;
        const auto in = n.input(), plus = n.supply (supplyVolts), half = n.supply (halfVolts);
        const auto a = n.node(), base = n.node(), emitter = n.node(), second = n.node(), dry = n.node(), first = n.node();
        n.resistor (in, a, 100.0e3);                    // R4
        n.capacitor (a, base, 6.8e-9);                  // C2
        n.resistor (base, half, 470.0e3);               // R5
        n.port (base, emitter, base, emitter);          // Q1
        n.port (base, second, second, emitter);
        n.resistor (plus, second, 10.0e3);              // R6
        n.port (plus, second, plus, second);            // Q2
        n.port (dry, second, plus, dry);
        n.resistor (emitter, ground, 4.7e3);            // R7
        n.resistor (emitter, dry, 4.7e3);               // R42
        n.capacitor (dry, first, 10.0e-6);              // C3

        auto wet = stage (n, half, first, 30.0e3);      // R25, R27, R30, C4, IC1
        wet = stage (n, half, wet, 27.0e3);             // R28, R29, R32, C5, IC2
        wet = stage (n, half, wet, 27.0e3);             // R41, R40, R38, C9, IC3
        wet = stage (n, half, wet, 27.0e3);             // R37, R36, R34, C8, IC4

        const auto mix = n.node(), out = n.node();
        n.resistor (dry, mix, 30.0e3);                  // R8
        n.resistor (wet, mix, 27.0e3);                  // R13
        n.capacitor (mix, out, 100.0e-9);               // C7
        n.resistor (out, ground, 1.0 / (1.0 / 470.0e3 + 1.0e-6));       // R14 and the input of what comes next

        const auto divided = n.node(), back = n.node(), pole = n.node();
        n.resistor (wet, divided, 3.3e3);               // R11
        n.resistor (divided, ground, 4.7e3);            // R12
        n.resistor (divided, back, 27.0e3);             // R10
        n.capacitor (back, pole, 100.0e-9);             // C6
        toInput = n.resistor (pole, a, 270.0e3);        // R9, and the switch across it
        toGround = n.resistor (pole, ground, 1.0);
        n.output (out);
    }

    void prepare (double rate, const Controls& c)
    {
        perStep = oscillatorInterval / rate;
        set (c);
        setAmperes (startAmperes);
        chain.prepare (rate, 0.0);
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        rising = true;
        next = startAmperes;
        height = heightAt (startAmperes);
        setAmperes (startAmperes);
        chain.reset();
        untilOscillator = 0;
    }

    void setControls (const Controls& c)                { set (c); chain.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        if (untilOscillator-- == 0)
        {
            // The oscillator is slow, so it is calculated less often. The current moves in a straight line between two of its steps.
            untilOscillator = oscillatorInterval - 1;
            amperes = next;
            next = held > 0.0 ? held : oscillate();
            slope = (next - amperes) * (1.0 / oscillatorInterval);
            setAmperes (amperes + slope);
            chain.deviceChanged();
        }
        else
        {
            setAmperes (amperes + slope);
        }

        return chain.process (volts);
    }

    /** For tests: the current into each stage stays like this. 0: it moves again. */
    void hold (double fixed)                            { held = fixed; }
    /** For tests: the current into each stage now. */
    double getAmperes() const                           { return amperes; }

    template <typename Function>
    void forAll (Function&& f)                          { f (chain); }

private:
    /** An amplifier that puts out a current. How strong it is, and how much it can give, follows another current.
        Port: between its inputs, the current flows from its output to ground. */
    struct Transconductor
    {
        static constexpr size_t ports = 1;

        void evaluate (const dsp::circuit::Pair* v, dsp::circuit::Slopes<1>& s) const
        {
            using dsp::circuit::Pair;
            const auto one = Pair (1.0), bend = one - Pair (2.0) / (dsp::circuit::junctionExp (v[0] * Pair (1.0 / thermal)) + one);
            s.current[0] = Pair (amperes) * bend;
            s.slope[0][0] = Pair (amperes * 0.5 / thermal) * (one - bend * bend);
        }

        void limit (dsp::circuit::Pair*, const dsp::circuit::Pair*) const {}

        double amperes = 0.0;
    };

    /** Returns its output. */
    static int stage (dsp::circuit::Netlist& n, int half, int from, double ohms)
    {
        const auto minus = n.node(), charge = n.node(), out = n.copy (charge, follower);
        n.resistor (from, minus, ohms);
        n.resistor (minus, half, 1.0e3);
        n.resistor (minus, out, 27.0e3);
        n.capacitor (from, charge, 6.8e-9);
        n.port (minus, half, charge, ground);
        return out;
    }

    void set (const Controls& c)
    {
        color = c.color;
        chain.setOhms (toInput, color ? 1.0 : 270.0e3);
        chain.setOhms (toGround, color ? 1.0e12 : 1.0);

        // R21, R22 and R23 feed the input of IC5, which is a diode to ground. Its current is what charges C12.
        feedOhms = 1.0e6 * dsp::circuit::audioTaper (1.0 - c.rate) + 1.0 / (1.0 / 27.0e3 + 1.0 / 7.5e3);
        drop = 0.6;
        for (int k = 0; k < 20; ++k)
            drop = thermal * std::log ((1.65 - drop) / feedOhms / 5.0e-15);
        charging = chargingAt (startAmperes);
    }

    /** Everything that the pedal takes from its 9 V flows through 470 ohms. The stages take eight times their current, so the sweep gets slower at its top. */
    double chargingAt (double current) const
    {
        const auto volts = 7.79 - 470.0 * (8.0 * current + 2.0 * charging);
        return (volts * 7.5 / 34.5 - drop) / feedOhms;
    }

    /** The voltage at C12 that drives this current into each stage, but for a constant: three junctions in a row, and R24, which carries all four.
        8.6 ohms are for the output of IC5, which loses a little while its collector goes down. */
    static double heightAt (double current)             { return 3.0 * thermal * std::log (current) + 4.0 * 110 * current; }

    /** C12 is charged and discharged in turn. IC5, Q3 and Q4 turn around when the current for the stages gets too large or too small. */
    double oscillate()
    {
        charging = chargingAt (next);
        height += (rising ? charging : -charging) * perStep / 33.0e-6;
        auto current = next;
        for (int k = 0; k < 3; ++k)
            current = juce::jmax (0.5 * current, current - (heightAt (current) - height) / (3.0 * thermal / current + 4.0 * 110));
        // The limits are those of the full circuit in ngspice. At high speed it takes a moment to turn around.
        if (current >= (color ? 206.8e-6 : 140.9e-6) + 0.015 * charging)
            rising = false;
        else if (current <= (color ? 10.2e-6 : 16.0e-6) - 1.1e-4 * std::sqrt (charging))
            rising = true;
        return current;
    }

    void setAmperes (double now)
    {
        amperes = now;
        std::get<2> (chain.devices).amperes = std::get<3> (chain.devices).amperes = std::get<4> (chain.devices).amperes = std::get<5> (chain.devices).amperes = now;
    }

    static constexpr int ground = dsp::circuit::Netlist::ground, oscillatorInterval = 8;
    static constexpr double thermal = dsp::circuit::thermalVoltage;
    static constexpr double supplyVolts = 7.45, halfVolts = 2.98;       // what is left of 9 V behind 470 ohms, and R1, R3
    static constexpr double follower = 0.972;                           // what the two transistors behind each stage lose at their load
    static constexpr double startAmperes = 40.0e-6;

    dsp::circuit::Section<8, dsp::circuit::Bjt, dsp::circuit::Bjt, Transconductor, Transconductor, Transconductor, Transconductor> chain
        { dsp::circuit::Bjt { 5.9e-15, 400.0, 2.0, 62.0 }, dsp::circuit::Bjt { 6.7e-15, 250.0, 5.0, 45.0 }, {}, {}, {}, {} };      // 2N5088, 2N5087

    double perStep = 0.0, feedOhms = 1.0, drop = 0.0, charging = 0.0, height = 0.0, amperes = 0.0, next = 0.0, slope = 0.0, held = 0.0;
    bool color = false, rising = true;
    int toInput = 0, toGround = 0, untilOscillator = 0;
};
}
