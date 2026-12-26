#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an Electro-Harmonix Memory Toy. Volts in, volts out.

    Electro-Harmonix states that it is based on the Deluxe Memory Man and publishes no schematic, so
    the filters, the compander and the feedback path are those of the Deluxe Memory Man, with the part
    numbers of the TotalRecall trace. The delay chips and the delay range are those of the Memory Toy.
    docs/pedals/saudade.md tells what comes from where. tests/spice/saudade.py holds the filters for ngspice.
*/
class SaudadeCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives
    struct Controls { double delay, blend, feedback; bool modulation; };     // knobs 0...1

    SaudadeCircuit()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = mixer.net;
            const auto dry = n.input(), wet = n.input();
            const auto a = n.node(), top = n.node(), wiper = n.node(), b = n.node(), plus = n.node();
            n.capacitor (wet, a, 470.0e-9);             // C31
            n.resistor (a, top, 1.0e3);                 // R45
            n.capacitor (top, ground, 47.0e-9);         // C32
            feedbackTop = n.resistor (top, wiper, 5.0e3);
            feedbackBottom = n.resistor (wiper, ground, 5.0e3);
            n.capacitor (wiper, b, 22.0e-9);            // C33
            n.resistor (b, plus, 100.0e3);              // R46
            n.resistor (dry, plus, 100.0e3);            // R6
            n.capacitor (dry, plus, 1.2e-9);            // C4
            n.output (plus);                            // IC1B doubles this
        }
        {
            auto& n = coupling.net;
            const auto in = n.input(), out = n.node();
            n.capacitor (in, out, 220.0e-9);            // C6
            n.resistor (out, ground, compressorOhms);
            n.output (out);
        }
        {
            auto& n = before.net;
            const auto in = n.input(), a = n.node(), b = n.node(), minus = n.node(), high = n.node(), out = n.node();
            n.resistor (in, a, 24.0e3);                 // R12
            n.resistor (a, ground, 51.0e3);             // R13
            n.resistor (a, b, 16.0e3);                  // R14
            n.capacitor (a, high, 2.7e-9);              // C11
            n.capacitor (b, ground, 2.7e-9);            // C12
            n.idealOpAmp (b, minus, high);              // IC3A
            n.resistor (high, minus, 33.0e3);           // R15
            n.resistor (minus, ground, 33.0e3);         // R16
            n.resistor (high, out, 1.0e3);              // R17
            n.capacitor (out, ground, 33.0e-9);         // C13
            n.output (out);
        }
        {
            auto& n = after.net;
            const auto in = n.input(), a = n.node(), b = n.node(), minus1 = n.node(), first = n.node();
            const auto c = n.node(), d = n.node(), e = n.node(), minus2 = n.node(), second = n.node(), out = n.node();
            n.resistor (in, a, 16.0e3);                 // R29
            n.resistor (a, b, 16.0e3);                  // R30
            n.capacitor (a, first, 2.7e-9);             // C17
            n.capacitor (b, ground, 2.7e-9);            // C18
            n.idealOpAmp (b, minus1, first);            // IC3B
            n.resistor (first, minus1, 33.2e3);         // R31
            n.resistor (minus1, ground, 24.3e3);        // R32
            n.resistor (first, c, 470.0);               // R33
            n.capacitor (c, ground, 47.0e-9);           // C20
            n.resistor (c, d, 15.0e3);                  // R34
            n.resistor (d, e, 16.0e3);                  // R35
            n.capacitor (d, second, 2.7e-9);            // C21
            n.capacitor (e, ground, 2.7e-9);            // C22
            n.idealOpAmp (e, minus2, second);           // IC5A
            n.resistor (second, minus2, 15.0e3);        // R36
            n.resistor (minus2, ground, 39.0e3);        // R37
            n.capacitor (second, out, 1.0e-6);          // C24
            n.resistor (out, ground, 20.0e3 * 10.0e3 / 30.0e3);     // both inputs of the NE570
            n.output (out);
        }
        {
            auto& n = darken.net;
            const auto in = n.input(), minus = n.node(), a = n.node(), out = n.node();
            n.resistor (in, minus, 240.0e3);            // R42
            n.resistor (minus, out, 180.0e3);           // R43
            n.capacitor (minus, out, 150.0e-12);        // C28
            n.resistor (minus, a, 330.0e3);             // R44
            n.capacitor (a, out, 120.0e-12);            // C29
            n.idealOpAmp (ground, minus, out);          // IC5B
            n.output (ground, out);                     // the echo adds up with the clean signal
        }
    }

    /** 30 to 550 ms, as in the manual. The clock circuit makes the time proportional to the pot. */
    static constexpr double seconds (double delay)      { return 0.030 + 0.520 * delay; }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        set (c);
        mixer.prepare (sampleRate, { Pair (0.0), Pair (0.0) });
        coupling.prepare (sampleRate, 0.0);
        before.prepare (sampleRate, 0.0);
        after.prepare (sampleRate, 0.0);
        darken.prepare (sampleRate, 0.0);
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.reset(); });
        chips.reset();
        compressorLevel = expanderLevel = fromChips = dsp::circuit::Pair (0.0);
        triangle = 0.0;
        slope = 1.0;
        depth = c.modulation ? 1.0 : 0.0;
    }

    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    /** For tests: the average level at pins 14 and 15 of the NE570, where the calibration sheet measures. */
    double getReceivedLevel() const                     { return expanderLevel.largest(); }

    dsp::circuit::Pair process (dsp::circuit::Pair dry)
    {
        using namespace dsp::circuit;

        // NE570, second half: the louder the signal, the more gain. R39 takes a little of the control current away,
        // so the end of a repeat drops faster than the original did.
        const auto received = after.process (fromChips);
        track (expanderLevel, received);
        const auto expanded = saturate (received * max (expanderLevel - Pair (stolenLevel), Pair (0.0)) * Pair (expanderOhms / unityOhms), rail);

        const auto mixed = mixer.process ({ dry, expanded })[0] * Pair (2.0);

        // First half, the other way round.
        const auto compressed = saturate (coupling.process (mixed) * Pair (unityOhms / compressorOhms) / max (compressorLevel, Pair (lowestLevel)), rail);
        track (compressorLevel, compressed);

        fromChips = saturate (chips.process (saturate (before.process (compressed) * Pair (1.0 / beforeGain), chipLimit), nextTicks()), chipLimit) * Pair (1.0 / afterGain);

        return (dry * Pair (1.0 - blend) + darken.process (expanded) * Pair (blend)) * Pair (outputGain);
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (mixer); f (coupling); f (before); f (after); f (darken); }

