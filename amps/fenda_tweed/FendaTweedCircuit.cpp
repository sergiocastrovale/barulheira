#include "FendaTweedCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside a 12AX7, the rest is socket and wiring
constexpr double firstGridToPlate = 2.0e-12;                        // 1.3 pF inside a 12AY7

constexpr NextGrid v2 { 0.03, 50.0 };

/** Hammond 1750E, which Hammond lists for this amp. Its data sheet gives a leakage that contradicts its own frequency response,
    so that is the one of its sister 1750H, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 8500.0, 24.0, 17.4e-3, 300.0, 0.450, 8.0, 0.5e-9 };

/** One Jensen P12R, 8 ohms. */
constexpr SpeakerLoad builtWith { 8.0, 6.32, 0.295e-3, 0.576e-3, 4.3, 81.4, 28.2, 8.88 };

/** 5Y3GT: 50 volts at 125 mA, which makes 200 at one ampere. In front of it Hammond's 290BBX, made to replace the one of this amp:
    twice 380 volts without a load, 102 ohms for each half and 35 more from the primary. */
const Rectifier& tube5Y3()
{
    static const Rectifier tube (380.0, 137.0, 200.0);
    return tube;
}

template <typename Section>
void pot (Section& section, int upper, int lower, double turn)
{
    const auto share = audioTaper (turn);
    section.setOhms (upper, 1.0e6 * (1.0 - share));
    section.setOhms (lower, 1.0e6 * share);
}
}

FendaTweedCircuit::FendaTweedCircuit()
    : first (Triode (TriodeType::tube12AY7()), Triode (TriodeType::tube12AY7()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), PentodeGrids { &PentodeType::tube6V6GT(), 1.0 }, PentodeGrids { &PentodeType::tube6V6GT(), 1.0 }),
      output (PentodeType::tube6V6GT(), 1.0),
      supply ({ { { 1.0, 0.0, 16.0e-6 }, { 5.0e3, 0.0, 16.0e-6 }, { 22.0e3, 0.0, 16.0e-6 } } }, tube5Y3()),
      bias (250.0, 25.0e-6)
{
    draw();
}

void FendaTweedCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid1 = n.node(), grid2 = n.node();
        jacks.draw (n, in, grid1, grid2, 68.0e3);

        // Both halves of V1 share the resistor under their cathodes.
        const auto cathodes = n.node(), nextGrid = n.node();
        n.resistor (cathodes, n.ground, 820.0);
        n.capacitor (cathodes, n.ground, 25.0e-6);

        const auto channel = [&] (int grid, int& top, int& bottom)
        {
            const auto anode = n.node(), wiper = n.node();
            n.capacitor (grid, anode, firstGridToPlate);
            n.resistor (high, anode, 100.0e3);
            n.capacitor (anode, wiper, 0.1e-6);
            top = n.resistor (wiper, nextGrid, 500.0e3);
            bottom = n.resistor (wiper, n.ground, 500.0e3);
            return std::pair { anode, wiper };
        };

        const auto [plate1, wiper1] = channel (grid1, instrumentTop, instrumentBottom);
        const auto [plate2, wiper2] = channel (grid2, microphoneTop, microphoneBottom);

        const auto bright = n.node(), dark = n.node();
        n.capacitor (wiper1, bright, 500.0e-12);
        toneTop = n.resistor (bright, nextGrid, 500.0e3);
        toneBottom = n.resistor (nextGrid, dark, 500.0e3);
        n.capacitor (dark, n.ground, 5.0e-9);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid1, cathodes);
        n.port (plate1, cathodes);
        n.port (grid2, cathodes);
        n.port (plate2, cathodes);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), powerCathodes = n.input();
        const auto cathodeA = n.node(), plateA = n.node(), nextGrid = n.node(), cathodeB = n.node(), tail = n.node(), plateB = n.node();
        n.resistor (cathodeA, n.ground, 1.5e3);
        n.capacitor (cathodeA, n.ground, 25.0e-6);
        n.resistor (high, plateA, 100.0e3);
        n.capacitor (plateA, nextGrid, 0.02e-6);
        n.resistor (nextGrid, tail, 1.0e6);
        n.capacitor (nextGrid, plateB, gridToPlate);
        n.resistor (cathodeB, tail, 1.5e3);
        n.resistor (tail, n.ground, 56.0e3);
        n.resistor (high, plateB, 56.0e3);

        const auto upperLeak = n.node(), lowerLeak = n.node(), upperGrid = n.node(), lowerGrid = n.node();
        n.capacitor (plateB, upperLeak, 0.1e-6);
        n.capacitor (cathodeB, lowerLeak, 0.1e-6);
        n.resistor (upperLeak, n.ground, 220.0e3);
        n.resistor (lowerLeak, n.ground, 220.0e3);
        n.resistor (upperLeak, upperGrid, 1.5e3);
        n.resistor (lowerLeak, lowerGrid, 1.5e3);
        n.capacitor (upperGrid, lowerGrid, 13.0e-12);               // the power tubes: 9 pF at each grid and 0.7 pF to its anode

        n.port (grid, cathodeA);
        n.port (plateA, cathodeA);
        n.port (nextGrid, cathodeB);
        n.port (plateB, cathodeB);
        n.port (upperGrid, powerCathodes);
        n.port (lowerGrid, powerCathodes);
        n.output (upperGrid);
        n.output (lowerGrid);
        n.output (cathodeA);
        n.output (plateA);
    }

    // The screens are connected to their supply without resistors.
    output.draw (transformer, builtWith, 1.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void FendaTweedCircuit::turn (const Controls& c)
{
    pot (first, instrumentTop, instrumentBottom, c.instrument);
    pot (first, microphoneTop, microphoneBottom, c.microphone);
    pot (first, toneTop, toneBottom, c.tone);
    jacks.turn (c.input);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FendaTweedCircuit::setControls (const Controls& c)
{
    turn (c);
    first.refresh();
    output.section.refresh();
}

Supply<3>::Volts FendaTweedCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), first.portCurrent (1) + first.portCurrent (3) + second.portCurrent (1) + second.portCurrent (3) };
}

