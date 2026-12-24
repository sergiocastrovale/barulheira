#include "SemIgual30Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;
constexpr double screenOhms = 2.2e6, screenFarads = 0.1e-6;
constexpr std::array<double, 6> toneFarads { 360.0e-12, 560.0e-12, 1.2e-9, 2.2e-9, 4.7e-9, 10.0e-9 };
constexpr double intoCathode = 1.0e6;        // stands for a current source: a voltage behind that many ohms
constexpr int screenInterval = 16;

const TopBoostPower::Parts parts {
    56.0e-12, 220.0e3, 100.0e3, 0.01e-6, 1.0e6 * 0.01e-6, 0.047e-6, 0.0022e-6, true,
    // No data for the original transformer. Hammond 1750V, made for the Vox AC30. The capacitance is an estimate.
    { 4000.0, 6.3, 5.14e-3, 140.7, 0.720, 16.0, 1.0e-9 },
    CathodeBias (62.0, 250.0e-6), 130.0,
    { { { 200.0, 0.0, 33.0e-6 }, { 450.0, 10.0, 33.0e-6 }, { 22.0e3, 0.0, 22.0e-6, 1 }, { 4.7e3, 0.0, 33.0e-6, 1 }, { 22.0e3, 0.0, 22.0e-6, 1 }, { 22.0e3, 0.0, 22.0e-6, 1 } } }, 350.0, 369.0 };
}

SemIgual30Circuit::SemIgual30Circuit()
    : first (Triode (TriodeType::twoEcc83()), TopBoostPower::firstTube.device (TriodeType::ecc83())),
      pentode (SignalPentode (PentodeType::ef86()), TopBoostPower::inverterTube.device (TriodeType::ecc83())), power (parts)
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), top = n.node(), nextGrid = n.node();
        n.resistor (in, grid, 34.0e3);                              // two of 68k, which the input jack puts side by side
        n.capacitor (grid, plate, 2.0 * gridToPlate);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 25.0e-6);
        n.resistor (high, plate, 220.0e3);
        n.capacitor (plate, top, 560.0e-12);
        volumeTop = n.resistor (top, nextGrid, 250.0e3);
        volumeBottom = n.resistor (nextGrid, n.ground, 250.0e3);
        n.capacitor (top, nextGrid, 180.0e-12);
        n.capacitor (nextGrid, nextPlate, TopBoostPower::firstTube.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = pentode.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input(), screenCurrent = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), top = n.node(), wiper = n.node(), nextGrid = n.node();
        n.resistor (in, grid, 34.0e3);
        n.resistor (cathode, n.ground, 2.2e3);
        n.resistor (screenCurrent, cathode, intoCathode);
        n.capacitor (cathode, n.ground, 25.0e-6);
        n.resistor (high, plate, 330.0e3);
        tone = n.capacitor (plate, top, toneFarads[2]);
        volume2Top = n.resistor (top, wiper, 500.0e3);
        volume2Bottom = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (top, wiper, 180.0e-12);
        n.resistor (wiper, n.ground, 470.0e3);
        n.capacitor (wiper, nextGrid, 0.01e-6);
        n.resistor (nextGrid, tail, 1.0e6);
        n.capacitor (nextGrid, nextPlate, TopBoostPower::inverterTube.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    first.highVoltage = pentode.highVoltage = true;
}

void SemIgual30Circuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, volumeTop, volumeBottom, 500.0e3, audioTaper (c.volume));
    pot (pentode, volume2Top, volume2Bottom, 1.0e6, audioTaper (c.volume2));
    pentode.setFarads (tone, toneFarads[(size_t) juce::jlimit (0, 5, c.tone)]);
    power.change (knobs (c), c.speaker);
    open = c.second ? 1 : 0;
}

void SemIgual30Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    pentode.refresh();
    power.refresh();
}

void SemIgual30Circuit::rest()
{
    screen = restingScreen;
    screenAmperes = restingScreenAmperes;
    setScreen (restingCathode);
    pentode.reset();
}

void SemIgual30Circuit::setScreen (Pair cathode)
{
    std::get<0> (pentode.devices).screen = screen - cathode;
}

MultiSection<5, 6, 3, SignalPentode, TriodeGrid>::Inputs SemIgual30Circuit::pentodeInputs (Pair in, Pair cathode) const
{
    return { in, power.supply.volts[TopBoostPower::secondSupply], cathode, farPlate, power.inverterTail(), screenAmperes * Pair (intoCathode) };
}

