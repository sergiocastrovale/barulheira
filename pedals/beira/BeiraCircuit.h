#pragma once

#include "BeiraMemory.h"
#include "dsp/Glides.h"
#include "dsp/Section.h"

#include <functional>

namespace barulheira
{
/** The circuit of a Korg SDD-3000 digital delay from 1983, part numbers as in its service manual. Volts in, volts out.

    The input stands at -30 dB, for a guitar. The programs are left out, so the knobs work as in manual mode, where the balance is
    set by two real pots. docs/pedals/beira.md tells what comes from where. tests/spice/beira.py holds the same circuit for ngspice.
*/
class BeiraCircuit
{
public:
    using Pair = dsp::circuit::Pair;

    static constexpr bool neverRests = true;            // for the oscillator
    static constexpr double wantedRate = 192000.0;

    enum Waveform { triangle, square, random, envelope };

    struct Controls
    {
        double level, feedback, intensity, frequency, balance;      // knobs 0...1
        double seconds;                             // the delay without modulation
        int low, high;                              // filters: 0 flat, low 125, 250, 500 Hz, high 8, 4, 2 kHz
        int waveform;
        int attenuator;                             // of the output: 0 +4 dB, 1 -10 dB, 2 -20 dB
        bool turnFeedback, turnOutput;              // the two INV buttons
        bool hold;
        bool stereo;                                // the right side hears -MIX
    };

