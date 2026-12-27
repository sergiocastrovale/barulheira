#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of the Fender Fuzz-Wah. Volts in, volts out.

    Fuzz: one transistor that gives the signal twice, once for an op amp with 60 dB of gain and two diodes behind it, once clean,
    and a pot that blends the two. Wah: an op amp with three capacitors and the pot of the treadle in its feedback, and no coil.
    With the wah off, the second half of that pot is a volume control. Part numbers are those of the factory drawing.
    tests/spice/catavento.py holds the same circuit for ngspice.
*/
class CataventoCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;

    struct Controls { double fuzzLevel, wahLevel, blend, pedal; bool fuzz, wah; Source source; };       // knobs 0...1. pedal: 0 = heel down

    CataventoCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = distorted.section.net;
            const auto plug = distorted.guitar.add (n, n.input()), vcc = n.supply (9.0), half = n.supply (4.5);
            const auto base = n.node(), collector = n.node(), emitter = n.node(), minus = n.node(), slow = n.node(), copy = n.node(), out = n.node();
            n.capacitor (plug, base, 100.0e-9);         // C3
            n.resistor (vcc, base, 220.0e3);            // R4
            n.resistor (base, ground, 100.0e3);         // R5
            n.port (base, emitter, base, emitter);      // Q1
            n.port (base, collector, collector, emitter);
            n.resistor (vcc, collector, 10.0e3);        // R7
            n.resistor (emitter, ground, 10.0e3);       // R8
            n.capacitor (collector, minus, 100.0e-9);   // C6
            n.resistor (half, minus, 10.0e3);           // R11

            // A1, the half with pins 5, 6 and 7. No current flows through R10.
            n.port (half, minus, ground, slow);
            n.capacitor (slow, ground, inside);
            n.resistor (slow, ground, 2.0e5 / (juce::MathConstants<double>::twoPi * bandwidth * inside));
            n.port (slow, ground);
            n.idealOpAmp (slow, copy, copy);
            n.resistor (copy, out, 100.0);

            const auto middle = n.node(), a = n.node(), clipped = n.node(), level = n.node(), line = n.node(), clean = n.node();
            n.resistor (minus, middle, 100.0e3);        // R13
            n.capacitor (middle, ground, 25.0e-6);      // C9
            n.resistor (middle, out, 100.0e3);          // R16
            n.resistor (minus, out, 10.0e6);            // R15
            n.capacitor (minus, out, 22.0e-12);         // C10
            n.resistor (out, a, 56.0e3);                // R18
            n.capacitor (a, clipped, 10.0e-6);          // C15
            n.port (clipped, ground);                   // CR1, CR2
            fuzzTop = n.resistor (clipped, level, 500.0e3);
            fuzzBottom = n.resistor (level, ground, 500.0e3);
            n.capacitor (emitter, clean, 100.0e-9);     // C7
            toFuzz = n.resistor (level, line, 500.0e3);
            toClean = n.resistor (line, clean, 500.0e3);
            distorted.load (n, line);
        }
        {
            auto& n = straight.section.net;
            straight.load (n, straight.guitar.add (n, n.input()));
        }
        {
            auto& n = filter.net;
            const auto line = n.input(), half = n.supply (4.5);
            const auto a = n.node(), plus = n.node(), minus = n.node(), out = n.node(), x = n.node(), y = n.node(), z = n.node(), top = n.node(), wiper = n.node();
            n.capacitor (line, a, 22.0e-9);             // C1
            n.resistor (a, plus, 820.0e3);              // R1
            n.resistor (plus, half, 120.0e3);           // R6
            n.opAmp (plus, minus, out, bandwidth);      // A1, the half with pins 1, 2 and 3
            n.resistor (half, minus, 100.0e3);          // R9
            n.resistor (minus, out, 120.0e3);           // R14
            n.capacitor (minus, out, 220.0e-12);        // C8
            n.capacitor (minus, x, 22.0e-9);            // C11
            n.capacitor (x, y, 22.0e-9);                // C12
            n.capacitor (y, out, 22.0e-9);              // C13
            n.resistor (x, z, 10.0e3);                  // R17
            near = n.resistor (z, ground, 5.0e3);       // R19
            far = n.resistor (y, ground, 5.0e3);
            n.capacitor (out, top, 1.0e-6);             // C14
            wahTop = n.resistor (top, wiper, 500.0e3);  // R20
            wahBottom = n.resistor (wiper, ground, 500.0e3);
            n.resistor (wiper, ground, next);
            n.output (wiper);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        distorted.section.prepare (rate, 0.0);
        straight.section.prepare (rate, 0.0);
        filter.prepare (rate, 0.0);
    }

    void reset (const Controls& c)
    {
        set (c);
        distorted.section.reset();
        straight.section.reset();
        filter.reset();
    }

    void setControls (const Controls& c)
    {
        const auto fuzzCame = c.fuzz && ! fuzz, wentStraight = fuzz && ! c.fuzz, wahCame = c.wah && ! wah;
        set (c);

        const auto update = [] (auto& s, bool fresh) { fresh ? s.reset() : s.refresh(); };
        if (fuzz)
            update (distorted.section, fuzzCame);
        else
            update (straight.section, wentStraight);

        if (wah)
            update (filter, wahCame);
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto line = fuzz ? distorted.section.process (volts) : straight.section.process (volts);
        return wah ? filter.process (line) : line * dsp::circuit::Pair (volume);
    }

    template <typename Function>
    void forAll (Function&& f)
    {
        if (fuzz)
            f (distorted.section);
        else
            f (straight.section);

        if (wah)
            f (filter);
    }