void SemIgual30Circuit::prepare (double rate, const Controls& c)
{
    change (c);
    first.tolerance = pentode.tolerance = 1.0e-9;
    doorStep = 1.0 / (0.01 * rate);
    awakeFor = (int) (0.3 * rate);
    screenStep = screenInterval / (rate * screenFarads);

    const auto zero = Pair (0.0);
    auto grid = zero, gridB = Pair (54.0), cathode = Pair (1.5);
    std::array<Pair, 3> after { gridB, cathode, Pair (130.0) };
    screen = Pair (65.0);
    power.beginSettling (rate, { Pair (1.0e-3), Pair (0.8e-3) });

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = power.supply.volts;
        grid = first.prepare (rate, { zero, v[TopBoostPower::firstSupply], TopBoostPower::firstTube.cathode (grid, power.firstCathode()), TopBoostPower::firstTube.plate (grid, power.firstPlate()) })[0];

        // The screen rests where its resistor delivers what it takes. It takes more with more volts, so a part of the way is enough.
        const auto& tube = std::get<0> (pentode.devices);
        setScreen (after[1]);
        after = pentode.prepare (rate, pentodeInputs (zero, TopBoostPower::inverterTube.cathode (after[0], power.inverterCathodeB())));
        setScreen (after[1]);
        screenAmperes = tube.screenCurrent (zero - after[1], after[2] - after[1]);
        screen = screen + (v[TopBoostPower::secondSupply] - screenAmperes * Pair (screenOhms) - screen) * Pair (0.05);

        // The plate over there moves almost as expected, so nothing is left for NextGrid to correct.
        farPlate = TopBoostPower::inverterTube.plate (after[0], Pair (230.0));
        power.settle (rate, grid, { first.portCurrent (1), pentode.portCurrent (1) + screenAmperes });
    }

    power.finishSettling (grid);
    first.tolerance = 5.0e-4;
    pentode.tolerance = 1.0e-3;
    restingGrid = grid;
    restingScreen = screen;
    restingScreenAmperes = screenAmperes;
    restingAnode = after[2];
    restingCathode = after[1];
    reset (c);
}

void SemIgual30Circuit::reset (const Controls& c)
{
    change (c);
    first.reset();
    rest();
    power.reset (knobs (c), c.speaker);
    untilScreen = 0;

    for (size_t i = 0; i < doors.size(); ++i)
        doors[i] = { i == open ? 1.0 : 0.0, i == open ? awakeFor : 0 };
}

Pair SemIgual30Circuit::processPentode (Pair in)
{
    const auto after = pentode.process (pentodeInputs (in, power.inverterCathodeB()));

    // The capacitor at the screen makes everything about it slow.
    if (untilScreen-- == 0)
    {
        untilScreen = screenInterval - 1;
        setScreen (after[1]);
        screenAmperes = std::get<0> (pentode.devices).screenCurrent (in - after[1], after[2] - after[1]);
        screen = screen + ((power.supply.volts[TopBoostPower::secondSupply] - screen) * Pair (1.0 / screenOhms) - screenAmperes) * Pair (screenStep);
        pentode.deviceChanged();
    }

    return after[0];
}

Pair SemIgual30Circuit::process (Pair in)
{
    for (size_t i = 0; i < doors.size(); ++i)
    {
        auto& d = doors[i];

        if (i == open)
        {
            d.level = juce::jmin (1.0, d.level + doorStep);
            d.stillAwake = awakeFor;
        }
        else if (d.isAwake())
        {
            d.level = juce::jmax (0.0, d.level - doorStep);
            if (--d.stillAwake > 0)
                continue;

            // Tubes that are not solved for a while rest, and draw the current of that. It also counts for the supply of the others.
            if (i == 0)
                first.reset();
            else
                rest();
        }
    }

    const auto& v = power.supply.volts;
    const auto grid = doors[0].isAwake() ? first.process ({ in * Pair (doors[0].level), v[TopBoostPower::firstSupply], power.firstCathode(), power.firstPlate() })[0] : restingGrid;
    const TopBoostPower::Draws draws { first.portCurrent (1), pentode.portCurrent (1) + screenAmperes };

    if (! doors[1].isAwake())
        return power.process (grid, Pair (0.0), draws);

    const auto gridB = processPentode (in * Pair (doors[1].level));
    return power.process (grid, Pair (0.0), draws, &gridB);
}
}
