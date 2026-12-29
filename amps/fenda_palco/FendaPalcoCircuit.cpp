#include "FendaPalcoCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // as in the other amps
constexpr NextGrid inverterTube { 0.25, 35.0 };
constexpr Feedback fromSpeaker { -0.25 };

/** Both have a Bright switch, only Vibrato has a Middle knob. */
constexpr FenderChannel::Parts ofVibrato { 0.0, 0.1e-6, 0.047e-6, 120.0e-12 }, ofNormal { 6.8e3, 0.1e-6, 0.047e-6, 120.0e-12 };

constexpr LongTail<4>::Parts ofInverter { 82.0e3, 100.0e3, 470.0, 22.0e3, 1.0e6, 100.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 1.5e3 / 2.0, 21.0e-12, -52.0, fromSpeaker };

/** Hammond 1750W, sold as the replacement for Fender's 125A29A, which this amp shares with the Twin Reverb. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 2.5, 1.31e-3, 22.8, 0.410, 4.0, 2.0e-9 };
constexpr double feedbackWinding = 4.0;

constexpr SpeakerLoad builtWith { 8.0, 6.95, 0.47e-3, 1.1e-3, 8.2, 107.6, 36.2, 5.4 };
}

FendaPalcoCircuit::FendaPalcoCircuit()
    : vibrato (ofVibrato), normal (ofNormal),
      second (Triode (TriodeType::ecc83()), Load(), inverterTube.device (TriodeType::ecc81())),
      inverter (TriodeType::ecc81(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 35.0e-6 }, { 100.0, 4.0, 20.0e-6 }, { 1.0e3, 0.0, 20.0e-6 }, { 4.7e3, 0.0, 20.0e-6 } } }, 450.0),
      tremolo ({ .lampCathode = 56.0e3 })
{
    draw();
}

void FendaPalcoCircuit::draw()
{
    auto& n = second.net;
    const auto grid = n.input(), high = n.input(), inverterCathode = n.input(), inverterPlate = n.input(), tail = n.input(), other = n.input(), otherCathode = n.input();
    const auto cathodeNode = n.node(), plateNode = n.node(), after = n.node(), wiper = n.node(), both = n.node(), gridNode = n.node();
    shared.draw (n, cathodeNode, otherCathode);
    n.resistor (high, plateNode, 100.0e3);
    n.capacitor (plateNode, after, 0.1e-6);
    intensityTop = n.resistor (after, wiper, 25.0e3);
    intensityBottom = n.resistor (wiper, n.ground, 25.0e3);
    n.resistor (after, both, 220.0e3);
    n.resistor (both, other, FenderNormalChannel::mixOhms);
    n.capacitor (both, gridNode, 500.0e-12);
    n.resistor (gridNode, tail, 1.0e6);
    n.capacitor (gridNode, inverterPlate, inverterTube.capacitance (gridToPlate) + gridToCathode);

    n.port (grid, cathodeNode);
    n.port (plateNode, cathodeNode);
    n.port (wiper, n.ground);
    n.port (gridNode, inverterCathode, gridNode, n.ground);
    n.output (gridNode);
    n.output (cathodeNode);
    n.output (plateNode);
    n.output (both);

    std::get<1> (second.devices).siemens = Pair (0.0);
    second.highVoltage = output.section.highVoltage = true;
    inverter.draw (ofInverter);
    output.draw (transformer, builtWith, 470.0 / 2.0);
}

void FendaPalcoCircuit::change (const Controls& c)
{
    vibrato.change (c.vibrato);
    normal.change (c.normal);
    tremolo.setSpeed (c.speed);

    // The second jack of a channel makes a divider of the two resistors at its grid. Seen from there both jacks have the same ohms.
    const auto volts = c.input == vibrato1 || c.input == normal1 ? 1.0 : 0.5;
    const auto intoNormal = c.input <= normal2;
    jacks.aim ({ intoNormal ? 0.0 : volts, intoNormal ? volts : 0.0 });

    const auto share = 1.0 - audioTaper (1.0 - c.intensity);        // a reverse audio pot
    second.setOhms (intensityTop, 50.0e3 * (1.0 - share));
    second.setOhms (intensityBottom, 50.0e3 * share);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FendaPalcoCircuit::setControls (const Controls& c)
{
    change (c);
    vibrato.refresh();
    normal.refresh();
    second.refresh();
    output.section.refresh();
}

Supply<4>::Volts FendaPalcoCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent() + tremolo.current(), inverter.current(), vibrato.current() + second.portCurrent (1) + normal.current() };
}

void FendaPalcoCircuit::setTolerance (double signal, double power)
{
    vibrato.setTolerance (signal);
    normal.setTolerance (signal);
    second.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

void FendaPalcoCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    change (c);
    std::get<1> (second.devices).siemens = Pair (0.0);

    const auto zero = Pair (0.0);
    auto grid = Pair (95.0);
    now = { zero, Pair (100.0), Pair (240.0), grid, zero };
    Supply<4>::Volts draws { Pair (0.14), Pair (6.0e-3), Pair (5.0e-3), Pair (5.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 20; ++round)
    {
        const auto& v = supply.volts;
        const auto firstGrid = vibrato.settle (rate, v[early]);
        normal.settle (rate, v[early]);
        const auto after = shared.settle (second, rate, { firstGrid, v[early], inverterTube.cathode (grid, now.inverterCathode), inverterTube.plate (grid, now.inverterPlate), now.tail, zero, zero }, cathode);
        vibrato.follow (after[cathode], after[plate]);

        grid = inverter.findGrid (rate, { grid, v[late], zero, zero }, now.tail - after[nextGrid]);
        const auto split = inverter.section.prepare (rate, { grid, v[late], zero, zero });
        output.prepare (rate, split[inverter.upper], split[inverter.lower], v[anodes], v[screens]);
        now = { zero, split[inverter.cathode], split[inverter.plate], split[inverter.tail], zero };

        if (round % 5 == 0)
            tremolo.prepare (rate, c.speed, v[screens]);

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    vibrato.finish();
    normal.finish();
    setTolerance (2.0e-3, 5.0e-2);
    resting = { zero, inverterTube.cathode (grid, now.inverterCathode), inverterTube.plate (grid, now.inverterPlate), now.tail, zero };
    reset (c);
}

void FendaPalcoCircuit::reset (const Controls& c)
{
    change (c);
    std::get<1> (second.devices).siemens = Pair (0.0);
    jacks.jump();
    vibrato.reset();
    normal.reset();
    second.reset();
    shared.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    tremolo.reset();
    now = resting;
}

Pair FendaPalcoCircuit::process (Pair in)
{
    const auto& volts = supply.volts;

    if (tremolo.process (volts[screens]))
    {
        std::get<1> (second.devices).siemens = Pair (tremolo.getSiemens());
        second.deviceChanged();
    }

    jacks.process();
    const auto firstGrid = vibrato.process (in * Pair (jacks[0]), volts[early]);
    const auto fromVibrato = shared.with (normal.getCathode());
    const auto other = normal.process (in * Pair (jacks[1]), volts[early], now.meeting, shared);
    const auto after = second.process ({ firstGrid, volts[early], now.inverterCathode, now.inverterPlate, now.tail, other, fromVibrato });
    vibrato.follow (after[cathode], after[plate]);
    shared.volts = after[cathode];

    const auto grid = after[nextGrid];
    const auto split = inverter.section.process ({ grid, volts[late], now.feedback, Pair (0.0) });
    output.process (split[inverter.upper], split[inverter.lower], volts[anodes], volts[screens]);

    now = { after[meeting], inverterTube.cathode (grid, split[inverter.cathode]), inverterTube.plate (grid, split[inverter.plate]), split[inverter.tail],
            fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), split[inverter.upper], split[inverter.lower]) };

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

FendaPalcoCircuit::Rest FendaPalcoCircuit::getRest() const
{
    const auto& v = supply.volts;
    return { { v[anodes].largest(), v[screens].largest(), v[late].largest(), v[early].largest() }, output.anodeCurrent().largest() / 4.0 };
}
}
