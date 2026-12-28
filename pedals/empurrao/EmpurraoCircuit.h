#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Colorsound Power Boost of about 1970, 18 volts, part numbers as in Aion's drawing.

    Two transistors with feedback around both, whose Volume pot takes the feedback away. Then a third one inside a tone control
    after Baxandall. Everything hangs together, so it is solved at once, with the guitar in front of it, see GuitarSource.
    Volts in, volts out. tests/spice/empurrao.py holds the same circuit for ngspice.
*/
class EmpurraoCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;

    static constexpr double wantedRate = 192000.0;      // the section divides the steps where edges are steep

    struct Controls { double volume, treble, bass; Source source; };       // knobs 0...1

    EmpurraoCircuit()
    {
        constexpr auto ground = dsp::circuit::Netlist::ground;
        auto& n = section.net;
        const auto in = n.input(), vcc = n.supply (18.0), plug = guitar.add (n, in);
        const auto base1 = n.node(), emitter1 = n.node(), base2 = n.node(), collector2 = n.node(), emitter2 = n.node(), foot2 = n.node(), leg = n.node();
        n.capacitor (plug, base1, 220.0e-9);                // C1
        n.resistor (base1, foot2, 150.0e3);                 // R2
        n.resistor (vcc, base2, 120.0e3);                   // R1
        n.resistor (emitter1, ground, 4.7e3);               // R3
        n.resistor (emitter1, collector2, 12.0e3);          // R7
        n.capacitor (emitter1, leg, 22.0e-6);               // C2
        volume = n.resistor (leg, ground, 5.0e3);
        n.capacitor (base2, collector2, 220.0e-12);         // C3
        n.resistor (vcc, collector2, 1.8e3);                // R4
        n.resistor (emitter2, foot2, 470.0);                // R5
        n.resistor (foot2, ground, 1.2e3);                  // R6
        n.capacitor (foot2, ground, 22.0e-6);               // C5

        const auto front = n.node(), bassFront = n.node(), bassWiper = n.node(), bassBack = n.node(), back = n.node();
        const auto trebleFront = n.node(), trebleWiper = n.node(), trebleBack = n.node(), middle = n.node();
        n.capacitor (collector2, front, 10.0e-6);           // C4
        n.resistor (front, bassFront, 4.7e3);               // R8
        bassTop = n.resistor (bassFront, bassWiper, 50.0e3);
        bassBottom = n.resistor (bassWiper, bassBack, 50.0e3);
        n.capacitor (bassFront, bassBack, 100.0e-9);        // C6
        n.resistor (bassBack, back, 4.7e3);                 // R9
        n.capacitor (front, trebleFront, 10.0e-9);          // C7
        trebleTop = n.resistor (trebleFront, trebleWiper, 50.0e3);
        trebleBottom = n.resistor (trebleWiper, trebleBack, 50.0e3);
        n.capacitor (trebleBack, back, 10.0e-9);            // C8
        n.resistor (bassWiper, middle, 39.0e3);             // R10
        n.resistor (trebleWiper, middle, 5.6e3);            // R11

        const auto base3 = n.node(), collector3 = n.node(), emitter3 = n.node(), out = n.node();
        n.capacitor (middle, base3, 100.0e-9);              // C9
        n.resistor (vcc, base3, 180.0e3);                   // R12
        n.resistor (base3, ground, 33.0e3);                 // R13
        n.resistor (vcc, collector3, 3.9e3);                // R14
        n.resistor (emitter3, ground, 1.0e3);               // R15
        n.capacitor (emitter3, ground, 10.0e-6);            // C12
        n.capacitor (collector3, back, 22.0e-6);            // C10
        n.capacitor (collector3, out, 220.0e-9);            // C13
        n.resistor (out, ground, 1.0e6);                    // the input of what comes next

        transistor (n, base1, base2, emitter1);
        transistor (n, base2, collector2, emitter2);
        transistor (n, base3, collector3, emitter3);
        n.output (out);
    }

    void prepare (double rate, const Controls& c)           { set (c); section.prepare (rate, 0.0); }
    void reset (const Controls& c)                          { set (c); section.reset(); }
    void setControls (const Controls& c)                    { set (c); section.refresh(); }
    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return section.process (volts); }

    template <typename Function>
    void forAll (Function&& f)                              { f (section); }

private:
    using Bjt = dsp::circuit::Bjt;

    static void transistor (dsp::circuit::Netlist& n, int base, int collector, int emitter)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    void set (const Controls& c)
    {
        guitar.set (section, c.source);
        section.setOhms (volume, 10.0e3 * (1.0 - c.volume));
        section.setOhms (bassTop, 100.0e3 * (1.0 - c.bass));
        section.setOhms (bassBottom, 100.0e3 * c.bass);
        section.setOhms (trebleTop, 100.0e3 * (1.0 - c.treble));
        section.setOhms (trebleBottom, 100.0e3 * c.treble);
    }

    /** BC184L, group C: 450 is inside its range. The rest as for the BC109, which is the same chip in metal. */
    static inline const Bjt bc184 { 5.0e-14, 450.0, 5.0, 80.0 };

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::FineSection<14, Bjt, Bjt, Bjt> section { bc184, bc184, bc184 };
    int volume = 0, trebleTop = 0, trebleBottom = 0, bassTop = 0, bassBottom = 0;
};
}
