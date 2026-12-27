#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of the Boss DS-2 Turbo Distortion. Volts in, volts out.

    A transistor booster behind two germanium diodes, an amplifier of single transistors with diodes in its feedback, two silicon
    diodes to ground, a tone control around one more transistor, and a notch. TURBO I takes the booster as it is, and has the
    notch. TURBO II sends it through a filter that leaves a hump in the mids, opens the feedback diodes, and has no notch.
    Part numbers are those of the factory drawing. tests/spice/labareda.py holds the same circuit for ngspice.
*/
class LabaredaCircuit
{
public:
    static constexpr bool neverRests = true;            // parts of it go on settling for longer than that

    enum Turbo { one, two };
    struct Controls { double level, tone, dist; Turbo turbo; };     // knobs 0...1

    LabaredaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = booster.net;
            const auto in = n.input(), vcc = n.supply (supply), half = n.supply (0.5 * supply);
            const auto a = n.node(), gate = n.node(), source = n.node(), b = n.node(), c = n.node(), d = n.node(), clipped = n.node();
            n.resistor (in, a, 10.0e3);                 // R13
            n.capacitor (a, gate, 47.0e-9);             // C12
            n.resistor (gate, half, 1.0e6);             // R16
            n.port (gate, source, vcc, source);         // Q6
            n.resistor (source, ground, 4.7e3);         // R17
            n.capacitor (source, b, 1.0e-6);            // C15
            n.resistor (b, half, 100.0e3);              // R18
            n.resistor (b, c, closed);                  // Q21
            n.resistor (c, half, 100.0e3);              // R60
            n.capacitor (c, d, 1.0e-6);                 // C38
            n.resistor (d, clipped, 4.7e3);             // R62
            n.port (clipped, ground);                   // D14, D15

            const auto base = n.node(), collector = n.node(), emitter = n.node(), leg = n.node();
            n.capacitor (clipped, base, 47.0e-9);       // C40
            n.resistor (base, half, 100.0e3);           // R63
            n.port (base, emitter, base, emitter);      // Q22
            n.port (base, collector, collector, emitter);
            n.resistor (vcc, collector, 2.2e3);         // R65
            n.resistor (emitter, ground, 1.5e3);        // R66
            n.resistor (emitter, leg, 220.0);           // R67
            n.capacitor (leg, ground, 10.0e-6);         // C42

            // TURBO II: a little of everything above 7 kHz, and a resonant filter at 1 kHz.
            const auto high = n.node(), mix = n.node(), e = n.node(), base2 = n.node(), emitter2 = n.node(), low = n.node(), out = n.node();
            n.capacitor (collector, high, 2.2e-9);      // C41
            n.resistor (high, mix, 10.0e3);             // R64
            n.resistor (collector, e, 22.0e3);          // R69
            n.capacitor (e, emitter2, 47.0e-9);         // C43
            n.resistor (e, base2, 22.0e3);              // R70
            n.capacitor (base2, ground, 1.0e-9);        // C44
            follower (n, 4, base2, emitter2, vcc);      // Q23
            n.resistor (emitter2, ground, 4.7e3);       // R72
            n.capacitor (emitter2, low, 22.0e-9);       // C45
            n.resistor (low, half, 100.0e3);            // R71
            n.resistor (low, mix, 10.0e3);              // R68
            throughFilter = n.resistor (mix, out, open);        // Q15