    BeiraCircuit (const BeiraCircuit&) = delete;
    BeiraCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = input.net;
            const auto in = n.input(), a = n.node(), b = n.node(), c = n.node(), d = n.node(), minus = n.node(), out = n.node();
            n.resistor (in, a, 5.6e3);                  // R2
            n.resistor (a, ground, 2.0e6);              // R1
            n.capacitor (a, b, 100.0e-9);               // C1
            n.resistor (b, ground, 560.0e3);            // R3
            const auto buffered = n.copy (b, 1.0);      // IC1-1
            n.capacitor (buffered, c, 4.7e-6);          // C2
            n.resistor (c, ground, 22.0e3);             // R4
            n.resistor (c, d, 3.3e3);                   // R6
            n.capacitor (d, minus, 4.7e-6);             // C3
            n.resistor (minus, out, 100.0e3);           // VR101, turned up. C4 only counts above 150 kHz
            n.idealOpAmp (ground, minus, out);          // IC1-2
            n.output (out);
        }
        {
            auto& n = emphasis.net;
            const auto direct = n.input(), echoes = n.input();
            const auto a = n.node(), b = n.node(), c = n.node(), d = n.node(), minus = n.node(), out = n.node();
            n.resistor (direct, minus, 43.0e3);         // R14
            n.capacitor (direct, a, 1.0e-9);            // C9
            n.resistor (a, minus, 22.0e3);              // R15
            n.resistor (echoes, b, feedbackTrimmer);    // VR1
            n.capacitor (b, c, 4.7e-6);                 // C8
            n.resistor (c, minus, 20.0e3);              // R13
            n.resistor (c, d, 2.2e3);                   // R12
            n.capacitor (d, minus, 3.3e-9);             // C6
            n.resistor (minus, out, 43.0e3);            // R16
            n.capacitor (minus, out, 47.0e-12);         // C10
            n.idealOpAmp (ground, minus, out);          // IC2-1
            n.output (out);
        }
        {
            auto& n = before.net;
            const auto in = n.input();
            const auto half = lowPass (before, in, 13.0e3, 1.5e-9, 1.0e-9);              // R18, R19, C11, C12, IC2-2
            n.output (lowPass (before, half, 13.0e3, 1.0e-9, 680.0e-12));                // R20, R21, C15, C16, IC3-1
        }
        {
            auto& n = steep.net;
            const auto in = n.input(), a = n.node(), b = n.node(), out = n.node();
            const auto half = lowPass (steep, in, 10.0e3, 2.7e-9, 330.0e-12);           // R22, R23, C18, C17, IC3-2
            n.capacitor (lowPass (steep, half, 10.0e3, 6.8e-9, 120.0e-12), a, 10.0e-6); // R24, R25, C20, C19, IC4-1, C21
            n.resistor (a, ground, 10.0e3);             // R26
            n.resistor (a, ground, 47.0e3);             // R27
            n.capacitor (n.copy (a, 1.0), b, 1.0e-6);   // C28 on the board of the converters
            n.resistor (b, out, 1.0e3);                 // R25 there
            n.resistor (out, ground, 34.0e3);           // R26 there
            n.output (out);
        }
        {
            auto& n = after.net;
            const auto in = n.input();
            const auto first = lowPass (after, in, 13.0e3, 1.0e-9, 680.0e-12);          // R84, R85, C33, C34, IC15-1
            const auto second = lowPass (after, first, 10.0e3, 1.0e-9, 680.0e-12);      // R86, R87, C35, C36, IC16-1
            n.output (lowPass (after, second, 8.2e3, 5.6e-9, 220.0e-12));               // R88, R89, C37, C38, IC16-2
        }
        {
            auto& n = filters.net;
            const auto in = n.input(), a = n.node(), top = n.node(), b = n.node(), low1 = n.node(), low2 = n.node(), low3 = n.node();
            const auto minus = n.node(), out = n.node(), rest = n.node(), last = n.node();
            n.capacitor (in, a, 10.0e-6);               // C39
            n.resistor (a, ground, 10.0e3);             // R90
            n.resistor (a, top, 1.2e3);                 // R91
            n.capacitor (top, b, 47.0e-9);              // C42
            n.resistor (b, ground, 510.0);              // R97
            n.capacitor (low1, low2, 100.0e-9);         // C50
            n.resistor (low2, ground, 100.0e3);         // R96
            n.capacitor (low2, low3, 100.0e-9);         // C49
            n.resistor (low3, ground, 100.0e3);         // R95
            n.capacitor (low3, top, 47.0e-9);           // C48
            n.resistor (low1, minus, 13.0e3);           // R94
            n.resistor (minus, out, 16.0e3);            // R92. C43 only counts above 1 MHz
            n.idealOpAmp (ground, minus, out);          // IC15-2
            n.capacitor (out, last, 10.0e-6);           // C44
            n.resistor (last, ground, 47.0e3);          // R62
            n.resistor (rest, ground, 1.0e3);           // R93

            // IC18 and IC17. A low filter that is on has its way around closed, a high one has its capacitor across the amplifier.
            contacts[0] = n.resistor (top, low1, open);
            contacts[1] = n.resistor (top, low2, open);
            contacts[2] = n.resistor (top, low3, open);
            for (int i = 0; i < 3; ++i)
            {
                const auto plate = n.node();
                n.capacitor (minus, plate, std::array { 1.5e-9, 2.7e-9, 5.6e-9 }[(size_t) i]);     // C47, C46, C45
                contacts[(size_t) (3 + i)] = n.resistor (plate, out, open);
                contacts[(size_t) (6 + i)] = n.resistor (plate, rest, open);
            }
            n.output (last);
        }
    }

    /** What the display shows: whole milliseconds, up to 1023. */
    static int milliseconds (double knob)               { return juce::roundToInt (1023.0 * knob); }

    /** Cycles per second. From the service manual, the taper from its parts list. */
    static double oscillatorHertz (double knob)         { return 0.1 + 15.9 * dsp::circuit::audioTaper (knob); }

    void prepare (double sampleRate, const Controls& c)
    {
        stepsPerSecond = sampleRate;
        switches.prepare (sampleRate);
        routes.prepare (sampleRate);
        aim (c);
        switches.jump();
        routes.jump();
        closeContacts();
        trimFilters();
        forAll ([sampleRate] (auto& s) { s.prepare (sampleRate, 0.0); });
        emphasis.prepare (sampleRate, { Pair (0.0), Pair (0.0) });
        reset (c);
    }

    void reset (const Controls& c)
    {
        aim (c);
        switches.jump();
        routes.jump();
        closeContacts();
        forAll ([] (auto& s) { s.refresh(); s.reset(); });
        emphasis.reset();
        memory.reset (samples (c), c.hold);
        played = Pair (0.0);
        phase = follower = loudest = 0.0;
        wander = target = 0.0;
        dice = juce::Random (1);
    }

    void setControls (const Controls& c)                { aim (c); }

    /** How close the loudest moment since the last call came to the limit of the converters. */
    double takeLevel()                                  { return std::exchange (loudest, 0.0); }

    /** For the lamp of the oscillator. */
    bool swingsUp() const                               { return phase < 0.5; }

    Pair process (Pair volts)
    {
        if (switches.process())
        {
            closeContacts();
            filters.refresh();
        }
        routes.process();

        const auto amplified = clip (input.process (volts) * Pair (knobs.level), supply);
        const auto echoes = filters.process (after.process (played));

        // Emphasis also turns the signal around, and so do the filters behind the memory.
        const auto toMemory = clip (emphasis.process ({ amplified, echoes * Pair (knobs.feedback * routes[turnedFeedback]) })[0], supply);
        loudest = juce::jmax (loudest, abs (toMemory).largest() / converterLimit);
        const auto filtered = clip (steep.process (before.process (toMemory)), converterLimit);
        played = memory.process (filtered, nextTicks (amplified)) * Pair (conversion);

        const auto direct = clip (amplified, switchLimit) * Pair (directGain);
        const auto effect = echoes * Pair (effectGain * routes[turnedOutput]) * Pair::load (std::array { 1.0, routes[turnedRight] }.data());
        return clip (direct + effect, supply) * Pair (-routes[outputGain]);
    }

    /** The sections with one input. */
    template <typename Function>
    void forAll (Function&& f)                          { f (input); f (before); f (steep); f (after); f (filters); }

