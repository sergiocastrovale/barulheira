#pragma once

#include "dsp/BucketBrigade.h"
#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of the Boss CE-1 Chorus Ensemble with an MN3002. Volts in, volts out.

    An amplifier that lifts the guitar 34 dB, from which the signal goes on as it is and once more through a delay chip with a
    filter on either side. The clock of the chip follows one of two oscillators: a triangle that always swings equally far
    (chorus), or two capacitors behind each other that nearly make a sine (vibrato). Part numbers are those of the service notes
    of 1976. tests/spice/conjunto.py holds the same circuit for ngspice, and conjunto_clock.py the clock.
*/
class ConjuntoCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;

    static constexpr bool neverRests = true;            // for the oscillator
    static constexpr double wantedRate = 192000.0;      // almost linear, so it needs less than the overdrives

    struct Controls
    {
        double level, intensity, depth, rate;           // knobs 0...1
        bool high, effect, vibrato, stereo;             // stereo: left the plain signal, right the effect
        Source source;
    };

    ConjuntoCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = straight.net;
            const auto plug = lowGuitar.add (n, n.input());
            n.resistor (plug, ground, 50.0e3);          // VR11
            n.output (plug);
        }
        {
            auto& n = microphone.net;
            const auto plug = highGuitar.add (n, n.input()), vcc = n.supply (13.0);
            const auto a = n.node(), base = n.node(), collector = n.node(), emitter = n.node(), out = n.node();
            n.resistor (plug, ground, 4.7e3);           // R01
            n.capacitor (plug, a, 1.0e-6);              // C02
            n.resistor (a, base, 1.5e3);                // R02
            n.capacitor (base, ground, 1.0e-9);         // C01
            n.resistor (base, ground, 56.0e3);          // R03
            n.resistor (base, collector, 330.0e3);      // R06
            n.port (base, emitter, base, emitter);      // Q1
            n.port (base, collector, collector, emitter);
            n.resistor (emitter, ground, 680.0);        // R05
            n.resistor (vcc, collector, 10.0e3);        // R07
            n.capacitor (collector, out, 1.0e-6);       // C03
            n.resistor (out, ground, 100.0e3);          // R04
            n.resistor (out, ground, 50.0e3);           // VR11
            n.output (out);
        }
        {
            auto& n = amplifier.net;
            const auto top = n.input(), wiper = n.node(), plus = n.node(), minus = n.node(), leg = n.node(), out = n.node();
            levelTop = n.resistor (top, wiper, 25.0e3);
            levelBottom = n.resistor (wiper, ground, 25.0e3);
            n.resistor (wiper, plus, 10.0e3);           // R8
            n.capacitor (plus, ground, 100.0e-12);      // C06
            n.opAmp (plus, minus, out, bandwidth);      // IC1
            n.resistor (minus, out, 470.0e3);           // R11
            n.resistor (minus, leg, 10.0e3);            // R12
            n.capacitor (leg, ground, 0.47e-6);         // C07
            n.output (out);
        }
        {
            auto& n = before.net;
            const auto in = n.input(), vcc = n.supply (14.0), low = n.supply (-14.0);
            const auto a = n.node(), b = n.node(), base = n.node(), emitter = n.node(), out = n.node();
            n.resistor (in, a, 22.0e3);                 // R13
            n.capacitor (in, a, 6.8e-9);                // C08
            n.resistor (a, ground, 10.0e3);             // R15
            n.resistor (a, b, 10.0e3);                  // R14
            n.capacitor (b, emitter, 4.7e-9);           // C12
            n.resistor (b, base, 10.0e3);               // R16
            n.capacitor (base, ground, 1.0e-9);         // C11
            transistor (n, base, emitter, vcc);         // Q2
            n.resistor (emitter, low, 10.0e3);          // R18
            n.capacitor (emitter, out, 100.0e-9);       // C14
            n.resistor (out, ground, 100.0e3);          // R21
            n.output (out);
        }
        {
            auto& n = mixer.net;
            const auto chipOut = n.input(), plain = n.input(), low = n.supply (-14.0);
            const auto e7 = n.node(), a = n.node(), b = n.node(), c = n.node(), base = n.node(), e10 = n.node();
            transistor (n, chipOut, e7, ground);        // Q7
            n.resistor (e7, low, 10.0e3);               // R40
            n.resistor (e7, a, 22.0e3);                 // R41
            n.capacitor (a, ground, 4.7e-9);            // C26
            n.resistor (a, b, 6.8e3);                   // R42
            n.capacitor (b, e10, 1.0e-9);               // C28
            n.resistor (b, c, 15.0e3);                  // R43
            n.capacitor (c, e10, 1.0e-9);               // C29
            n.resistor (c, base, 15.0e3);               // R44
            n.capacitor (base, ground, 470.0e-12);      // C27
            transistor (n, base, e10, ground);          // Q10
            n.resistor (e10, low, 10.0e3);              // R46

            const auto d = n.node(), e = n.node(), f = n.node(), g = n.node(), h = n.node(), r = n.node(), first = n.node(), second = n.node();
            n.capacitor (e10, d, 0.47e-6);              // C30
            n.resistor (d, e, 2.2e3);                   // R48
            n.resistor (e, ground, 100.0e3);            // R50
            n.resistor (e, f, 2.2e3);                   // R90
            effect = n.resistor (f, second, closed);    // Q13
            n.resistor (second, ground, 4.7e3);         // R54
            n.resistor (plain, g, 12.0e3);              // R47
            n.capacitor (g, h, 0.47e-6);                // C31
            n.resistor (h, ground, 1.5e3);              // R49
            n.resistor (h, first, 3.3e3);               // R52
            n.resistor (first, ground, 4.7e3);          // R51
            n.resistor (h, r, 3.3e3);                   // R53
            normal = n.resistor (r, second, open);      // Q11
            jack = n.resistor (first, second, 1.0);     // a plug in the second jack takes the two apart
            n.resistor (first, ground, 1.0e6);          // the input of what comes next
            n.output (first);
            n.output (second);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        stepsPerSecond = sampleRate;
        set (c);
        straight.prepare (sampleRate, 0.0);
        microphone.prepare (sampleRate, 0.0);
        amplifier.prepare (sampleRate, 0.0);
        chipBias = before.prepare (sampleRate, 0.0);
        mixer.prepare (sampleRate, { dsp::circuit::Pair (chipVolts), dsp::circuit::Pair (0.0) });
        reset (c);
    }

    /** Afterwards the oscillators start in the middle. */
    void reset (const Controls& c)
    {
        set (c);
        straight.reset();
        microphone.reset();
        forAll ([] (auto& s) { s.reset(); });
        chip.reset();
        swing = 0.0;
        direction = 1.0;
        nearDiodes = kick;
        behindThem = 0.0;
        controlVolts = 5.0;
        for (int i = 0; i < 4000; ++i)
            chargeControl (1.0e-5);
        ticks = nextTicks = chipSamples();
        untilClock = 0;
    }

    void setControls (const Controls& c)
    {
        const auto otherInput = high != c.high;
        set (c);
        forAll ([] (auto& s) { s.refresh(); });

        if (otherInput)
            high ? microphone.reset() : straight.reset();
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (untilClock-- == 0)
        {
            // The oscillators are slow, so they are calculated less often. The clock moves in a straight line between two of their steps.
            untilClock = clockInterval - 1;
            ticks = nextTicks;
            constexpr int parts = 8;
            const auto seconds = clockInterval / stepsPerSecond / parts;
            for (int i = 0; i < parts; ++i)
            {
                vibrato ? moveSine (seconds) : moveTriangle (seconds);
                chargeControl (seconds);
            }
            nextTicks = chipSamples();
            perStep = (nextTicks - ticks) * (1.0 / clockInterval);
        }

        ticks += perStep;
        const auto plain = amplifier.process (high ? microphone.process (volts) : straight.process (volts));
        const auto filtered = before.process (plain) - Pair (chipBias);
        chipInput = max (chipInput, max (filtered, Pair (0.0) - filtered));
        const auto out = mixer.process ({ chip.process (dsp::circuit::saturate (filtered, 3.2) * Pair (0.51), ticks) + Pair (chipVolts), plain });
        return stereo ? dsp::circuit::crossed (out[0], out[1]) : out[0];
    }

    /** For tests: the clock stands still at this delay in seconds. 0: it moves again. */
    void holdDelay (double seconds)                     { held = seconds; }
    /** For tests: seconds that the chip delays now, and the voltage that sets its clock. */
    double getDelay() const                             { return (chipLength / ticks + calculation) / stepsPerSecond; }
    double getControl() const                           { return controlVolts; }

    /** For the lights: the voltage of the oscillator that runs, and the highest one at the chip since the last call. */
    double getSwing() const                             { return swing; }
    double takePeak()                                   { return std::exchange (chipInput, dsp::circuit::Pair (0.0)).largest(); }

    template <typename Function>
    void forAll (Function&& f)
    {
        if (high)
            f (microphone);
        else
            f (straight);

        f (amplifier);
        f (before);
        f (mixer);
    }