            // TURBO I: straight on.
            const auto straight = n.node();
            n.capacitor (collector, straight, 47.0e-9); // C39
            n.resistor (straight, half, 100.0e3);       // R61
            past = n.resistor (straight, out, closed);  // Q14
            n.resistor (out, half, 100.0e3);            // R49
            n.output (out);
        }
        {
            auto& n = amplifier.net;
            const auto plus = n.input(), vcc = n.supply (supply);
            const auto drain = n.node(), source = n.node(), minus = n.node(), collector = n.node(), out = n.node();
            n.port (plus, source, drain, source);       // Q16
            n.port (minus, source, vcc, source);        // Q19
            n.resistor (source, ground, 4.7e3);         // R53
            n.resistor (vcc, drain, 2.2e3);             // R50
            n.port (vcc, drain, vcc, drain);            // Q17
            n.port (collector, drain, vcc, collector);
            n.capacitor (drain, collector, 1.0e-9);     // C31
            n.resistor (collector, ground, 2.2e3);      // R51
            follower (n, 4, collector, out, vcc);       // Q18
            n.resistor (out, ground, 4.7e3);            // R52

            const auto leg = n.node(), x = n.node(), y = n.node(), z = n.node();
            n.capacitor (minus, out, 100.0e-12);        // C32
            n.resistor (minus, leg, 1.0e3);             // R54
            n.capacitor (leg, ground, 220.0e-9);        // C33
            n.port (minus, x);                          // D8, D9
            n.capacitor (x, y, 2.2e-9);                 // C34
            n.resistor (y, out, 1.0e6);                 // R56
            diodesOn = n.resistor (y, out, closed);     // Q20
            n.resistor (minus, z, 1.0e3);               // R55
            dist = n.resistor (z, out, 125.0e3);        // VR1

            // What Q18 has to drive. The next section has it again.
            const auto load = n.node(), clipped = n.node();
            n.capacitor (out, load, 10.0e-6);
            n.resistor (load, clipped, 4.7e3);
            n.port (clipped, ground);
            n.resistor (clipped, ground, 12.0e3);
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), vcc = n.supply (supply), half = n.supply (0.5 * supply);
            const auto a = n.node(), clipped = n.node(), top = n.node(), w = n.node(), high = n.node(), wiper = n.node(), low = n.node();
            const auto base = n.node(), collector = n.node(), emitter = n.node();
            n.capacitor (in, a, 10.0e-6);               // C35
            n.resistor (a, clipped, 4.7e3);             // R57
            n.port (clipped, ground);                   // D11, D12
            n.capacitor (clipped, top, 10.0e-6);        // C36
            n.resistor (top, w, 15.0e3);                // R58
            n.resistor (top, high, 1.0e3);              // R59
            toneHigh = n.resistor (high, wiper, 50.0e3);
            toneLow = n.resistor (wiper, low, 50.0e3);
            n.capacitor (wiper, w, 6.8e-9);             // C37
            n.resistor (low, collector, 4.7e3);         // R45
            n.resistor (w, collector, 33.0e3);          // R46
            n.capacitor (w, base, 10.0e-6);             // C30
            n.resistor (vcc, base, 150.0e3);            // R48
            n.resistor (base, ground, 150.0e3);         // R35
            n.capacitor (base, collector, 470.0e-12);   // C29
            n.port (base, emitter, base, emitter);      // Q13
            n.port (base, collector, collector, emitter);
            n.resistor (vcc, collector, 4.7e3);         // R47
            n.resistor (emitter, ground, 4.7e3);        // R34
            n.capacitor (emitter, ground, 10.0e-6);     // C22

            const auto middle = n.node(), foot = n.node(), base2 = n.node(), emitter2 = n.node(), b = n.node(), c = n.node(), d = n.node(), level = n.node(), out = n.node();
            n.resistor (collector, middle, 22.0e3);     // R33
            n.resistor (middle, base2, 22.0e3);         // R44
            n.capacitor (collector, base2, 4.7e-9);     // C28
            n.resistor (middle, foot, 1.0e6);           // R32
            notch = n.resistor (middle, foot, closed);  // Q10
            n.capacitor (foot, ground, 10.0e-9);        // C21
            follower (n, 3, base2, emitter2, vcc);      // Q12
            n.resistor (emitter2, ground, 4.7e3);       // R43
            n.resistor (emitter2, b, 10.0e3);           // R42
            n.capacitor (b, ground, 1.0e-9);            // C26
            n.resistor (b, c, 10.0e3);                  // R41
            n.capacitor (c, ground, 6.8e-9);            // C25
            n.capacitor (b, d, 10.0e-6);                // C27
            levelTop = n.resistor (d, level, 25.0e3);
            levelBottom = n.resistor (level, ground, 25.0e3);
            n.capacitor (level, out, 1.0e-6);           // C9
            n.resistor (out, half, 100.0e3);            // R11
            n.resistor (out, half, 50.0e3);             // the next section
            n.output (out);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), vcc = n.supply (supply), half = n.supply (0.5 * supply);
            const auto a = n.node(), base = n.node(), emitter = n.node(), b = n.node(), out = n.node();
            n.resistor (in, a, closed);                 // Q4
            n.resistor (a, half, 100.0e3);              // R36
            n.capacitor (a, base, 1.0e-6);              // C23
            n.resistor (base, half, 100.0e3);           // R37
            follower (n, 0, base, emitter, vcc);        // Q11
            n.resistor (emitter, ground, 4.7e3);        // R38
            n.capacitor (emitter, b, 1.0e-6);           // C24
            n.resistor (b, ground, 100.0e3);            // R39
            n.resistor (b, out, 1.0e3);                 // R40
            n.resistor (out, ground, 1.0e6);            // the input of what comes next
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); forAll ([rate, rest = 0.0] (auto& s) mutable { rest = s.prepare (rate, rest); }); }
    void reset (const Controls& c)                      { set (c); forAll ([] (auto& s) { s.reset(); }); }
    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return output.process (tone.process (amplifier.process (booster.process (volts)))); }

    template <typename Function>
    void forAll (Function&& f)                          { f (booster); f (amplifier); f (tone); f (output); }

