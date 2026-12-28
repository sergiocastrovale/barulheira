#include "LesmaPower.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
/** Tube Amp Doctor sells one for this amp with 3800 ohms and a winding for 16 ohms with a centre. Everything else is that of a
    Hammond 1750N, which has 3200 ohms and about the same power, scaled. The capacitance is an estimate. */
constexpr OutputTransformer real { 3800.0, 21.7, 15.9e-3, 100.8, 0.770, 16.0, 1.3e-9 };

/** Turns of one half of the speaker's winding for each one of one half of the primary: the square root of 16 / 3800. */
constexpr double turns = 0.0648886;

/** The current of a tube runs through both, as if the primary had that many more turns. The cathode gets its share of that. */
constexpr double whole = 1.0 + turns, atCathode = turns / whole;
constexpr OutputTransformer transformer { real.primary * whole * whole, real.inductance * whole * whole, real.leakage * whole * whole, real.primaryOhms,
                                          real.secondaryOhms, real.secondaryNominal, real.capacitance / (whole * whole) };

/** A speaker of 15 inches up to 800 Hz and a horn above, both 16 ohms. No data, so these are estimates: a resonance in the box, and not much of a coil,
    because the horn takes over where it would matter. */
constexpr SpeakerLoad speaker { 16.0, 12.5, 0.10e-3, 0.3e-3, 10.0, 55.0, 60.0, 5.0 };

/** The 0C3 in front of the screens. It keeps 105 volts for itself, whatever current runs through it. */
constexpr double glowTube = 105.0;

/** How the cathodes follow the grids, see StrongFeedback. */
constexpr StrongFeedback toCathodes { { 0.22 }, 0.5 };
}

LesmaPower::LesmaPower()
    : driver (Triode (TriodeType::tube12AU7()), Triode (TriodeType::tube12AU7()), Grids { &PentodeType::tube6550(), 1.0 }, Grids { &PentodeType::tube6550(), 1.0 }),
      output (PentodeType::tube6550(), 1.0),
      supply ({ { { 60.0, 0.0, 30.0e-6 }, { 25.0, 1.0, 30.0e-6 }, { 470.0, 0.0, 30.0e-6 }, { 10.0e3, 0.0, 10.0e-6 } } }, 424.0),
      bias (150.0, 200.0e-6)
{
    draw();
}

void LesmaPower::draw()
{
    auto& n = driver.net;
    const auto in = n.input(), high = n.input(), upperCathode = n.input(), lowerCathode = n.input(), upperAnode = n.input(), lowerAnode = n.input();
    const auto wiper = n.node(), cathodes = n.node(), plateA = n.node(), plateB = n.node(), gridB = n.node(), upperGrid = n.node(), lowerGrid = n.node();
    volumeTop = n.resistor (in, wiper, 5.0e3);
    volumeBottom = n.resistor (wiper, n.ground, 5.0e3);
    n.resistor (cathodes, n.ground, 820.0);
    n.resistor (high, plateA, 56.0e3);
    n.resistor (high, plateB, 56.0e3);

    n.capacitor (plateA, upperGrid, 0.1e-6);
    n.resistor (upperGrid, gridB, 220.0e3);
    n.resistor (gridB, n.ground, 18.0e3);
    n.capacitor (plateB, lowerGrid, 0.1e-6);
    n.resistor (lowerGrid, n.ground, 220.0e3);

    for (const auto& [grid, anode] : { std::pair (upperGrid, upperAnode), std::pair (lowerGrid, lowerAnode) })
    {
        const auto between = n.node();
        n.resistor (anode, between, 56.0e3);
        n.capacitor (between, grid, 100.0e-12);
    }

    toCathodes.draw (n, upperCathode, upperGrid, lowerGrid);
    toCathodes.draw (n, lowerCathode, lowerGrid, upperGrid);

    n.port (wiper, cathodes);
    n.port (plateA, cathodes);
    n.port (gridB, cathodes);
    n.port (plateB, cathodes);
    n.port (upperGrid, upperCathode, upperGrid, n.ground);
    n.port (lowerGrid, lowerCathode, lowerGrid, n.ground);
    n.output (upperGrid);
    n.output (lowerGrid);
    n.output (cathodes);
    n.output (plateA);

    output.draw (transformer, speaker, 1.0);
    output.setTap (atCathode);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void LesmaPower::turn (const Controls& c)
{
    driver.setOhms (volumeTop, 10.0e3 * (1.0 - c.volume));
    driver.setOhms (volumeBottom, 10.0e3 * c.volume);
}

void LesmaPower::setControls (const Controls& c)
{
    turn (c);
    driver.refresh();
}

Supply<4>::Volts LesmaPower::getDraws() const
{
    return { Pair (0.0), output.anodeCurrent(), output.screenCurrent(), driver.portCurrent (1) + driver.portCurrent (3) };
}

Pair LesmaPower::cathodeCurrent() const
{
    return output.anodeCurrent() + output.screenCurrent() + driver.portCurrent (4) + driver.portCurrent (5);
}

void LesmaPower::setTolerance (double signal, double power)
{
    driver.tolerance = signal;
    output.section.tolerance = power;
}

void LesmaPower::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    bias.prepare (rate);
    turn (c);

    bias.volts = Pair (25.0);
    Supply<4>::Volts draws { Pair (0.0), Pair (0.16), Pair (8.0e-3), Pair (5.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = supply.volts;
        const auto glow = Pair (glowTube);
        const auto after = driver.prepare (rate, { Pair (0.0), v[early] - glow, bias.volts, bias.volts, v[anodes], v[anodes] });
        output.prepare (rate, after[upper] - bias.volts, after[lower] - bias.volts, v[anodes] - bias.volts, v[screens] - glow - bias.volts);
        rest = { after[cathode].largest(), after[plate].largest() };

        // Less voltage means less current, which means more voltage. So only a part of the way.
        const auto found = getDraws();
        bias.settle (cathodeCurrent());
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.35);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 2.0e-2);
    reset (c);
}

void LesmaPower::reset (const Controls& c)
{
    turn (c);
    driver.reset();
    output.reset();
    supply.reset();
    bias.reset();
    late = anodeSwing = Pair (0.0);
    last = {};
}

Pair LesmaPower::process (Pair in)
{
    const auto& v = supply.volts;
    const auto glow = Pair (glowTube);
    const auto after = driver.process ({ in, v[early] - glow, bias.volts + late, bias.volts - late, v[anodes] - anodeSwing, v[anodes] + anodeSwing });
    const auto cathodeSwing = late + (after[upper] - after[lower]) * Pair (toCathodes.gain);
    output.process (after[upper] - bias.volts - cathodeSwing, after[lower] - bias.volts + cathodeSwing, v[anodes] - bias.volts, v[screens] - glow - bias.volts);

    // The winding for 16 ohms goes from one cathode to the other. Its wire is between them and the speaker.
    const auto volts = output.windingVolts (16.0), winding = volts * Pair (1.0 + real.secondaryOhms / real.secondaryNominal);
    late = toCathodes.late (last, winding * Pair (0.5), after[upper], after[lower]);
    anodeSwing = winding * Pair (0.5 / turns);
    bias.process (cathodeCurrent());
    supply.process (getDraws());
    return volts;
}

LesmaPower::Rest LesmaPower::getRest() const
{
    const auto& v = supply.volts;
    return { v[anodes].largest(), v[screens].largest() - glowTube, v[early].largest() - glowTube, rest[0], rest[1], bias.volts.largest(),
             (output.anodeCurrent() + output.screenCurrent()).largest() / 2.0 };
}
}