private:
    /** What stands before the switch of the wah: the guitar, with or without the fuzz. It drives the volume pot, and the wah if that is on. */
    template <typename Section>
    struct Front
    {
        void load (dsp::circuit::Netlist& n, int line)
        {
            ohms = n.resistor (line, dsp::circuit::Netlist::ground, 1.0e6);
            n.output (line);
        }

        dsp::circuit::GuitarSource guitar;
        Section section;
        int ohms = 0;
    };

    void set (const Controls& c)
    {
        using dsp::circuit::audioTaper;
        const auto turn = travel * c.pedal, below = turn > 0.0 ? 1.0 / (1.0 / (1.0e6 * turn) + 1.0 / next) : 0.0, above = 1.0e6 * (1.0 - turn);
        volume = below / (above + below);
        fuzz = c.fuzz;
        wah = c.wah;

        const auto load = wah ? 1.0 / (1.0 / 1.0e6 + 1.0 / 940.0e3) : above + below;        // R12, and R1 with R6
        const auto setFront = [&] (auto& front)
        {
            front.guitar.set (front.section, c.source);
            front.section.setOhms (front.ohms, load);
        };
        setFront (distorted);
        setFront (straight);

        distorted.section.setOhms (fuzzTop, 1.0e6 * (1.0 - audioTaper (c.fuzzLevel)));
        distorted.section.setOhms (fuzzBottom, 1.0e6 * audioTaper (c.fuzzLevel));
        distorted.section.setOhms (toFuzz, 1.0e6 * (1.0 - c.blend));
        distorted.section.setOhms (toClean, 1.0e6 * c.blend);
        filter.setOhms (near, 10.0e3 * turn);
        filter.setOhms (far, 10.0e3 * (1.0 - turn));
        filter.setOhms (wahTop, 1.0e6 * (1.0 - audioTaper (c.wahLevel)));
        filter.setOhms (wahBottom, 1.0e6 * audioTaper (c.wahLevel));
    }

    static constexpr double next = 1.0e6;               // the input of what comes next
    static constexpr double travel = 0.98;              // of the pots, with the toe down
    static constexpr double bandwidth = 1.0e6, speed = 0.5e6, inside = 100.0e-12;       // CA3458: Hz, volts per second. Only the ratio to the capacitor counts
    static constexpr double room = 1.0, bend = 0.63;    // volts that stay between the output and the supply, and what the clamping diodes need

    using Bjt = dsp::circuit::Bjt;
    using DiodePair = dsp::circuit::DiodePair;

    using FuzzSection = dsp::circuit::Section<9, Bjt, dsp::circuit::SlewLimit, dsp::circuit::Rails, DiodePair>;
    Front<FuzzSection> distorted { {}, FuzzSection ({ 1.0e-14, 400.0, 4.0, 80.0 }, { bandwidth, speed, speed, inside }, { room + bend, 9.0 - room - bend }, { DiodePair::silicon, 1, 1 }) };
    Front<dsp::circuit::Section<2>> straight {};
    dsp::circuit::Section<7, dsp::circuit::OutputLimit> filter { dsp::circuit::OutputLimit (0.0, 9.0, room + bend) };

    int fuzzTop = 0, fuzzBottom = 0, toFuzz = 0, toClean = 0, near = 0, far = 0, wahTop = 0, wahBottom = 0;
    double volume = 1.0;
    bool fuzz = false, wah = false;
};
}