private:
    /** Sallen and Key's filter with an amplifier of gain 1. Returns its output. */
    template <typename Section>
    int lowPass (Section& section, int in, double ohms, double farads1, double farads2)
    {
        auto& n = section.net;
        const auto a = n.node(), b = n.node(), out = n.copy (b, 1.0);
        n.resistor (in, a, ohms);
        n.resistor (a, b, ohms);
        const std::array parts { n.capacitor (a, out, farads1), n.capacitor (b, dsp::circuit::Netlist::ground, farads2) };
        trims.push_back ([&section, parts, farads1, farads2] (double factor)
        {
            section.setFarads (parts[0], factor * farads1);
            section.setFarads (parts[1], factor * farads2);
        });
        return out;
    }

    /** Calculated in steps, high tones come out a little too low. These filters are so steep that it would count, so their
        capacitors make up for it at 16 kHz. */
    void trimFilters()
    {
        const auto half = juce::MathConstants<double>::pi * 16000.0 / stepsPerSecond;
        for (const auto& trim : trims)
            trim (half / std::tan (half));
    }

    /** An amplifier that has reached the end of its supply: a clean middle and short bends. */
    static Pair clip (Pair x, double limit)
    {
        const auto r = x * Pair (1.0 / limit), r2 = r * r, r4 = r2 * r2;
        return x / sqrt (sqrt (sqrt (Pair (1.0) + r4 * r4)));
    }

    static int samples (const Controls& c)              { return juce::jlimit (1, BeiraMemory::longest, juce::roundToInt (BeiraMemory::hertz * c.seconds)); }

    void aim (const Controls& c)
    {
        knobs = c;
        memory.set (samples (c), c.hold);
        cyclesPerStep = oscillatorHertz (c.frequency) / stepsPerSecond;

        // VR1-3 with R111, and behind it R99 and the three mixers R112, R114 and R116. Then R112 against R119.
        const auto direct = 1.0 - c.balance, behind = 5.6e3 + 62.0e3 / 3.0, bottom = 20.0e3 * direct, loaded = bottom * behind / (bottom + behind);
        directGain = loaded / (loaded + 4.3e3 + 20.0e3 * c.balance) * (62.0e3 / 3.0 / behind) * 360.0 / 62.0;
        effectGain = c.balance * 20.0 / 21.2 * 360.0 / 91.0;            // VR1-2 with R110, R113 against R119

        std::array<double, 9> closed;
        closed.fill (1.0 / open);
        if (c.low < 3)
            closed[(size_t) c.low] = 1.0 / contact;
        for (int i = 0; i < 3; ++i)
            closed[(size_t) ((c.high == i + 1 ? 3 : 6) + i)] = 1.0 / contact;
        switches.aim (closed);

        // R123 and the divider R133, R132, R131
        constexpr std::array dividers { 7670.0 / 7890.0, 1470.0 / 7890.0, 470.0 / 7890.0 };
        routes.aim ({ c.turnFeedback ? -1.0 : 1.0, c.turnOutput ? -1.0 : 1.0, c.stereo ? (c.turnOutput ? 1.0 : -1.0) : 1.0, dividers[(size_t) c.attenuator] });
    }

    void closeContacts()
    {
        for (size_t i = 0; i < contacts.size(); ++i)
            filters.setOhms (contacts[i], 1.0 / switches[i]);
    }

    /** Samples that the memory takes in this step. */
    double nextTicks (Pair amplified)
    {
        phase += cyclesPerStep;
        if (phase >= 1.0)
        {
            phase -= 1.0;
            target = 2.0 * dice.nextDouble() - 1.0;
        }

        wander += (target - wander) / (0.34 * stepsPerSecond);          // R167, R208 and C65
        const auto level = juce::jmin (13.5, 10.0 * abs (amplified).largest());     // IC22 with R148 and R210
        follower += (level - follower) / ((level > follower ? 0.002 : 2.2) * stepsPerSecond);   // C62: filled by what IC22 can deliver, emptied by R148

        auto wave = 0.0;
        switch (knobs.waveform)
        {
            case triangle:  wave = std::abs (4.0 * phase - 2.0) - 1.0; break;
            case square:    wave = phase < 0.5 ? 1.0 : -1.0; break;
            case random:    wave = wander; break;
            default:        wave = 1.0 - 2.0 * juce::jmin (1.0, follower / 5.3); break;     // full at the level of the service manual
        }

        // The circuit that bends the triangle makes the delay follow it, and not the clock.
        return BeiraMemory::hertz / ((1.0 + knobs.intensity * (middle + swing * wave)) * stepsPerSecond);
    }

    // At full intensity the clock goes from 78 to 40 kHz, and rests at 64: service manual, "MOD Sampling Frequency".
    static constexpr double shortestTurn = 64.0 / 78.0, longestTurn = 64.0 / 40.0;
    static constexpr double middle = 0.5 * (longestTurn + shortestTurn) - 1.0, swing = 0.5 * (longestTurn - shortestTurn);

    static constexpr double supply = 13.5;              // what the amplifiers reach with 15 V
    static constexpr double switchLimit = 8.9;          // D5 and D6, at the 8.2 V that feed the CMOS switches
    static constexpr double converterLimit = supply / (1.0 + 2.7 / 1.5);        // IC4-2 with R28 and R29 in front of the converter
    // R9 to R14 and R40, R41 share out the range between the converters and the switched dividers.
    static constexpr double conversion = (1.0 + 2.7 / 1.5) * (1.0 + 2.0 / 6.2) / 4.01;
    static constexpr double feedbackTrimmer = 11.5e3;   // set as the service manual says: with both filters at their narrowest it just oscillates at 10
    static constexpr double open = 1.0e10, contact = 100.0;

    enum Route { turnedFeedback, turnedOutput, turnedRight, outputGain };

    dsp::circuit::Section<3> input;
    dsp::circuit::MultiSection<4, 2, 1> emphasis;
    dsp::circuit::Section<4> before;
    dsp::circuit::Section<6> steep, after;
    dsp::circuit::Section<9> filters;
    BeiraMemory memory;

    std::vector<std::function<void (double)>> trims;
    std::array<int, 9> contacts {};
    dsp::circuit::Glides<9, true> switches;
    dsp::circuit::Glides<4, true> routes;

    Controls knobs {};
    Pair played { 0.0 };
    double stepsPerSecond = 192000.0, directGain = 1.0, effectGain = 1.0;
    double cyclesPerStep = 0.0, phase = 0.0, target = 0.0, wander = 0.0, follower = 0.0, loudest = 0.0;
    juce::Random dice { 1 };
};
}