Pair FendaTweedCircuit::cathodeCurrent() const
{
    return output.anodeCurrent() + output.screenCurrent() + second.portCurrent (4) + second.portCurrent (5);
}

void FendaTweedCircuit::setTolerance (double signal, double power)
{
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    second.tolerance = signal;
    output.section.tolerance = power;
}

void FendaTweedCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    bias.prepare (rate);
    jacks.prepare (rate);
    turn (c);
    jacks.jump (first);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid = zero;
    v2Now = { Pair (1.2), Pair (170.0) };
    bias.volts = Pair (20.0);
    Supply<3>::Volts draws { Pair (0.08), Pair (6.0e-3), Pair (4.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = supply.volts;
        grid = first.prepare (rate, { zero, v[early], v2.cathode (grid, v2Now.cathode), v2.plate (grid, v2Now.plate) })[0];
        const auto after = second.prepare (rate, { grid, v[early], bias.volts });
        output.prepare (rate, after[upper] - bias.volts, after[lower] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);
        v2Now = { after[cathode], after[plate] };

        // Less voltage means less current, which means more voltage. With half of the way this supply would swing for a hundred rounds.
        const auto found = getDraws();
        bias.settle (cathodeCurrent());
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.35);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    v2Resting = { v2.cathode (grid, v2Now.cathode), v2.plate (grid, v2Now.plate) };
    reset (c);
}

void FendaTweedCircuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump (first);
    first.reset();
    second.reset();
    output.reset();
    supply.reset();
    bias.reset();
    v2Now = v2Resting;
}

Pair FendaTweedCircuit::process (Pair in)
{
    if (jacks.process (first))
        first.refresh();

    const auto& v = supply.volts;
    const auto grid = first.process ({ in, v[early], v2Now.cathode, v2Now.plate })[0];
    const auto after = second.process ({ grid, v[early], bias.volts });
    output.process (after[upper] - bias.volts, after[lower] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);

    v2Now = { v2.cathode (grid, after[cathode]), v2.plate (grid, after[plate]) };
    bias.process (cathodeCurrent());
    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

FendaTweedCircuit::Rest FendaTweedCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.cathodes = bias.volts.largest();
    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 2.0;
    return r;
}
}
