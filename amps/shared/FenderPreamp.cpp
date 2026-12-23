#include "FenderPreamp.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // as in the other amps
constexpr NextGrid secondTube { 0.0, 50.0 };
}

FenderPreamp::FenderPreamp (const Parts& p, const NextGrid& mixTube)
    : parts (p), first (Triode (TriodeType::ecc83()), secondTube.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), mixTube.device (TriodeType::ecc83())), reverb (p.reverb)
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto gridNode = n.node(), plateNode = n.node(), cathodeNode = n.node();
        n.resistor (in, gridNode, 34.0e3);                              // two of 68k, which the input jack puts side by side
        n.capacitor (gridNode, plateNode, gridToPlate);
        n.resistor (cathodeNode, n.ground, 1.5e3);
        n.capacitor (cathodeNode, n.ground, 25.0e-6);
        n.resistor (high, plateNode, 100.0e3);

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), belowBass = n.node();
        n.capacitor (plateNode, top, 250.0e-12);
        n.resistor (plateNode, slope, 100.0e3);
        n.capacitor (slope, bottom, p.bassFarads);
        n.capacitor (slope, belowBass, p.middleFarads);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bass = n.resistor (bottom, belowBass, 250.0e3);
        middle = n.resistor (belowBass, n.ground, p.middle > 0.0 ? p.middle : 10.0e3);

        const auto nextGrid = n.node();
        volumeTop = n.resistor (wiper, nextGrid, 500.0e3);
        volumeBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        bright = n.capacitor (wiper, nextGrid, 1.0e-12);
        n.capacitor (nextGrid, nextPlate, secondTube.capacitance (gridToPlate) + gridToCathode);

        n.port (gridNode, cathodeNode);
        n.port (plateNode, cathodeNode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto gridNode = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), springs = n.input();
        const auto cathodeNode = n.node(), plateNode = n.node(), after = n.node(), nextGrid = n.node(), driver = n.node();
        n.resistor (cathodeNode, n.ground, p.cathode2);
        n.capacitor (cathodeNode, n.ground, p.cathode2Farads);
        n.resistor (high, plateNode, 100.0e3);
        n.capacitor (plateNode, after, 0.02e-6);
        n.resistor (after, nextGrid, p.mix);
        n.capacitor (after, nextGrid, 10.0e-12);
        n.capacitor (after, driver, p.reverb.coupling);             // what drives the springs is also a load
        n.resistor (driver, n.ground, p.reverb.leak);
        n.resistor (nextGrid, springs, 470.0e3);
        n.resistor (nextGrid, n.ground, p.mixLeak > 0.0 ? p.mixLeak : 1.0e12);
        n.capacitor (nextGrid, nextPlate, mixTube.capacitance (gridToPlate) + gridToCathode);

        n.port (gridNode, cathodeNode);
        n.port (plateNode, cathodeNode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathodeNode);
        n.output (plateNode);
        n.output (after);
    }

    first.highVoltage = second.highVoltage = true;
}

void FenderPreamp::change (const Knobs& k)
{
    const auto treble = audioTaper (k.treble), volume = audioTaper (k.volume);
    first.setOhms (trebleTop, 250.0e3 * (1.0 - treble));
    first.setOhms (trebleBottom, 250.0e3 * treble);
    first.setOhms (bass, 250.0e3 * audioTaper (k.bass));
    first.setOhms (volumeTop, 1.0e6 * (1.0 - volume));
    first.setOhms (volumeBottom, 1.0e6 * volume);
    first.setFarads (bright, k.bright ? 120.0e-12 : 1.0e-12);

    if (parts.middle <= 0.0)
        first.setOhms (middle, 10.0e3 * audioTaper (k.middle));

    reverb.setKnob (k.reverb);
}

void FenderPreamp::refresh()
{
    first.refresh();
    second.refresh();
}

FenderPreamp::Pair FenderPreamp::settle (double rate, const Surroundings& s)
{
    const auto zero = Pair (0.0);
    grid = first.prepare (rate, { zero, s.supply, secondTube.cathode (grid, now.cathode), secondTube.plate (grid, now.plate) })[0];
    const auto after = second.prepare (rate, { grid, s.supply, s.mixCathode, s.mixPlate, zero });
    now = { after[cathode], after[plate] };
    restingSend = after[send];
    return after[mixGrid];
}

void FenderPreamp::finish (double rate, const Knobs& k, const Surroundings& s)
{
    resting = { secondTube.cathode (grid, now.cathode), secondTube.plate (grid, now.plate) };
    reverb.prepare (rate, restingSend, s.reverbSupply, s.supply, k.reverb);
}

void FenderPreamp::reset (const Knobs& k)
{
    change (k);
    first.reset();
    second.reset();
    reverb.reset();
    now = resting;
    wet = Pair (0.0);
}

FenderPreamp::Pair FenderPreamp::process (Pair in, const Surroundings& s)
{
    const auto volts = first.process ({ in, s.supply, now.cathode, now.plate })[0];
    const auto after = second.process ({ volts, s.supply, s.mixCathode, s.mixPlate, wet });
    now = { secondTube.cathode (volts, after[cathode]), secondTube.plate (volts, after[plate]) };
    wet = reverb.process (after[send], s.reverbSupply, s.supply);
    return after[mixGrid];
}
}