private:
    using Bjt = dsp::circuit::Bjt;

    static void transistor (dsp::circuit::Netlist& n, int base, int emitter, int collector)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        high = c.high;
        vibrato = c.vibrato;
        stereo = c.stereo;
        lowGuitar.set (straight, c.source);
        highGuitar.set (microphone, c.source);
        amplifier.setOhms (levelTop, 50.0e3 * (1.0 - audioTaper (c.level)));
        amplifier.setOhms (levelBottom, 50.0e3 * audioTaper (c.level));
        mixer.setOhms (effect, c.effect ? closed : open);
        mixer.setOhms (normal, c.effect ? open : closed);
        mixer.setOhms (jack, c.stereo ? open : 1.0);

        // Chorus: VR12 takes a share of the square wave (R82, R65), and R57 and C43 turn that into a slope.
        const auto below = parallel (10.0e3 * c.intensity + 1.5e3, 100.0e3);
        slope = rail * below / (100.0e3 + 10.0e3 * (1.0 - c.intensity) + below) / (100.0e3 * 82.0e-9);

        // Vibrato: R77 with VR14 and R89, in front of C34.
        rateOhms = 2.2e3 + parallel (220.0e3, 100.0e3 * audioTaper (1.0 - c.rate));

        // R78 and R79 put the swing onto a voltage. The chorus takes it as it is, the vibrato through VR13 (R63).
        const auto feed = parallel (4.7e3, 8.2e3);
        const auto tap = vibrato ? c.depth : 1.0, under = 50.0e3 * tap + 4.7e3, over = feed + 50.0e3 * (1.0 - tap);
        const auto part = under / (over + under);
        share = part * feed / 4.7e3;
        offset = part * feed / 8.2e3 * 14.0;
        feedOhms = parallel (under, over) + 1.0e3;      // R35
    }

    static double parallel (double a, double b)         { return a * b / (a + b); }

    /** IC4: one half stays at an end of its range until R80 and R81 tip it over, the other half integrates that. */
    void moveTriangle (double seconds)
    {
        constexpr auto turn = rail * 180.0 / 220.0;
        swing += direction * slope * seconds;

        if (std::abs (swing) > turn && swing * direction > 0.0)
        {
            swing = direction * juce::jmax (0.0, 2.0 * turn - std::abs (swing));
            direction = -direction;
        }
    }

    /** One half of IC4 integrates what comes back from its output through two resistors and two capacitors. D06 and D07 keep it
        from growing. */
    void moveSine (double seconds)
    {
        const auto diodes = 2.0 * 2.52e-9 * std::sinh (juce::jlimit (-0.9, 0.9, nearDiodes) / (1.752 * dsp::circuit::thermalVoltage));
        const auto between = (nearDiodes - behindThem) / 3.9e3;                                     // R64
        const auto back = behindThem / 18.0e3;                                                      // R76
        nearDiodes += seconds * ((swing - nearDiodes) / rateOhms - between - diodes) / 10.0e-6;     // C34
        behindThem += seconds * (between - back) / 4.7e-6;                                          // C35
        swing = juce::jlimit (-rail + 1.0, rail - 1.0, swing - seconds * back / 82.0e-9);           // C43
        direction = back > 0.0 ? -1.0 : 1.0;

        if (std::abs (nearDiodes) + std::abs (behindThem) + 0.1 * std::abs (swing) < 0.01)
            nearDiodes = kick;                          // the real one starts by its own noise
    }

    /** C22, which the oscillator and the clock generator both charge. */
    void chargeControl (double seconds)
    {
        const auto push = juce::jmax (0.0, 0.497e-9 * (11.29 - controlVolts) / period());
        controlVolts += seconds * ((offset + share * swing - controlVolts) / feedOhms + push) / 1.0e-6;
        controlVolts = juce::jmax (-0.6, controlVolts);                                             // D05
    }

    /** Of the clock, in seconds. C18 and C19 are charged as far as the control voltage allows, and R28 and R29 empty them. The form
        and the numbers, and the current that all this pushes into C22, come from a simulation of these parts. */
    double period() const                               { return 22.59e-6 * std::log ((controlVolts + 13.52) / 12.0) + 1.09e-6; }

    /** How many samples the chip takes per step. */
    double chipSamples() const
    {
        const auto seconds = held > 0.0 ? held : chipLength * period();
        return chipLength / (seconds * stepsPerSecond - calculation);
    }

    static constexpr double closed = 300.0, open = 1.0e9;           // ohms of the FETs that switch
    static constexpr double bandwidth = 1.0e6;                      // TA7504, a 741
    static constexpr double rail = 13.4;                            // how far a CA1458 gets with 14 V. The notes say 27 V from peak to peak
    static constexpr double chipVolts = -6.0;                       // at the output of the chip
    static constexpr double calculation = 1.5;                      // steps that the calculation of the chip itself takes
    static constexpr double kick = 0.05;
    static constexpr int chipLength = 256, clockInterval = 16;      // two of its 512 stages hold one sample

    static inline const Bjt npn { 2.0e-14, 300.0, 4.0, 100.0 };     // 2SC900

    dsp::circuit::GuitarSource lowGuitar, highGuitar;
    dsp::circuit::Section<2> straight;
    dsp::circuit::Section<5, Bjt> microphone { npn };
    dsp::circuit::Section<3, dsp::circuit::OutputLimit> amplifier { dsp::circuit::OutputLimit (-13.0, 13.0, 1.23) };
    dsp::circuit::Section<4, Bjt> before { npn };
    dsp::circuit::MultiSection<6, 2, 2, Bjt, Bjt> mixer { npn, npn };
    dsp::circuit::BucketBrigade chip { chipLength, 0.034 };         // MN3002, half as many stages as in Coro

    dsp::circuit::Pair chipInput { 0.0 };
    double stepsPerSecond = wantedRate, chipBias = 0.0, held = 0.0;
    double slope = 1.0, rateOhms = 1.0e3, share = 1.0, offset = 0.0, feedOhms = 1.0e3;
    double swing = 0.0, direction = 1.0, nearDiodes = 0.0, behindThem = 0.0, controlVolts = 5.0;
    double ticks = 1.0, nextTicks = 1.0, perStep = 0.0;             // samples of the chip per step
    int levelTop = 0, levelBottom = 0, effect = 0, normal = 0, jack = 0, untilClock = 0;
    bool high = false, vibrato = false, stereo = false;
};
}
