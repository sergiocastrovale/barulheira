#include "FendaBaixistaCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside a 12AX7, the rest is socket and wiring
constexpr double firstGridToPlate = 2.0e-12;                        // 1.3 pF inside a 12AY7
constexpr double feedbackWinding = 2.0;                             // ohms, the only one there is

constexpr NextGrid v2 { 0.3, 70.0 }, v3 { 0.0, 20.0 };
constexpr StrongFeedback fromSpeaker { { -0.05 }, 0.45 };

/** Measurements of a Hammond 1750K, made to replace that of the tweed Bassman. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 4000.0, 12.5, 3.34e-3, 89.43, 0.180, 2.0, 1.0e-9 };

/** Four Jensen P10R side by side, 2 ohms. */
constexpr SpeakerLoad builtWith { 2.0, 1.84, 0.0775e-3, 0.124e-3, 1.35, 97.1, 17.1, 14.6 };

/** GZ34: 46 volts at one ampere, from the curve of General Electric's 5AR4. The drawing has 432 volts behind it. The resistance is
    the least that the tube may have in front of it, 100 ohms. */
const Rectifier& gz34()
{
    static const Rectifier tube (341.0, 100.0, 46.0);
    return tube;
}

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

FendaBaixistaCircuit::FendaBaixistaCircuit()
    : first (Triode (TriodeType::tube12AY7()), Triode (TriodeType::tube12AY7()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube5881(), 1.0),
      output (PentodeType::tube5881(), 1.0),
      supply ({ { { 1.0, 0.0, 40.0e-6 },                // two of 20 uF side by side
                  { 100.0, 3.5, 20.0e-6 },              // choke
                  { 4.7e3, 0.0, 20.0e-6 },
                  { 10.0e3, 0.0, 8.0e-6 } } }, gz34())
{
    draw();
}

void FendaBaixistaCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid1 = n.node(), grid2 = n.node();
        jacks.draw (n, in, grid1, grid2, 68.0e3);

        // Both halves of V1 share the resistor under their cathodes.
        const auto cathode = n.node(), plate1 = n.node(), top1 = n.node(), wiper1 = n.node(), nextGrid = n.node();
        n.resistor (cathode, n.ground, 820.0);
        n.capacitor (cathode, n.ground, 250.0e-6);

        n.capacitor (grid1, plate1, firstGridToPlate);              // bright
        n.resistor (high, plate1, 100.0e3);
        n.capacitor (plate1, top1, 20.0e-9);
        brightTop = n.resistor (top1, wiper1, 500.0e3);
        brightBottom = n.resistor (wiper1, n.ground, 500.0e3);
        n.capacitor (top1, wiper1, 100.0e-12);
        n.resistor (wiper1, nextGrid, 270.0e3);

        const auto plate2 = n.node(), top2 = n.node(), wiper2 = n.node();
        n.capacitor (grid2, plate2, firstGridToPlate);              // normal
        n.resistor (high, plate2, 100.0e3);
        n.capacitor (plate2, top2, 20.0e-9);
        normalTop = n.resistor (top2, wiper2, 500.0e3);
        normalBottom = n.resistor (wiper2, n.ground, 500.0e3);
        n.resistor (wiper2, nextGrid, 270.0e3);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid1, cathode);
        n.port (plate1, cathode);
        n.port (grid2, cathode);
        n.port (plate2, cathode);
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
        n.capacitor (follower, top, 250.0e-12);
        n.resistor (follower, slope, 56.0e3);
        n.capacitor (slope, bottom, 20.0e-9);
        n.capacitor (slope, middleWiper, 20.0e-9);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, middleTopNode, 500.0e3);
        middleTop = n.resistor (middleTopNode, middleWiper, 12.5e3);
        middleBottom = n.resistor (middleWiper, n.ground, 12.5e3);

        const auto nextGrid = n.node();
        n.capacitor (wiper, nextGrid, 20.0e-9);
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

    // The tail ends in the presence pot of 5k. The power tubes have no resistors at their grids. Each has 11 pF there, half of that
    // from side to side.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 27.0e3, 0.1e-6, 0.1e-6, 220.0e3, 10.0, 47.0e-12 + 6.0e-12, -48.0, fromSpeaker, 1.0e6 });
    auto& i = inverter.section.net;
    const auto wiper = i.node();
    presenceTop = i.resistor (inverter.foot, wiper, 2.5e3);
    presenceBottom = i.resistor (wiper, i.ground, 2.5e3);
    i.capacitor (wiper, i.ground, 0.1e-6);

    output.draw (transformer, builtWith, 470.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void FendaBaixistaCircuit::turn (const Controls& c)
{
    pot (first, brightTop, brightBottom, 1.0e6, audioTaper (c.bright));
    pot (first, normalTop, normalBottom, 1.0e6, audioTaper (c.normal));
    pot (second, trebleTop, trebleBottom, 250.0e3, c.treble);
    second.setOhms (bassOhms, 1.0e6 * audioTaper (c.bass));
    pot (second, middleTop, middleBottom, 25.0e3, c.middle);
    pot (inverter.section, presenceTop, presenceBottom, 5.0e3, c.presence);
    jacks.turn (c.input);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FendaBaixistaCircuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void FendaBaixistaCircuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

Supply<4>::Volts FendaBaixistaCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(),
             second.portCurrent (1) + second.portCurrent (3) + first.portCurrent (1) + first.portCurrent (3) };
}

void FendaBaixistaCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void FendaBaixistaCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    turn (c);
    jacks.jump (first);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = Pair (25.0);
    memory = { { Pair (1.2), Pair (180.0) }, { Pair (27.0), Pair (230.0) }, g3, zero, {} };
    Supply<4>::Volts draws { Pair (0.05), Pair (3.0e-3), Pair (3.0e-3), Pair (6.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2 = first.prepare (rate, { zero, v[early], v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate) })[0];
        const auto afterV2 = second.prepare (rate, { g2, v[early], v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate), memory.tail });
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

void FendaBaixistaCircuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump (first);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair FendaBaixistaCircuit::process (Pair in)
{
    if (jacks.process (first))
        first.refresh();

    const auto& v = supply.volts;
    const auto g2 = first.process ({ in, v[early], memory.v2.cathode, memory.v2.plate })[0];
    const auto afterV2 = second.process ({ g2, v[early], memory.v3.cathode, memory.v3.plate, memory.tail });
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

FendaBaixistaCircuit::Rest FendaBaixistaCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 2.0;
    return r;
}
}