private:
    using Bjt = dsp::circuit::Bjt;
    using Diode = dsp::circuit::Diode;
    using DiodePair = dsp::circuit::DiodePair;
    using Jfet = dsp::circuit::Jfet;

    /** A transistor whose emitter follows its base and that never saturates. port: how many ports come before it. */
    static void follower (dsp::circuit::Netlist& n, int port, int base, int emitter, int vcc)
    {
        n.port (base, emitter, vcc, emitter);
        n.echo (port, base, emitter, 1.0 / gain);
    }

    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        const auto first = c.turbo == one ? closed : open, second = c.turbo == two ? closed : open;
        booster.setOhms (past, first);
        booster.setOhms (throughFilter, second);
        amplifier.setOhms (diodesOn, first);
        amplifier.setOhms (dist, 250.0e3 * audioTaper (c.dist));
        tone.setOhms (notch, first);
        tone.setOhms (toneHigh, 100.0e3 * (1.0 - sTaper (c.tone)));
        tone.setOhms (toneLow, 100.0e3 * sTaper (c.tone));
        tone.setOhms (levelTop, 50.0e3 * (1.0 - audioTaper (c.level)));
        tone.setOhms (levelBottom, 50.0e3 * audioTaper (c.level));
    }

    static constexpr double supply = 8.0, gain = 300.0;
    static constexpr double closed = 300.0, open = 1.0e9;                   // ohms of a 2SK118-Y

    // 2SK184-GR: 4.1 mA at 0 V, inside the 2.6 to 6.5 mA of its data sheet, and 15 mS. The others are ordinary small transistors with a gain of 300.
    static constexpr Jfet fet { 0.0136, -0.55 };
    static inline const Bjt npn { 2.0e-14, gain, 4.0, 100.0 }, pnp { 2.0e-14, gain, 4.0, 100.0 };
    static constexpr DiodePair::Type transistor { 2.0e-14, 1.0 };           // of a follower: from base to emitter

    dsp::circuit::Section<10, Jfet, DiodePair, Bjt, Diode> booster { fet, { DiodePair::germanium, 1, 1 }, npn, transistor };
    dsp::circuit::Section<5, Jfet, Jfet, Bjt, Diode, DiodePair, DiodePair> amplifier { fet, fet, pnp, transistor, { DiodePair::silicon, 1, 1 }, { DiodePair::silicon, 1, 1 } };
    dsp::circuit::Section<12, DiodePair, Bjt, Diode> tone { { DiodePair::silicon, 1, 1 }, npn, transistor };
    dsp::circuit::Section<2, Diode> output { transistor };

    int past = 0, throughFilter = 0, diodesOn = 0, dist = 0, notch = 0, toneHigh = 0, toneLow = 0, levelTop = 0, levelBottom = 0;
};
}
