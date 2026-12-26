#include "MarechalTresCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms

constexpr double gridOhms = 34.0e3, open = 1.0e9;                  // two of 68k side by side at every jack

// Nothing bridges the cathode resistor of V2, so its cathode follows a third of the way.
constexpr NextGrid v2 { 0.3, 38.0 }, v3 { 0.7, 30.0 };
constexpr StrongFeedback fromSpeaker { { -0.35 }, 0.2 };

/** No drawing gives data for the original transformer. These are measurements of a Hammond 1750U, sold as its replacement.
    The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Greenbacks, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

MarechalTresCircuit::MarechalTresCircuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 110.0, 0.0, 50.0e-6 },              // mains transformer, and two pairs of 50 + 50 uF in a row
                  { 115.0, 5.0, 50.0e-6 },              // choke, the same capacitors again
                  { 18.2e3, 0.0, 100.0e-6 },            // 8.2k and 10k
                  { 10.0e3, 0.0, 50.0e-6 },             // 10k
                  { 10.0e3, 0.0, 50.0e-6 } } }, 480.0)  // 10k
{
    draw();
}

void MarechalTresCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();

        const auto grid0 = n.node(), cathode0 = n.node(), plate0 = n.node(), top0 = n.node(), wiper0 = n.node();
        n.resistor (in, grid0, gridOhms);
        n.capacitor (grid0, plate0, gridToPlate);
        n.resistor (cathode0, n.ground, 2.7e3);
        n.capacitor (cathode0, n.ground, 680.0e-9);
        n.resistor (high, plate0, 100.0e3);
        n.capacitor (plate0, top0, 22.0e-9);
        n.resistor (top0, n.ground, 470.0e3);
        gainTop = n.resistor (top0, wiper0, 500.0e3);
        gainBottom = n.resistor (wiper0, n.ground, 500.0e3);

        const auto grid1 = n.node(), grid2 = n.node();
        contact = { n.resistor (in, grid1, gridOhms), n.resistor (in, grid2, open), n.resistor (wiper0, grid1, open), n.resistor (wiper0, grid2, open), n.resistor (grid2, n.ground, gridOhms) };

        const auto cathode1 = n.node(), plate1 = n.node(), top1 = n.node(), wiper1 = n.node(), nextGrid = n.node();
        n.capacitor (grid1, plate1, gridToPlate);
        n.resistor (cathode1, n.ground, 2.7e3);
        n.capacitor (cathode1, n.ground, 680.0e-9);
        n.resistor (high, plate1, 100.0e3);
        n.capacitor (plate1, top1, 2.2e-9);
        upper1 = n.resistor (top1, wiper1, 500.0e3);                // Loudness 1
        lower1 = n.resistor (wiper1, n.ground, 500.0e3);
        n.resistor (wiper1, nextGrid, 470.0e3);
        n.capacitor (wiper1, nextGrid, 500.0e-12);

        const auto cathode2 = n.node(), plate2 = n.node(), top2 = n.node(), wiper2 = n.node();
        n.capacitor (grid2, plate2, gridToPlate);
        n.resistor (cathode2, n.ground, 820.0);
        n.capacitor (cathode2, n.ground, 330.0e-6);
        n.resistor (high, plate2, 100.0e3);
        n.capacitor (plate2, top2, 22.0e-9);
        upper2 = n.resistor (top2, wiper2, 500.0e3);                // Loudness 2
        lower2 = n.resistor (wiper2, n.ground, 500.0e3);
        n.resistor (wiper2, nextGrid, 470.0e3);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid0, cathode0);
        n.port (plate0, cathode0);
        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), follower = n.node();
        n.resistor (cathode, n.ground, 820.0);
        n.resistor (high, plate, 100.0e3);
        n.resistor (follower, n.ground, 100.0e3);

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middleTopNode = n.node(), middleWiper = n.node();
        n.capacitor (follower, top, 500.0e-12);
        n.resistor (follower, slope, 33.0e3);
        n.capacitor (slope, bottom, 22.0e-9);
        n.capacitor (slope, middleWiper, 22.0e-9);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, middleTopNode, 500.0e3);
        middleTop = n.resistor (middleTopNode, middleWiper, 12.5e3);
        middleBottom = n.resistor (middleWiper, n.ground, 12.5e3);

        const auto nextGrid = n.node(), master = n.node();
        masterTop = n.resistor (wiper, master, 500.0e3);
        masterBottom = n.resistor (master, n.ground, 500.0e3);
        n.capacitor (master, nextGrid, 22.0e-9);
        n.resistor (nextGrid, tail, 1.0e6);
        n.capacitor (nextGrid, nextPlate, v3.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // The tail ends in the presence pot of 5k. Two power tubes a side put 30.4 pF at each stopper, and 2.2 pF from there to the anodes.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 47.0e3, 0.1e-6, 22.0e-9, 220.0e3, 1.5e3 / 2.0, 47.0e-12 + 17.0e-12, -41.0, fromSpeaker, 1.0e6 });
    auto& i = inverter.section.net;
    const auto wiper = i.node();
    presenceTop = i.resistor (inverter.foot, wiper, 2.5e3);
    presenceBottom = i.resistor (wiper, i.ground, 2.5e3);
    i.capacitor (inverter.foot, wiper, 0.1e-6);

    output.draw (transformer, builtWith, 1.0e3 / 2.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void MarechalTresCircuit::turn (const Controls& c)
{
    pot (first, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));
    pot (first, upper1, lower1, 1.0e6, audioTaper (c.loudness1));
    pot (first, upper2, lower2, 1.0e6, audioTaper (c.loudness2));
    pot (second, trebleTop, trebleBottom, 250.0e3, c.treble);
    second.setOhms (bassOhms, 1.0e6 * audioTaper (c.bass));
    pot (second, middleTop, middleBottom, 25.0e3, c.middle);
    pot (second, masterTop, masterBottom, 1.0e6, audioTaper (c.master));
    pot (inverter.section, presenceTop, presenceBottom, 5.0e3, 1.0 - c.presence);

    constexpr auto closed = 1.0 / gridOhms, apart = 1.0 / open;
    routes.aim ({ c.boost ? apart : closed, c.jump && ! c.boost ? closed : apart, c.boost ? closed : apart, c.jump && c.boost ? closed : apart, c.jump ? apart : closed });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void MarechalTresCircuit::connect()
{
    for (size_t i = 0; i < contacts; ++i)
        first.setOhms (contact[i], 1.0 / routes[i]);
}

void MarechalTresCircuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void MarechalTresCircuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

Supply<5>::Volts MarechalTresCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(),
             second.portCurrent (1) + second.portCurrent (3),
             first.portCurrent (1) + first.portCurrent (3) + first.portCurrent (5) };
}

void MarechalTresCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void MarechalTresCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    routes.prepare (rate);
    turn (c);
    routes.jump();
    connect();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = Pair (25.0);
    memory = { { Pair (1.3), Pair (170.0) }, { Pair (27.0), Pair (220.0) }, g3, zero, {} };
    Supply<5>::Volts draws { Pair (0.13), Pair (0.02), Pair (3.0e-3), Pair (3.0e-3), Pair (3.5e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2 = first.prepare (rate, { zero, v[early], v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate) })[0];
        const auto afterV2 = second.prepare (rate, { g2, v[middle], v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate), memory.tail });
        g3 = inverter.findGrid (rate, { g3, v[late], zero, zero }, memory.tail - afterV2[0]);
        const auto afterV3 = inverter.section.prepare (rate, { g3, v[late], zero, zero });
        output.prepare (rate, afterV3[inverter.upper], afterV3[inverter.lower], v[anodes], v[screens]);

        memory = { { afterV2[1], afterV2[2] }, { afterV3[inverter.cathode], afterV3[inverter.plate] }, afterV3[inverter.tail], zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = memory;
    resting.v2 = { v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate) };
    resting.v3 = { v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate) };
    reset (c);
}

void MarechalTresCircuit::reset (const Controls& c)
{
    turn (c);
    routes.jump();
    connect();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair MarechalTresCircuit::process (Pair in)
{
    if (routes.process())
    {
        connect();
        first.refresh();
    }

    const auto& v = supply.volts;
    const auto g2 = first.process ({ in, v[early], memory.v2.cathode, memory.v2.plate })[0];
    const auto afterV2 = second.process ({ g2, v[middle], memory.v3.cathode, memory.v3.plate, memory.tail });
    const auto g3 = afterV2[0];
    const auto afterV3 = inverter.section.process ({ g3, v[late], memory.feedback, Pair (0.0) });
    output.process (afterV3[inverter.upper], afterV3[inverter.lower], v[anodes], v[screens]);

    memory.v2 = { v2.cathode (g2, afterV2[1]), v2.plate (g2, afterV2[2]) };
    memory.v3 = { v3.cathode (g3, afterV3[inverter.cathode]), v3.plate (g3, afterV3[inverter.plate]) };
    memory.tail = afterV3[inverter.tail];
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), afterV3[inverter.upper], afterV3[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

MarechalTresCircuit::Rest MarechalTresCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
