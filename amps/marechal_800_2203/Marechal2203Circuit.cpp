#include "Marechal2203Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12;                 // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double gridToCathode = 1.6e-12;
constexpr double feedbackWinding = 4.0;                 // ohms

constexpr NextGrid v2 { 0.3, 50.0 }, v3 { 0.5, 12.0 };
constexpr Feedback fromSpeaker { -0.3 };

/** No drawing gives data for the original transformer. These are measurements of a Hammond 1750U, sold as its replacement.
    The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };
}

Marechal2203Circuit::Marechal2203Circuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      inverter (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), PentodeGrids { &PentodeType::el34(), 2.0 }, PentodeGrids { &PentodeType::el34(), 2.0 }),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 110.0, 0.0, 100.0e-6 },             // mains transformer, C23
                  { 115.0, 5.0, 100.0e-6 },             // T3, C22
                  { 10.0e3, 0.0, 50.0e-6 },             // R29, C21
                  { 10.0e3, 0.0, 50.0e-6 } } }, 470.0)  // R8, C21
{
    draw();
}

void Marechal2203Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), plate = n.node(), cathode = n.node();
        n.resistor (in, grid, 68.0e3);                              // R3
        n.resistor (high, plate, 100.0e3);                          // R4
        n.resistor (cathode, n.ground, 2.7e3);                      // R1
        n.capacitor (cathode, n.ground, 0.68e-6);                   // C1
        n.capacitor (plate, cathode, 100.0e-12);                    // C2
        n.capacitor (grid, plate, gridToPlate);

        const auto coupled = n.node(), jack = n.node(), top = n.node(), wiper = n.node();
        n.capacitor (plate, coupled, 22.0e-9);                      // C3
        highJack = n.resistor (coupled, jack, 1.0);
        lowJack = n.resistor (in, jack, 1.0e9);
        r5 = n.resistor (jack, top, 470.0e3);                       // R5
        n.capacitor (jack, top, 470.0e-12);                         // C4
        gainTop = n.resistor (top, wiper, 500.0e3);                 // VR1
        gainBottom = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (top, wiper, 1.0e-9);                           // C5

        const auto plateB = n.node(), cathodeB = n.node(), after = n.node(), nextGrid = n.node();
        n.capacitor (wiper, plateB, gridToPlate);
        n.resistor (high, plateB, 100.0e3);                         // R7
        n.resistor (cathodeB, n.ground, 10.0e3);                    // R6
        n.capacitor (plateB, after, 22.0e-9);                       // C7
        n.resistor (after, nextGrid, 470.0e3);                      // R10
        n.capacitor (after, nextGrid, 470.0e-12);                   // C8
        n.resistor (nextGrid, n.ground, 470.0e3);                   // R11
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (wiper, cathodeB);
        n.port (plateB, cathodeB);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), follower = n.node();
        n.resistor (cathode, n.ground, 820.0);                      // R9
        n.resistor (high, plate, 100.0e3);                          // R12
        n.resistor (follower, n.ground, 100.0e3);                   // R13

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node(), middleWiper = n.node();
        n.capacitor (follower, top, 470.0e-12);                     // C10
        n.resistor (follower, slope, 33.0e3);                       // R15
        n.capacitor (slope, bottom, 22.0e-9);                       // C11
        n.capacitor (slope, middleWiper, 22.0e-9);                  // C12
        trebleTop = n.resistor (top, wiper, 110.0e3);               // VR3
        trebleBottom = n.resistor (wiper, bottom, 110.0e3);
        bass = n.resistor (bottom, middle, 500.0e3);                // VR5
        midTop = n.resistor (middle, middleWiper, 11.0e3);          // VR4
        midBottom = n.resistor (middleWiper, n.ground, 11.0e3);

        const auto master = n.node(), nextGrid = n.node();
        masterTop = n.resistor (wiper, master, 500.0e3);            // VR2
        masterBottom = n.resistor (master, n.ground, 500.0e3);
        n.capacitor (master, nextGrid, 22.0e-9);                    // C9
        n.resistor (nextGrid, tail, 1.0e6);                         // R17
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

    {
        auto& n = inverter.net;
        const auto grid = n.input(), high = n.input(), feedback = n.input(), bias = n.supply (-40.4);
        const auto cathode = n.node(), plate = n.node(), plateB = n.node(), tail = n.node(), foot = n.node(), gridB = n.node(), wiper = n.node();
        n.resistor (high, plate, 82.0e3);                           // R18
        n.resistor (high, plateB, 100.0e3);                         // R21
        n.resistor (cathode, tail, 470.0);                          // R16
        n.resistor (tail, foot, 10.0e3);                            // R20
        n.resistor (tail, gridB, 1.0e6);                            // R19
        n.capacitor (gridB, foot, 0.1e-6);                          // C15
        n.resistor (foot, n.ground, 4.7e3);                         // R23
        n.resistor (feedback, foot, 100.0e3);                       // R22
        n.capacitor (foot, wiper, 0.1e-6);                          // C17
        presence = n.resistor (wiper, n.ground, 11.0e3);            // VR6

        const auto upper = n.node(), lower = n.node(), upperGrids = n.node(), lowerGrids = n.node();
        n.capacitor (plate, upper, 22.0e-9);                        // C14
        n.capacitor (plateB, lower, 22.0e-9);                       // C16
        n.capacitor (upper, lower, 47.0e-12 + 33.0e-12);            // C18, and the power tubes: 15.2 pF at each grid and 1.1 pF to its anode
        n.resistor (upper, bias, 220.0e3);                          // R24
        n.resistor (lower, bias, 220.0e3);                          // R25
        n.resistor (upper, upperGrids, 5.6e3 / 2.0);                // R31, R33
        n.resistor (lower, lowerGrids, 5.6e3 / 2.0);                // R32, R34

        fromSpeaker.draw (n, feedback, upperGrids, lowerGrids);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (gridB, cathode);
        n.port (plateB, cathode);
        n.port (upperGrids, n.ground);
        n.port (lowerGrids, n.ground);
        n.output (upperGrids);
        n.output (lowerGrids);
        n.output (cathode);
        n.output (plate);
        n.output (tail);
    }

    first.highVoltage = second.highVoltage = inverter.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 }, 1.0e3 / 2.0);     // R35 to R38
}

void Marechal2203Circuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    first.setOhms (highJack, c.low ? 1.0e9 : 1.0);
    first.setOhms (lowJack, c.low ? 1.0 : 1.0e9);
    pot (first, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));

    pot (second, trebleTop, trebleBottom, 220.0e3, c.treble);
    pot (second, midTop, midBottom, 22.0e3, c.middle);
    second.setOhms (bass, 1.0e6 * audioTaper (c.bass));
    pot (second, masterTop, masterBottom, 1.0e6, audioTaper (c.master));

    inverter.setOhms (presence, 22.0e3 * (1.0 - c.presence));

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Marechal2203Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    second.refresh();
    inverter.refresh();
    output.section.refresh();
}

circuit::Supply<4>::Volts Marechal2203Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(),
             second.portCurrent (1) + second.portCurrent (3) + inverter.portCurrent (1) + inverter.portCurrent (3),
             first.portCurrent (1) + first.portCurrent (3) };
}

void Marechal2203Circuit::setTolerance (double signal, double power)
{
    second.tolerance = inverter.tolerance = signal;
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    output.section.tolerance = power;
}

void Marechal2203Circuit::settle (double rate, const Controls& c)
{
    change (c);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid2 = zero, grid3 = Pair (33.0);
    now = { Pair (1.5), Pair (200.0), Pair (35.0), Pair (230.0), grid3, zero };
    decltype (supply)::Volts draws { Pair (0.15), Pair (0.02), Pair (5.0e-3), Pair (2.0e-3) };
    supply.settle (draws);

    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 20; ++round)
    {
        grid2 = first.prepare (rate, { zero, supply.volts[early], v2.cathode (grid2, now.v2Cathode), v2.plate (grid2, now.v2Plate) })[0];
        const auto afterV2 = second.prepare (rate, { grid2, supply.volts[late], v3.cathode (grid3, now.v3Cathode), v3.plate (grid3, now.v3Plate), now.v3Tail });

        // The grid of V3 hangs on the tail, and the tail follows that grid. Two tries show how closely, and so where they meet.
        const auto drop = now.v3Tail - afterV2[0], one = Pair (1.0);
        const auto here = inverter.prepare (rate, { grid3, supply.volts[late], zero })[4], above = inverter.prepare (rate, { grid3 + one, supply.volts[late], zero })[4];
        grid3 = grid3 + (here - drop - grid3) / (one - (above - here));
        const auto afterV3 = inverter.prepare (rate, { grid3, supply.volts[late], zero });
        output.prepare (rate, afterV3[0], afterV3[1], supply.volts[anodes], supply.volts[screens]);

        now = { afterV2[1], afterV2[2], afterV3[2], afterV3[3], afterV3[4], zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = { v2.cathode (grid2, now.v2Cathode), v2.plate (grid2, now.v2Plate), v3.cathode (grid3, now.v3Cathode), v3.plate (grid3, now.v3Plate), now.v3Tail, zero };
}

void Marechal2203Circuit::prepare (double sampleRate, const Controls& c)
{
    supply.prepare (sampleRate);
    settle (sampleRate, c);
    reset (c);
}

void Marechal2203Circuit::reset (const Controls& c)
{
    change (c);
    first.reset();
    second.reset();
    inverter.reset();
    output.reset();
    supply.reset();
    now = resting;
}

Pair Marechal2203Circuit::process (Pair in)
{
    const auto& volts = supply.volts;
    const auto grid2 = first.process ({ in, volts[early], now.v2Cathode, now.v2Plate })[0];
    const auto afterV2 = second.process ({ grid2, volts[late], now.v3Cathode, now.v3Plate, now.v3Tail });
    const auto grid3 = afterV2[0];
    const auto afterV3 = inverter.process ({ grid3, volts[late], now.feedback });
    output.process (afterV3[0], afterV3[1], volts[anodes], volts[screens]);

    now.v2Cathode = v2.cathode (grid2, afterV2[1]);
    now.v2Plate = v2.plate (grid2, afterV2[2]);
    now.v3Cathode = v3.cathode (grid3, afterV3[2]);
    now.v3Plate = v3.plate (grid3, afterV3[3]);
    now.v3Tail = afterV3[4];
    now.feedback = fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), afterV3[0], afterV3[1]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Marechal2203Circuit::Rest Marechal2203Circuit::getRest() const
{
    const auto& v = supply.volts;
    return { v[anodes].largest(), v[screens].largest(), v[late].largest(), v[early].largest(), output.anodeCurrent().largest() / 4.0 };
}
}
