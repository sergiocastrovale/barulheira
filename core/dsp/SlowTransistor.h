#pragma once

#include "Section.h"

namespace barulheira::dsp::circuit
{
/** A transistor with the charge it stores. In audio circuits only germanium ones are slow enough for that to be heard:
    a few hundred picofarads between collector and base, times the gain, take the highs away. */
struct SlowTransistor
{
    double saturation, gain, reverseGain, earlyVolts;
    double forwardSeconds, reverseSeconds;                      // how long the current stays in the base, in normal use and upside down
    double emitterFarads, collectorFarads, collectorVolts;      // of the junctions. The last two: at zero volts, and the built-in voltage

    /** What belongs to the ports that add() makes, in this order. */
    Bjt bjt() const                     { return { saturation, gain, reverseGain, earlyVolts }; }
    JunctionCharge charge() const       { return { collectorFarads, collectorVolts, reverseSeconds, saturation }; }

    /** Draws it as an NPN. A PNP is the same with every voltage of the circuit upside down. Takes three ports, and four memories. */
    void add (Netlist& n, int base, int collector, int emitter) const
    {
        constexpr auto ground = Netlist::ground;
        constexpr auto henries = 1.0e-3;

        const auto port = (int) n.numPorts();
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);

        const auto x = n.node();
        n.port (base, collector, ground, x);
        n.inductor (x, ground, henries);
        n.steer (x, ground, base, collector, 1.0 / (henries * JunctionCharge::perCoulomb));

        // The current from emitter to collector, put together from those of base and collector.
        const auto y = n.node();
        const auto share = 1.0 / (1.0 + (reverseGain + 1.0) / gain);
        n.echo (port, ground, y, share * (reverseGain + 1.0));
        n.echo (port + 1, ground, y, share);
        n.inductor (y, ground, henries);
        n.steer (y, ground, base, emitter, forwardSeconds / henries);
        n.capacitor (base, emitter, emitterFarads);
    }
};
}
