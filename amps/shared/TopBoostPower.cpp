#include "TopBoostPower.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;
constexpr double gridStopper = 1.5e3, screenOhms = 100.0;      // of one power tube

/** Celestion's Blue, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 11.8, 0.4e-3, 0.9e-3, 20.0, 80.0, 90.0, 7.0 };
}

TopBoostPower::TopBoostPower (const Parts& p)
    : supply (p.supply, p.anodeVolts), parts (p),
      boost (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), inverterTube.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el84(), 2.0),
      output (PentodeType::el84(), 2.0),
      bias (p.bias)
{
    auto& n = boost.net;
    const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input(), other = n.input();
    const auto cathode = n.node(), plate = n.node(), follower = n.node();
    n.resistor (cathode, n.ground, 1.5e3);
    n.capacitor (cathode, n.ground, 25.0e-6);
    n.resistor (high, plate, 100.0e3);
    n.resistor (follower, n.ground, 56.0e3);

    const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), bassWiper = n.node();
    n.capacitor (follower, top, p.trebleFarads);
    n.resistor (follower, slope, 100.0e3);
    n.capacitor (slope, bottom, 22.0e-9);
    n.capacitor (slope, bassWiper, 22.0e-9);
    trebleTop = n.resistor (top, wiper, 500.0e3);
    trebleBottom = n.resistor (wiper, bottom, 500.0e3);
    bassTop = n.resistor (bottom, bassWiper, 500.0e3);
    bassBottom = n.resistor (bassWiper, n.ground, 500.0e3);
    n.resistor (bassWiper, n.ground, 10.0e3);

    const auto meeting = n.node(), nextGrid = n.node();
    n.resistor (wiper, meeting, p.after);
    n.resistor (meeting, other, p.other);
    n.capacitor (meeting, nextGrid, p.toInverter);
    n.resistor (nextGrid, tail, 1.0e6);
    n.capacitor (nextGrid, nextPlate, inverterTube.capacitance (gridToPlate) + gridToCathode);

    n.port (grid, cathode);
    n.port (plate, cathode);
    n.port (plate, follower);
    n.port (high, follower);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    n.output (nextGrid);
    n.output (cathode);
    n.output (plate);
    n.output (meeting);
    n.output (follower);

    // The power tubes have 10.8 pF at each grid and 0.5 pF to its anode.
    inverter.draw ({ 100.0e3, 100.0e3, 1.2e3, 47.0e3, 1.0e6, 0.0, 0.0, 0.0, p.coupling, 220.0e3, gridStopper / 2.0, 23.0e-12, 0.0 });
    auto& i = inverter.section.net;
    const auto cutNode = i.node();
    cut = i.resistor (inverter.upperSide, cutNode, 250.0e3);
    i.capacitor (cutNode, inverter.lowerSide, p.cutFarads);
    if (p.master)
        master = i.resistor (inverter.upperSide, inverter.lowerSide, 1.0e6);

    boost.highVoltage = output.section.highVoltage = true;
    output.draw (p.transformer, builtWith, screenOhms / 2.0);
}

void TopBoostPower::change (const Knobs& k, const SpeakerLoad* s)
{
    const auto treble = audioTaper (k.treble), bass = audioTaper (k.bass);
    boost.setOhms (trebleTop, 1.0e6 * (1.0 - treble));
    boost.setOhms (trebleBottom, 1.0e6 * treble);
    boost.setOhms (bassTop, 1.0e6 * bass);                          // turned up, the wiper moves towards ground
    boost.setOhms (bassBottom, 1.0e6 * (1.0 - bass));
    inverter.section.setOhms (cut, 250.0e3 * audioTaper (1.0 - k.cut));

    if (parts.master)
        inverter.section.setOhms (master, 1.0e6 * audioTaper (k.master));

    // Every tube has resistors of its own at the grid and at the screen.
    const auto perSide = k.half ? 1.0 : 2.0;
    inverter.setStoppers (gridStopper / perSide);
    output.setScreenOhms (screenOhms / perSide);
    wantedTubes = perSide;
    bias.ohms = k.half ? parts.halfOhms : parts.bias.ohms;

    if (s != nullptr && std::exchange (speaker, s) != s)
        output.connect (*s);
}

void TopBoostPower::setTubes (double perSide)
{
    tubes = perSide;
    std::get<0> (output.section.devices).count = std::get<1> (output.section.devices).count = tubes;
    std::get<2> (inverter.section.devices).count = std::get<3> (inverter.section.devices).count = tubes;
}

void TopBoostPower::refresh()
{
    boost.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

TopBoostPower::Supply::Volts TopBoostPower::getDraws (const Draws& before) const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(), boost.portCurrent (1) + boost.portCurrent (3), before[0], before[1] };
}

LongTail<4, 5>::Inputs TopBoostPower::inverterInputs (Pair grid, Pair gridB) const
{
    return { grid, supply.volts[inverterSupply], Pair (0.0), bias.volts, gridB };
}

void TopBoostPower::beginSettling (double rate, const Draws& before)
{
    supply.prepare (rate);
    bias.prepare (rate);
    gridBShare = 1.0 / (rate * parts.gridBSeconds);
    tubeStep = 1.0 / (rate * 0.02);
    setTubes (wantedTubes);
    supply.setIdle (wantedTubes < 2.0 ? parts.halfAnodeVolts : parts.anodeVolts);

    grid3 = Pair (54.0);
    now = { Pair (1.6), Pair (180.0), Pair (0.0), Pair (56.0), Pair (56.0), Pair (230.0), grid3, grid3 };
    draws = { Pair (0.16), Pair (0.018), Pair (1.3e-3), Pair (4.4e-3), before[0], before[1] };
    supply.settle (draws);
    bias.volts = Pair (10.0);
    boost.tolerance = inverter.section.tolerance = output.section.tolerance = 1.0e-9;
}

void TopBoostPower::settle (double rate, Pair grid, const Draws& before)
{
    const auto zero = Pair (0.0);
    const auto& v = supply.volts;
    const auto after = boost.prepare (rate, { grid, v[boostSupply], inverterTube.cathode (grid3, now.inverterCathode), inverterTube.plate (grid3, now.inverterPlate), now.tail, zero });
    drop = now.tail - after[0];

    grid3 = inverter.findGrid (rate, inverterInputs (grid3, grid3), drop);
    const auto afterInverter = inverter.section.prepare (rate, inverterInputs (grid3, grid3));
    output.prepare (rate, afterInverter[inverter.upper] - bias.volts, afterInverter[inverter.lower] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);
    now = { after[1], after[2], after[3], afterInverter[inverter.cathode], afterInverter[inverter.cathode], afterInverter[inverter.plate], afterInverter[inverter.tail], grid3 };

    // Less voltage means less current, which means more voltage. Going part of the way ends that soon.
    const auto found = getDraws (before);
    bias.settle (found[anodes] + found[screens]);
    for (size_t i = 0; i < draws.size(); ++i)
        draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.5);

    supply.settle (draws);
}

void TopBoostPower::finishSettling (Pair grid)
{
    boost.tolerance = inverter.section.tolerance = 2.0e-3;
    output.section.tolerance = 2.0e-2;
    resting = { firstTube.cathode (grid, now.cathode), firstTube.plate (grid, now.plate), now.meeting, inverterTube.cathode (grid3, now.inverterCathode),
                inverterTube.cathode (grid3, now.inverterCathode), inverterTube.plate (grid3, now.inverterPlate), now.tail, now.gridB };
}

void TopBoostPower::reset (const Knobs& k, const SpeakerLoad* s)
{
    change (k, s);
    setTubes (wantedTubes);
    boost.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    bias.reset();
    now = resting;
}

Pair TopBoostPower::process (Pair grid, Pair other, const Draws& before, const Pair* gridB)
{
    if (! juce::exactlyEqual (tubes, wantedTubes))
    {
        setTubes (tubes + juce::jlimit (-tubeStep, tubeStep, wantedTubes - tubes));
        inverter.section.deviceChanged();
    }

    const auto& v = supply.volts;
    const auto after = boost.process ({ grid, v[boostSupply], now.inverterCathode, now.inverterPlate, now.tail, other });
    const auto inverterGrid = after[0];
    const auto second = gridB != nullptr ? *gridB : now.gridB + (now.tail - drop - now.gridB) * Pair (gridBShare);
    const auto afterInverter = inverter.section.process (inverterInputs (inverterGrid, second));
    output.process (afterInverter[inverter.upper] - bias.volts, afterInverter[inverter.lower] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);

    now = { firstTube.cathode (grid, after[1]), firstTube.plate (grid, after[2]), after[3], inverterTube.cathode (inverterGrid, afterInverter[inverter.cathode]),
            inverterTube.cathode (second, afterInverter[inverter.cathode]), inverterTube.plate (inverterGrid, afterInverter[inverter.plate]), afterInverter[inverter.tail], second };

    const auto draw = getDraws (before);
    bias.process (draw[anodes] + draw[screens]);
    supply.process (draw);
    return output.speakerVolts();
}

TopBoostPower::Rest TopBoostPower::getRest() const
{
    Rest r;
    for (size_t i = 0; i < supplies; ++i)
        r.supply[i] = supply.volts[i].largest();

    r.cathodes = bias.volts.largest();
    r.amperesPerTube = output.anodeCurrent().largest() / (2.0 * tubes);
    return r;
}
}