private:
    void set (const Controls& c)
    {
        const auto turn = dsp::circuit::audioTaper (c.feedback);
        mixer.setOhms (feedbackTop, 10.0e3 * (1.0 - turn));
        mixer.setOhms (feedbackBottom, 10.0e3 * turn);
        blend = c.blend;
        delaySeconds = seconds (c.delay);
        modulation = c.modulation ? 1.0 : 0.0;
    }

    /** The NE570 averages the rectified signal with 10k and 1 uF. */
    void track (dsp::circuit::Pair& level, dsp::circuit::Pair signal) const
    {
        level = level + (abs (signal) - level) * dsp::circuit::Pair (100.0 / stepsPerSecond);
    }

    /** Samples that the chips take in this step. */
    double nextTicks()
    {
        triangle += slope * 4.0 * modulationHertz / stepsPerSecond;
        if (std::abs (triangle) > 1.0)
        {
            triangle = std::copysign (2.0, triangle) - triangle;
            slope = -slope;
        }

        depth += (modulation - depth) * 60.0 / stepsPerSecond;          // C37 and R53
        const auto steps = delaySeconds * (1.0 + modulationDepth * depth * triangle) * stepsPerSecond;
        return chipLength / (steps - 2.0);              // the calculation itself takes two
    }

    static constexpr double compressorOhms = 20.0e3 * 68.0e3 / 88.0e3;          // inside the NE570, parallel to R9
    static constexpr double expanderOhms = 20.0e3 + 7.5e3;                      // the same and R40
    static constexpr double unityOhms = 10.0e3 * 20.0e3 * 140.0e-6 / 2.0;       // times the average level: R1, R2 and the bias current of the NE570
    static constexpr double lowestLevel = 0.001, stolenLevel = 0.006;           // volts
    static constexpr double beforeGain = 2.0 * 51.0 / 75.0, afterGain = (1.0 + 33.2 / 24.3) * (1.0 + 15.0 / 39.0);     // the trimmers make up for these
    static constexpr double chipLimit = 1.3, rail = 4.0;                        // for a supply of 9 V
    static constexpr double outputGain = 1.41;                                  // trimmer 7 of the Memory Toy: as loud as bypass at half BLEND
    static constexpr double modulationHertz = 0.5, modulationDepth = 0.02;
    static constexpr int chipLength = 4096;                                     // four BL3208 with 2048 stages each

    dsp::circuit::MultiSection<4, 2, 1> mixer;
    dsp::circuit::Section<1> coupling;
    dsp::circuit::Section<3> before;
    dsp::circuit::Section<6> after;
    dsp::circuit::Section<2> darken;
    dsp::circuit::BucketBrigade chips { chipLength, 0.14 };

    dsp::circuit::Pair compressorLevel { 0.0 }, expanderLevel { 0.0 }, fromChips { 0.0 };
    double stepsPerSecond = 192000.0, delaySeconds = 0.3, blend = 0.5, modulation = 0.0;
    double triangle = 0.0, slope = 1.0, depth = 0.0;
    int feedbackTop = 0, feedbackBottom = 0;
};
}
