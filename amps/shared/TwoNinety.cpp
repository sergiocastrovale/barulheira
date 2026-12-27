#include "TwoNinety.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double opened = 1.0e9;

constexpr NextGrid v1 { 0.0, 50.0 }, v3 { 0.5, 25.0 };
constexpr StrongFeedback fromSpeaker { { -0.2 }, 0.3 };

/** 2000 ohms, as for Mesa's other transformers for four 6L6GC. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.37e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** Ends a section in front of the grid of the next tube. */
void drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
}
}

TwoNinety::TwoNinety()
    : entry (Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 1.0),    // two of the four grids hang behind 220 kilohms and draw no current to speak of
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 220.0e-6 },             // mains transformer
                  { 230.0, 5.0, 30.0e-6 },              // choke
                  { 2.7e3, 0.0, 30.0e-6 } } }, 456.0)
{
    draw();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void TwoNinety::drawGrid (Netlist& n, int grid, int cathode, int plate)     { drawNextGrid (n, grid, cathode, plate, v1); }
TriodeGrid TwoNinety::gridDevice()                                          { return v1.device (TriodeType::ecc83()); }

void TwoNinety::draw()
{
    {
        auto& n = entry.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), level = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 120.0e3);
        n.resistor (cathode, n.ground, 1.0e3);
        n.capacitor (cathode, n.ground, 15.0e-6);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, level, 22.0e3);
        n.resistor (level, n.ground, 250.0e3);                      // Level, fully up
        n.capacitor (level, nextGrid, 0.1e-6);
        n.resistor (nextGrid, tail, 150.0e3);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v3);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // Two power tubes put 20 pF between the sides, the drawing 260 pF more.
    inverter.draw ({ 68.0e3, 100.0e3, 470.0 * 16.0 / 16.47, 22.0e3, 100.0e3, opened, 0.0, 0.1e-6, 0.1e-6, 200.0e3, 1.5e3, 277.0e-12, -52.0, fromSpeaker, 150.0e3 });
    {
        auto& n = inverter.section.net;
        const auto below = n.node(), turned = n.node(), first = n.node(), before = n.node(), fast = n.node();
        n.resistor (inverter.foot, below, 1.5e3);
        n.capacitor (below, n.ground, 0.047e-6);
        n.resistor (below, n.ground, 3.3e3);
        n.capacitor (inverter.winding, first, 0.1e-6);
        n.resistor (first, turned, 3.3e3);
        n.capacitor (first, turned, 3.0e-9);
        presenceOhms = n.resistor (turned, before, 125.0e3);
        n.resistor (before, inverter.foot, 56.0e3);
        n.resistor (before, fast, 15.0e3);
        n.capacitor (fast, inverter.foot, 5.0e-9);
    }

    output.draw (transformer, builtWith, 470.0 / 2.0);
}

void TwoNinety::change (double presence, const SpeakerLoad* wanted)
{
    inverter.section.setOhms (presenceOhms, 250.0e3 * audioTaper (presence));
    if (wanted != nullptr && std::exchange (speaker, wanted) != wanted)
        output.connect (*wanted);
}

void TwoNinety::setControls (double presence, const SpeakerLoad* wanted)
{
    change (presence, wanted);
    inverter.section.refresh();
    output.section.refresh();
}

Supply<3>::Volts TwoNinety::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), entry.portCurrent (1) + inverter.current() };
}

void TwoNinety::setTolerance (double signal, double power)
{
    entry.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

void TwoNinety::prepare (double rate, Pair g1)
{
    supply.prepare (rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g3 = Pair (65.0);
    now = { { Pair (1.6), Pair (242.0) }, { Pair (67.0), Pair (311.0) }, g3, zero, {} };
    Supply<3>::Volts draws { Pair (0.12), Pair (0.012), Pair (4.5e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto after1 = entry.prepare (rate, { g1, v[late], v3.cathode (g3, now.v3.cathode), v3.plate (g3, now.v3.plate), now.tail });
        g3 = inverter.findGrid (rate, { g3, v[late], zero, zero }, now.tail - after1[0]);
        const auto after3 = inverter.section.prepare (rate, { g3, v[late], zero, zero });
        output.prepare (rate, after3[inverter.upper], after3[inverter.lower], v[anodes], v[screens]);
        now = { { after1[1], after1[2] }, { after3[inverter.cathode], after3[inverter.plate] }, after3[inverter.tail], zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    now.v1 = { v1.cathode (g1, now.v1.cathode), v1.plate (g1, now.v1.plate) };
    now.v3 = { v3.cathode (g3, now.v3.cathode), v3.plate (g3, now.v3.plate) };
    resting = now;
}

void TwoNinety::reset()
{
    entry.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    now = resting;
}

Pair TwoNinety::process (Pair grid)
{
    const auto& v = supply.volts;
    const auto after1 = entry.process ({ grid, v[late], now.v3.cathode, now.v3.plate, now.tail });
    const auto after3 = inverter.section.process ({ after1[0], v[late], now.feedback, Pair (0.0) });
    output.process (after3[inverter.upper], after3[inverter.lower], v[anodes], v[screens]);

    now.v1 = { v1.cathode (grid, after1[1]), v1.plate (grid, after1[2]) };
    now.v3 = { v3.cathode (after1[0], after3[inverter.cathode]), v3.plate (after1[0], after3[inverter.plate]) };
    now.tail = after3[inverter.tail];
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after3[inverter.upper], after3[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

TwoNinety::Rest TwoNinety::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
