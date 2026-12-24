#include "Voz30Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;
constexpr double never = 1.0e9;

const TopBoostPower::Parts parts {
    50.0e-12, 220.0e3, 220.0e3, 0.047e-6, 1.0e6 * 0.047e-6, 0.15e-6, 0.0047e-6, false,
    // No data for the original transformer. Hammond 1750V, sold as its replacement. The capacitance is an estimate.
    { 4000.0, 6.3, 5.14e-3, 140.7, 0.720, 16.0, 1.0e-9 },
    CathodeBias (50.0, 250.0e-6), 50.0,
    { { { 250.0, 0.0, 16.0e-6 }, { 200.0, 15.0, 16.0e-6 }, { 22.0e3, 0.0, 8.0e-6, 1 }, { 10.0e3, 0.0, 32.0e-6, 1 }, { 22.0e3, 0.0, 8.0e-6, 1 }, { 22.0e3, 0.0, 8.0e-6, 1 } } }, 325.0, 325.0 };
}

Voz30Circuit::Voz30Circuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), TopBoostPower::firstTube.device (TriodeType::ecc83())), power (parts)
{
    auto& n = first.net;
    const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), meeting = n.input();
    const auto cathode = n.node(), normalGrid = n.node(), normalPlate = n.node(), grid = n.node(), plate = n.node();
    normalJack = n.resistor (in, normalGrid, 34.0e3);               // two of 68k, which the input jack puts side by side
    normalMute = n.resistor (normalGrid, n.ground, never);
    boostJack = n.resistor (in, grid, 34.0e3);
    boostMute = n.resistor (grid, n.ground, never);
    n.resistor (cathode, n.ground, 1.5e3);                          // R4
    n.capacitor (cathode, n.ground, 25.0e-6);                       // C1
    n.resistor (high, plate, 220.0e3);                              // R5
    n.resistor (high, normalPlate, 220.0e3);                        // R6
    n.capacitor (grid, plate, gridToPlate);
    n.capacitor (normalGrid, normalPlate, gridToPlate);

    const auto top = n.node(), nextGrid = n.node(), normalAfter = n.node(), normalWiper = n.node();
    n.capacitor (plate, top, 500.0e-12);                            // C3
    volumeTop = n.resistor (top, nextGrid, 250.0e3);                // VR2
    volumeBottom = n.resistor (nextGrid, n.ground, 250.0e3);
    n.capacitor (top, nextGrid, 100.0e-12);
    n.capacitor (nextGrid, nextPlate, TopBoostPower::firstTube.capacitance (gridToPlate) + gridToCathode);

    n.capacitor (normalPlate, normalAfter, 0.047e-6);               // C2
    normalTop = n.resistor (normalAfter, normalWiper, 250.0e3);     // VR1
    normalBottom = n.resistor (normalWiper, n.ground, 250.0e3);
    n.resistor (normalWiper, meeting, 220.0e3);                     // R7

    n.port (normalGrid, cathode);
    n.port (normalPlate, cathode);
    n.port (grid, cathode);
    n.port (plate, cathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    n.output (nextGrid);
    n.output (normalWiper);
    first.highVoltage = true;
}

void Voz30Circuit::change (const Controls& c)
{
    const auto pot = [this] (int upper, int lower, double share)
    {
        first.setOhms (upper, 500.0e3 * (1.0 - share));
        first.setOhms (lower, 500.0e3 * share);
    };

    // Whatever has no plug in it is connected to ground by its jack.
    const auto plug = [this] (int jack, int mute, bool in)
    {
        first.setOhms (jack, in ? 34.0e3 : never);
        first.setOhms (mute, in ? never : 34.0e3);
    };

    pot (volumeTop, volumeBottom, audioTaper (c.volume));
    pot (normalTop, normalBottom, audioTaper (c.normalVolume));
    plug (normalJack, normalMute, c.channel != topBoost);
    plug (boostJack, boostMute, c.channel != normal);
    power.change (knobs (c), c.speaker);
}

void Voz30Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    power.refresh();
}

void Voz30Circuit::prepare (double rate, const Controls& c)
{
    change (c);
    first.tolerance = 1.0e-9;
    const auto zero = Pair (0.0);
    auto grid = zero;
    power.beginSettling (rate, { Pair (1.1e-3), zero });

    for (int round = 0; round < 30; ++round)
    {
        grid = first.prepare (rate, { zero, power.supply.volts[TopBoostPower::firstSupply], TopBoostPower::firstTube.cathode (grid, power.firstCathode()),
                                      TopBoostPower::firstTube.plate (grid, power.firstPlate()), zero })[0];
        power.settle (rate, grid, draws());
    }

    power.finishSettling (grid);
    first.tolerance = 5.0e-4;
    reset (c);
}

void Voz30Circuit::reset (const Controls& c)
{
    change (c);
    first.reset();
    power.reset (knobs (c), c.speaker);
}

Pair Voz30Circuit::process (Pair in)
{
    const auto after = first.process ({ in, power.supply.volts[TopBoostPower::firstSupply], power.firstCathode(), power.firstPlate(), power.meetingPoint() });
    return power.process (after[0], after[1], draws());
}
}
