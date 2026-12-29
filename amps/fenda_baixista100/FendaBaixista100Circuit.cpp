#include "FendaBaixista100Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // as in the other amps
constexpr NextGrid secondTube { 0.0, 50.0 }, inverterTube { 0.25, 25.0 };
constexpr Feedback fromSpeaker { -0.07 };

/** The balance pot of 10k stands in the middle, so half of it is in series with each 68k. */
constexpr LongTail<7>::Parts ofInverter { 47.0e3, 47.0e3, 470.0, 33.0e3, 330.0e3, 100.0, 820.0, 0.1e-6, 0.1e-6, 73.0e3, 1.5e3 / 2.0, 21.0e-12, -57.0, fromSpeaker, 330.0e3 };

/** Hammond 1750W, which is sold as the replacement for this amp. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 2.5, 1.31e-3, 22.8, 0.410, 4.0, 2.0e-9 };
constexpr double feedbackWinding = 4.0;

constexpr SpeakerLoad builtWith { 8.0, 6.95, 0.47e-3, 1.1e-3, 8.2, 107.6, 36.2, 5.4 };

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

FendaBaixista100Circuit::Channel::Channel (const Parts& p) : section (Triode (TriodeType::ecc83()), secondTube.device (TriodeType::ecc83())), parts (p)
{
    auto& n = section.net;
    const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
    const auto grid = n.node(), plate = n.node(), cathodeNode = n.node();
    n.resistor (in, grid, 34.0e3);                                  // two of 68k, which the input jack puts side by side
    n.capacitor (grid, plate, gridToPlate);
    n.resistor (cathodeNode, n.ground, 1.5e3);
    n.capacitor (cathodeNode, n.ground, p.cathodeFarads);
    n.resistor (high, plate, 100.0e3);

    const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), belowBass = n.node();
    n.capacitor (plate, top, p.trebleFarads);
    n.resistor (plate, slope, 100.0e3);
    n.capacitor (slope, bottom, 0.1e-6);
    n.capacitor (slope, belowBass, 0.047e-6);
    trebleTop = n.resistor (top, wiper, 125.0e3);
    trebleBottom = n.resistor (wiper, bottom, 125.0e3);
    bass = n.resistor (bottom, belowBass, 250.0e3);
    middle = n.resistor (belowBass, n.ground, p.middle > 0.0 ? p.middle : 10.0e3);

    const auto volume = n.node(), next = n.node();
    n.capacitor (wiper, volume, p.couplingFarads);
    volumeTop = n.resistor (volume, next, 500.0e3);
    volumeBottom = n.resistor (next, n.ground, 500.0e3);
    n.capacitor (next, nextPlate, secondTube.capacitance (gridToPlate) + gridToCathode);

    if (p.hasDeep)
    {
        const auto deep = n.node();
        n.capacitor (slope, deep, 0.047e-6);
        switched = n.resistor (deep, n.ground, 1.0e6);
    }
    else
        switched = n.capacitor (volume, next, 1.0e-12);

    n.port (grid, cathodeNode);
    n.port (plate, cathodeNode);
    n.port (next, nextCathode, next, n.ground);
    n.output (next);
    section.highVoltage = true;
}

void FendaBaixista100Circuit::Channel::change (const Knobs& k, bool isSwitched)
{
    pot (section, trebleTop, trebleBottom, 250.0e3, audioTaper (k.treble));
    pot (section, volumeTop, volumeBottom, 1.0e6, audioTaper (k.volume));
    section.setOhms (bass, 250.0e3 * audioTaper (k.bass));

    if (parts.middle <= 0.0)
        section.setOhms (middle, 10.0e3 * audioTaper (k.middle));

    if (parts.hasDeep)
        section.setOhms (switched, isSwitched ? 1.0 : 1.0e6);
    else
        section.setFarads (switched, isSwitched ? 120.0e-12 : 1.0e-12);
}

//==============================================================================
FendaBaixista100Circuit::FendaBaixista100Circuit()
    : normal ({ 25.0e-6, 250.0e-12, 0.047e-6, 0.0, false }), bass ({ 5.0e-6, 500.0e-12, 4.7e-9, 8.2e3, true }),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), inverterTube.device (TriodeType::ecc81())),
      inverter (TriodeType::ecc81(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 50.0e-6 }, { 100.0, 4.0, 20.0e-6 }, { 2.2e3, 0.0, 20.0e-6 }, { 10.0e3, 0.0, 20.0e-6 } } }, 447.0)
{
    draw();
}

void FendaBaixista100Circuit::draw()
{
    auto& n = second.net;
    const auto gridA = n.input(), gridB = n.input(), high = n.input(), inverterCathode = n.input(), inverterPlate = n.input(), tail = n.input();
    const auto both = n.node(), plateA = n.node(), plateB = n.node(), meeting = n.node(), top = n.node(), wiper = n.node(), next = n.node();
    n.resistor (both, n.ground, 820.0);
    n.capacitor (both, n.ground, 5.0e-6);
    n.resistor (high, plateA, 100.0e3);
    n.resistor (high, plateB, 100.0e3);
    n.resistor (plateA, meeting, 220.0e3);
    n.resistor (plateB, meeting, 220.0e3);
    n.capacitor (meeting, top, 0.022e-6);
    masterTop = n.resistor (top, wiper, 500.0e3);
    masterBottom = n.resistor (wiper, n.ground, 500.0e3);
    n.capacitor (wiper, next, 0.01e-6);
    n.resistor (next, tail, 330.0e3);
    n.capacitor (next, inverterPlate, inverterTube.capacitance (gridToPlate) + gridToCathode);

    n.port (gridA, both);
    n.port (plateA, both);
    n.port (gridB, both);
    n.port (plateB, both);
    n.port (next, inverterCathode, next, n.ground);
    n.output (next);
    n.output (both);
    n.output (plateA);
    n.output (plateB);
    second.highVoltage = output.section.highVoltage = true;

    // CBS added capacitors at the grids of the power tubes, and a little feedback from one side of them to the foot of the tail.
    inverter.draw (ofInverter);
    auto& i = inverter.section.net;
    i.capacitor (inverter.upperSide, i.ground, 2.0e-9);
    i.capacitor (inverter.lowerSide, i.ground, 2.0e-9);
    const auto between = i.node();
    i.capacitor (inverter.foot, between, 0.01e-6);
    i.resistor (between, inverter.upperSide, 220.0e3);

    output.draw (transformer, builtWith, 470.0 / 2.0);
}

void FendaBaixista100Circuit::change (const Controls& c)
{
    normal.change (c.normal, c.bright);
    bass.change (c.bass, c.deep);
    pot (second, masterTop, masterBottom, 1.0e6, audioTaper (c.master));

    // The second jack of a channel makes a divider of the two resistors at its grid. Seen from there both jacks have the same ohms.
    const auto volts = c.input == normal1 || c.input == bass1 ? 1.0 : 0.5;
    const auto intoNormal = c.input >= normal1;
    jacks.aim ({ intoNormal ? volts : 0.0, intoNormal ? 0.0 : volts });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FendaBaixista100Circuit::setControls (const Controls& c)
{
    change (c);
    normal.section.refresh();
    bass.section.refresh();
    second.refresh();
    output.section.refresh();
}

Supply<4>::Volts FendaBaixista100Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(),
             normal.section.portCurrent (1) + bass.section.portCurrent (1) + second.portCurrent (1) + second.portCurrent (3) };
}

void FendaBaixista100Circuit::setTolerance (double signal, double power)
{
    normal.section.tolerance = bass.section.tolerance = 0.25 * signal;      // their signals are the smallest
    second.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

void FendaBaixista100Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    change (c);

    const auto zero = Pair (0.0);
    auto gridA = zero, gridB = zero, grid = Pair (160.0);
    now = { { Pair (1.9), Pair (240.0) }, { Pair (1.9), Pair (240.0) }, { Pair (165.0), Pair (310.0) }, grid, zero };
    Supply<4>::Volts draws { Pair (0.06), Pair (3.0e-3), Pair (5.0e-3), Pair (5.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 20; ++round)
    {
        const auto& v = supply.volts;
        gridA = normal.section.prepare (rate, { zero, v[early], secondTube.cathode (gridA, now.normal.cathode), secondTube.plate (gridA, now.normal.plate) })[0];
        gridB = bass.section.prepare (rate, { zero, v[early], secondTube.cathode (gridB, now.bass.cathode), secondTube.plate (gridB, now.bass.plate) })[0];
        const auto after = second.prepare (rate, { gridA, gridB, v[early], inverterTube.cathode (grid, now.inverter.cathode), inverterTube.plate (grid, now.inverter.plate), now.tail });
        grid = inverter.findGrid (rate, { grid, v[late], zero, zero }, now.tail - after[nextGrid]);
        const auto split = inverter.section.prepare (rate, { grid, v[late], zero, zero });
        output.prepare (rate, split[inverter.upper], split[inverter.lower], v[anodes], v[screens]);
        now = { { after[cathode], after[normalPlate] }, { after[cathode], after[bassPlate] }, { split[inverter.cathode], split[inverter.plate] }, split[inverter.tail], zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = { { secondTube.cathode (gridA, now.normal.cathode), secondTube.plate (gridA, now.normal.plate) },
                { secondTube.cathode (gridB, now.bass.cathode), secondTube.plate (gridB, now.bass.plate) },
                { inverterTube.cathode (grid, now.inverter.cathode), inverterTube.plate (grid, now.inverter.plate) }, now.tail, zero };
    reset (c);
}

void FendaBaixista100Circuit::reset (const Controls& c)
{
    change (c);
    jacks.jump();
    normal.section.reset();
    bass.section.reset();
    second.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    now = resting;
}

Pair FendaBaixista100Circuit::process (Pair in)
{
    const auto& v = supply.volts;
    jacks.process();
    const auto gridA = normal.section.process ({ in * Pair (jacks[0]), v[early], now.normal.cathode, now.normal.plate })[0];
    const auto gridB = bass.section.process ({ in * Pair (jacks[1]), v[early], now.bass.cathode, now.bass.plate })[0];
    const auto after = second.process ({ gridA, gridB, v[early], now.inverter.cathode, now.inverter.plate, now.tail });
    const auto grid = after[nextGrid];
    const auto split = inverter.section.process ({ grid, v[late], now.feedback, Pair (0.0) });
    output.process (split[inverter.upper], split[inverter.lower], v[anodes], v[screens]);

    now = { { secondTube.cathode (gridA, after[cathode]), secondTube.plate (gridA, after[normalPlate]) },
            { secondTube.cathode (gridB, after[cathode]), secondTube.plate (gridB, after[bassPlate]) },
            { inverterTube.cathode (grid, split[inverter.cathode]), inverterTube.plate (grid, split[inverter.plate]) }, split[inverter.tail],
            fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), split[inverter.upper], split[inverter.lower]) };

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

FendaBaixista100Circuit::Rest FendaBaixista100Circuit::getRest() const
{
    const auto& v = supply.volts;
    return { { v[anodes].largest(), v[screens].largest(), v[late].largest(), v[early].largest() }, output.anodeCurrent().largest() / 4.0 };
}
}
