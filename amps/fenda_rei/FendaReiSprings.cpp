#include "FendaReiSprings.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double pi = juce::MathConstants<double>::pi;

/** Hammond 1750B, sold as the replacement for Fender's 024038: 5482 ohms to 8. The coil of the tank has 8 ohms at 1 kHz. */
constexpr double ratio2 = 5482.0 / 8.0, mainHenries = 6.54, leakHenries = 174.25e-3, primaryOhms = 254.6;
constexpr double coilOhms = (0.420 + 0.8) * ratio2, coilHenries = 8.0 / (2.0 * pi * 1000.0) * ratio2;

/** The other coil: 2250 ohms at 1 kHz, 200 of them in its wire. The small resistor behind it takes some of its high notes. */
constexpr double pickupHenries = 2250.0 / (2.0 * pi * 1000.0), pickupOhms = 200.0;
}

FendaReiSprings::FendaReiSprings()
    : driver (Triode (TriodeType::ecc83()), SignalPentode (PentodeType::tube6V6GT())), recovery (Triode (TriodeType::ecc83())), bias (330.0, 100.0e-6)
{
    {
        // As in PushPull the transformer disappears: "upper" is how far the anode is below its supply.
        auto& n = driver.net;
        const auto grid = n.input(), high = n.input(), powerCathode = n.input(), above = n.input();
        const auto cathodeB = n.node(), plateB = n.node(), top = n.node(), wiper = n.node(), nextGrid = n.node();
        const auto upper = n.node(), core = n.node(), end = n.node();
        n.resistor (cathodeB, n.ground, 1.5e3);                 // R14
        n.capacitor (cathodeB, n.ground, 2.2e-6);               // C37
        n.resistor (high, plateB, 100.0e3);                     // R16
        n.capacitor (plateB, top, 2.2e-9);                      // C1
        dwellTop = n.resistor (top, wiper, 250.0e3);            // R1
        dwellBottom = n.resistor (wiper, n.ground, 250.0e3);
        n.resistor (wiper, nextGrid, 100.0e3);                  // R44

        n.resistor (upper, core, primaryOhms);                  // T3
        n.inductor (core, n.ground, mainHenries);
        n.inductor (core, end, leakHenries + coilHenries);
        n.resistor (end, n.ground, coilOhms);

        n.port (grid, cathodeB);
        n.port (plateB, cathodeB);
        n.port (nextGrid, powerCathode);
        n.port (above, upper, n.ground, upper);
        n.output (end);
        n.output (plateB);
        n.output (nextGrid);
        n.output (upper);
    }

    {
        auto& n = recovery.net;
        const auto pickup = n.input(), high = n.input();
        const auto wire = n.node(), grid = n.node(), cathodeA = n.node(), plateA = n.node(), after = n.node();
        n.resistor (pickup, wire, pickupOhms);
        n.inductor (wire, grid, pickupHenries);
        n.resistor (grid, n.ground, 6.8e3);                     // R37
        n.resistor (cathodeA, n.ground, 1.5e3);                 // R41
        n.capacitor (cathodeA, n.ground, 22.0e-6);              // C41
        n.resistor (high, plateA, 100.0e3);                     // R43
        n.capacitor (plateA, after, 0.1e-6);                    // C15
        n.resistor (after, n.ground, 1.0e8);                    // what follows is not here
        n.port (grid, cathodeA);
        n.port (plateA, cathodeA);
        n.output (after);
        n.output (plateA);
    }

    driver.highVoltage = recovery.highVoltage = true;
}

void FendaReiSprings::turn (double dwell)
{
    driver.setOhms (dwellTop, 500.0e3 * (1.0 - dwell));
    driver.setOhms (dwellBottom, 500.0e3 * dwell);
}

void FendaReiSprings::setDwell (double dwell)
{
    turn (dwell);
    driver.refresh();
}

void FendaReiSprings::setTolerance (double driving, double small)
{
    driver.tolerance = driving;
    recovery.tolerance = small;
}

FendaReiSprings::Driver::Inputs FendaReiSprings::toDriver (Pair in, const Volts& v) const
{
    return { in, v.early, bias.volts, v.screens - bias.volts };
}

void FendaReiSprings::setScreen()
{
    std::get<1> (driver.devices).screen = screenNode - screenAmperes * Pair (470.0) - bias.volts;      // R70
}

void FendaReiSprings::finishDriver (const Driver::Outputs& after, Pair anodeSupply)
{
    screenAmperes = std::get<1> (driver.devices).screenCurrent (after[powerGrid] - bias.volts, anodeSupply - bias.volts - after[primary]);
    draws.screens = driver.portCurrent (3);
    draws.middle = (tap - screenNode) * Pair (1.0 / 470.0);
}

void FendaReiSprings::settle (double sampleRate, const Volts& v, double dwell)
{
    const auto rate = sampleRate / slowdown;
    turn (dwell);
    setTolerance (1.0e-9, 1.0e-9);
    setScreen();
    const auto after = driver.prepare (rate, toDriver (Pair (0.0), v));
    const auto last = recovery.prepare (rate, { Pair (0.0), v.early });
    tap = v.middle;
    finishDriver (after, v.screens);
    screenNode = screenNode + (tap - screenAmperes * Pair (470.0) - screenNode) * Pair (0.5);     // R401
    bias.settle (driver.portCurrent (2) + driver.portCurrent (3) + screenAmperes);
    draws.early = (v.early - after[plate]) * Pair (1.0 / 100.0e3) + (v.early - last[1]) * Pair (1.0 / 100.0e3);
}

void FendaReiSprings::finish (double sampleRate)
{
    const auto rate = sampleRate / slowdown;
    seconds = 1.0 / rate;
    bias.prepare (rate);
    tank.prepare (rate);
    setTolerance (2.0e-2, 2.0e-3);
    restingScreenAmperes = screenAmperes;
    restingScreenNode = screenNode;
    restingTap = tap;
    restingDraws = draws;
    reset();
}

void FendaReiSprings::reset()
{
    driver.reset();
    recovery.reset();
    tank.reset();
    bias.reset();
    collected = now = step = Pair (0.0);
    screenAmperes = restingScreenAmperes;
    screenNode = restingScreenNode;
    tap = restingTap;
    draws = restingDraws;
    phase = 0;
}

Pair FendaReiSprings::process (Pair in, const Volts& v)
{
    collected = collected + in;
    now = now + step;

    if (++phase == slowdown)
    {
        phase = 0;
        setScreen();
        driver.deviceChanged();
        const auto after = driver.process (toDriver (collected * Pair (1.0 / slowdown), v));
        tap = max (tap - draws.middle * Pair (seconds / 100.0e-6), v.middle);                          // CR9 only gives, C40 holds
        finishDriver (after, v.screens);
        screenNode = screenNode + (draws.middle - screenAmperes) * Pair (seconds / 4.7e-6);            // C401
        bias.process (driver.portCurrent (2) + driver.portCurrent (3) + screenAmperes);

        const auto last = recovery.process ({ tank.process (after[coil] * Pair (std::sqrt (ratio2) / coilOhms)), v.early });
        draws.early = (v.early - after[plate]) * Pair (1.0 / 100.0e3) + (v.early - last[1]) * Pair (1.0 / 100.0e3);
        step = (last[0] - now) * Pair (1.0 / slowdown);
        collected = Pair (0.0);
    }

    return now;
}
}
