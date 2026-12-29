#include "FourInputCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring

constexpr NextGrid v2 { 0.0, 60.0 }, v3 { 0.7, 30.0 };

/** A cabinet with four Celestion Greenbacks, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

FourInputCircuit::FourInputCircuit (const Parts& parts)
    : first (Triode (parts.firstTubes), Triode (parts.firstTubes), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), parts.power, parts.tubesPerSide),
      output (parts.power, parts.tubesPerSide),
      supply (parts.supply, parts.idleVolts),
      fromSpeaker (parts.fromSpeaker), middleOhms (parts.middle), presenceOhms (parts.presence), feedbackWinding (parts.feedbackWinding), tubesPerSide (parts.tubesPerSide), presenceKind (parts.presenceKind)
{
    if (parts.rectifier != nullptr)
        supply.setRectifier (*parts.rectifier);

    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid1 = n.node(), grid2 = n.node();
        if (parts.bothLoud)
            jacks.drawBothLoud (n, in, grid1, grid2, parts.jacks);
        else
            jacks.draw (n, in, grid1, grid2, parts.jacks);

        const auto cathode1 = n.node(), plate1 = n.node(), top1 = n.node(), wiper1 = n.node(), nextGrid = n.node();
        n.capacitor (grid1, plate1, gridToPlate);
        n.resistor (cathode1, n.ground, parts.channel1.cathode);
        n.capacitor (cathode1, n.ground, parts.channel1.cathodeFarads);
        n.resistor (high, plate1, 100.0e3);
        n.capacitor (plate1, top1, parts.channel1.coupling);
        upper1 = n.resistor (top1, wiper1, 500.0e3);                // Loudness 1
        lower1 = n.resistor (wiper1, n.ground, 500.0e3);
        n.capacitor (top1, wiper1, parts.aroundLoudness1);
        n.resistor (wiper1, nextGrid, parts.mixer);
        n.capacitor (wiper1, nextGrid, parts.aroundMixer1);

        const auto cathode2 = parts.sharedCathode ? cathode1 : n.node(), plate2 = n.node(), top2 = n.node(), wiper2 = n.node();
        n.capacitor (grid2, plate2, gridToPlate);
        if (! parts.sharedCathode)
            n.resistor (cathode2, n.ground, parts.channel2.cathode);
        n.capacitor (cathode2, n.ground, parts.sharedCathode ? 0.0 : parts.channel2.cathodeFarads);
        n.resistor (high, plate2, 100.0e3);
        n.capacitor (plate2, top2, parts.channel2.coupling);
        upper2 = n.resistor (top2, wiper2, 500.0e3);                // Loudness 2
        lower2 = n.resistor (wiper2, n.ground, 500.0e3);
        n.resistor (wiper2, nextGrid, parts.mixer);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        const auto both = n.node();                                 // halfway between both anodes
        n.resistor (plate1, both, 1.0e9);
        n.resistor (plate2, both, 1.0e9);
        n.output (both);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), follower = n.node();
        n.resistor (cathode, n.ground, 820.0);
        n.capacitor (cathode, n.ground, parts.cathode2Farads);
        n.resistor (high, plate, 100.0e3);
        n.resistor (follower, n.ground, 100.0e3);

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middleTopNode = n.node(), middleWiper = n.node();
        n.capacitor (follower, top, parts.toneFarads);
        n.resistor (follower, slope, parts.slope);
        n.capacitor (slope, bottom, parts.behindTone);
        n.capacitor (slope, middleWiper, parts.behindTone);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, middleTopNode, 500.0e3);
        middleTop = n.resistor (middleTopNode, middleWiper, 0.5 * parts.middle);
        middleBottom = n.resistor (middleWiper, n.ground, 0.5 * parts.middle);

        const auto nextGrid = n.node();
        n.capacitor (wiper, nextGrid, parts.behindTone);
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

    auto tail = parts.inverter;
    tail.speaker = parts.fromSpeaker;
    inverter.draw (tail);
    auto& i = inverter.section.net;
    const auto wiper = i.node();
    if (presenceKind != Presence::inSeries)
        presenceTop = i.resistor (inverter.foot, wiper, 0.5 * parts.presence);
    presenceBottom = i.resistor (wiper, i.ground, 0.5 * parts.presence);
    i.capacitor (presenceKind == Presence::toGround ? i.ground : inverter.foot, wiper, parts.presenceFarads);

    output.draw (parts.transformer, builtWith, parts.screen / tubesPerSide, parts.sharedScreen);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void FourInputCircuit::turn (const Controls& c)
{
    pot (first, upper1, lower1, 1.0e6, audioTaper (c.loudness1));
    pot (first, upper2, lower2, 1.0e6, audioTaper (c.loudness2));
    pot (second, trebleTop, trebleBottom, 250.0e3, c.treble);
    second.setOhms (bassOhms, 1.0e6 * audioTaper (c.bass));
    pot (second, middleTop, middleBottom, middleOhms, c.middle);
    if (presenceKind == Presence::inSeries)
        inverter.section.setOhms (presenceBottom, presenceOhms * (1.0 - c.presence));
    else
        pot (inverter.section, presenceTop, presenceBottom, presenceOhms, presenceKind == Presence::toGround ? c.presence : 1.0 - c.presence);

    jacks.turn (c.input);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FourInputCircuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void FourInputCircuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

/** The resistors at the anodes also charge the capacitors behind them, so what flows there is not only the current of the tubes. */
void FourInputCircuit::setDraws (Pair firstPlates, Pair secondPlate, const LongTail<5>::Section::Outputs& afterV3)
{
    const auto& v = supply.volts;
    memory.draws = { output.anodeCurrent(), output.screenCurrent(), inverter.current (afterV3, v[late]),
                     (v[middle] - secondPlate) * Pair (1.0 / 100.0e3) + second.portCurrent (3),
                     (v[early] - firstPlates) * Pair (2.0 / 100.0e3) };
}

void FourInputCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void FourInputCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    turn (c);
    jacks.jump (first);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = Pair (25.0);
    memory = { { Pair (1.3), Pair (170.0) }, { Pair (27.0), Pair (220.0) }, g3, zero, {}, {} };
    Supply<5>::Volts draws { Pair (0.13), Pair (0.02), Pair (3.0e-3), Pair (3.0e-3), Pair (2.6e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto afterV1 = first.prepare (rate, { zero, v[early], v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate) });
        g2 = afterV1[0];
        const auto afterV2 = second.prepare (rate, { g2, v[middle], v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate), memory.tail });
        g3 = inverter.findGrid (rate, { g3, v[late], zero, zero }, memory.tail - afterV2[0]);
        const auto afterV3 = inverter.section.prepare (rate, { g3, v[late], zero, zero });
        output.prepare (rate, afterV3[inverter.upper], afterV3[inverter.lower], v[anodes], v[screens]);

        memory = { { afterV2[1], afterV2[2] }, { afterV3[inverter.cathode], afterV3[inverter.plate] }, afterV3[inverter.tail], zero, {}, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        setDraws (afterV1[1], afterV2[2], afterV3);
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (memory.draws[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = memory;
    resting.v2 = { v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate) };
    resting.v3 = { v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate) };
    reset (c);
}

void FourInputCircuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump (first);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair FourInputCircuit::process (Pair in)
{
    if (jacks.process (first))
        first.refresh();

    const auto& v = supply.volts;
    const auto afterV1 = first.process ({ in, v[early], memory.v2.cathode, memory.v2.plate });
    const auto g2 = afterV1[0];
    const auto afterV2 = second.process ({ g2, v[middle], memory.v3.cathode, memory.v3.plate, memory.tail });
    const auto g3 = afterV2[0];
    const auto afterV3 = inverter.section.process ({ g3, v[late], memory.feedback, Pair (0.0) });
    output.process (afterV3[inverter.upper], afterV3[inverter.lower], v[anodes], v[screens]);

    memory.v2 = { v2.cathode (g2, afterV2[1]), v2.plate (g2, afterV2[2]) };
    memory.v3 = { v3.cathode (g3, afterV3[inverter.cathode]), v3.plate (g3, afterV3[inverter.plate]) };
    memory.tail = afterV3[inverter.tail];
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), afterV3[inverter.upper], afterV3[inverter.lower]);

    setDraws (afterV1[1], afterV2[2], afterV3);
    supply.process (memory.draws);
    return Pair (0.0) - output.speakerVolts();
}

FourInputCircuit::Rest FourInputCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / (2.0 * tubesPerSide);
    return r;
}
}
