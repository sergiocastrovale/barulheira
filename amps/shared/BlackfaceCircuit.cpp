#include "BlackfaceCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;
constexpr NextGrid mixTube { 0.0, 100.0 }, inverterTube { 0.25, 35.0 };

/** Two 8 ohm speakers or one, it is the same after the transformer. */
constexpr SpeakerLoad builtWith { 8.0, 6.95, 0.47e-3, 1.1e-3, 8.2, 107.6, 36.2, 5.4 };
}

BlackfaceCircuit::BlackfaceCircuit (const Parts& p)
    : parts (p), preamp (p.preamp, mixTube), normal (p.normal),
      mix (Triode (TriodeType::ecc83()), Load(), inverterTube.device (TriodeType::ecc81())),
      inverter (TriodeType::ecc81(), *p.tube, p.tubesPerSide),
      output (*p.tube, p.tubesPerSide),
      supply (p.rectifier != nullptr ? Supply<4> (p.supply, *p.rectifier) : Supply<4> (p.supply, p.anodeVolts))
{
    auto& n = mix.net;
    const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input(), other = n.input();
    const auto cathode = n.node(), plate = n.node(), after = n.node(), wiper = n.node(), meeting = n.node(), nextGrid = n.node();
    n.resistor (cathode, n.ground, 820.0);
    n.capacitor (cathode, n.ground, 25.0e-6);
    n.resistor (cathode, n.supply (p.springVolts), p.springOhms);
    n.resistor (high, plate, 100.0e3);
    n.capacitor (plate, after, 0.1e-6);
    intensityTop = n.resistor (after, wiper, 25.0e3);
    intensityBottom = n.resistor (wiper, n.ground, 25.0e3);
    n.resistor (after, meeting, 220.0e3);
    n.resistor (meeting, other, FenderNormalChannel::mixOhms);
    n.capacitor (meeting, nextGrid, 1.0e-9);
    n.resistor (nextGrid, tail, 1.0e6);
    n.capacitor (nextGrid, nextPlate, inverterTube.capacitance (gridToPlate) + gridToCathode);

    n.port (grid, cathode);
    n.port (plate, cathode);
    n.port (wiper, n.ground);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    n.output (nextGrid);
    n.output (cathode);
    n.output (plate);
    n.output (meeting);

    std::get<1> (mix.devices).siemens = Pair (0.0);
    mix.highVoltage = output.section.highVoltage = true;
    inverter.draw (p.inverter);
    output.draw (p.transformer, builtWith, p.screen / p.tubesPerSide);
}

void BlackfaceCircuit::change (const Controls& c)
{
    preamp.change (c.preamp);
    tremolo.setSpeed (c.speed);

    normal.change (c.normal);

    // The second jack of a channel makes a divider of the two resistors at its grid. Seen from there both jacks have the same ohms.
    const auto volts = c.input == vibrato1 || c.input == normal1 ? 1.0 : 0.5;
    const auto intoNormal = parts.normal && c.input <= normal2;
    jacks.aim ({ intoNormal ? 0.0 : volts, intoNormal ? volts : 0.0 });

    const auto share = 1.0 - audioTaper (1.0 - c.intensity);        // a reverse audio pot
    mix.setOhms (intensityTop, 50.0e3 * (1.0 - share));
    mix.setOhms (intensityBottom, 50.0e3 * share);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void BlackfaceCircuit::setControls (const Controls& c)
{
    change (c);
    preamp.refresh();
    normal.refresh();
    mix.refresh();
    output.section.refresh();
}

Supply<4>::Volts BlackfaceCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent() + preamp.reverbCurrent() + tremolo.current(), inverter.current(),
             preamp.current() + normal.current() + mix.portCurrent (1) };
}

void BlackfaceCircuit::settle (double rate, const Controls& c)
{
    change (c);
    std::get<1> (mix.devices).siemens = Pair (0.0);

    const auto zero = Pair (0.0);
    auto mixGrid = zero, grid = Pair (95.0);
    now = { Pair (1.5), Pair (240.0), zero, Pair (100.0), Pair (240.0), grid, zero };
    decltype (supply)::Volts draws { Pair (0.035 * 2.0 * parts.tubesPerSide), Pair (6.0e-3), Pair (5.0e-3), Pair (9.0e-3) };
    supply.settle (draws);

    const auto exact = 1.0e-9;
    preamp.setTolerance (exact);
    normal.setTolerance (exact);
    mix.tolerance = inverter.section.tolerance = output.section.tolerance = exact;

    for (int round = 0; round < 20; ++round)
    {
        const auto& v = supply.volts;
        mixGrid = preamp.settle (rate, { mixTube.cathode (mixGrid, now.mixCathode), mixTube.plate (mixGrid, now.mixPlate), v[early], v[screens] });
        normal.settle (rate, v[early]);
        const auto afterMix = mix.prepare (rate, { mixGrid, v[early], inverterTube.cathode (grid, now.inverterCathode), inverterTube.plate (grid, now.inverterPlate), now.tail, zero });

        grid = inverter.findGrid (rate, { grid, v[late], zero, zero }, now.tail - afterMix[0]);
        const auto afterInverter = inverter.section.prepare (rate, { grid, v[late], zero, zero });
        output.prepare (rate, afterInverter[inverter.upper], afterInverter[inverter.lower], v[anodes], v[screens]);
        restingMixCathode = afterMix[1];
        now = { afterMix[1], afterMix[2], zero, afterInverter[inverter.cathode], afterInverter[inverter.plate], afterInverter[inverter.tail], zero };

        if (round % 5 == 0)
        {
            preamp.finish (rate, c.preamp, { zero, zero, v[early], v[screens] });
            tremolo.prepare (rate, c.speed, v[screens]);
        }

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    preamp.finish (rate, c.preamp, { zero, zero, supply.volts[early], supply.volts[screens] });
    preamp.setTolerance (2.0e-3);
    normal.finish();
    normal.setTolerance (2.0e-3);
    mix.tolerance = inverter.section.tolerance = 2.0e-3;
    output.section.tolerance = 5.0e-2;
    resting = { mixTube.cathode (mixGrid, now.mixCathode), mixTube.plate (mixGrid, now.mixPlate), zero, inverterTube.cathode (grid, now.inverterCathode),
                inverterTube.plate (grid, now.inverterPlate), now.tail, zero };
}

void BlackfaceCircuit::prepare (double sampleRate, const Controls& c)
{
    supply.prepare (sampleRate);
    jacks.prepare (sampleRate);
    settle (sampleRate, c);
    reset (c);
}

void BlackfaceCircuit::reset (const Controls& c)
{
    change (c);
    std::get<1> (mix.devices).siemens = Pair (0.0);
    jacks.jump();
    preamp.reset (c.preamp);
    normal.reset();
    mix.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    tremolo.reset();
    now = resting;
    mixCathode = restingMixCathode;
}

Pair BlackfaceCircuit::process (Pair in)
{
    const auto& volts = supply.volts;

    if (tremolo.process (volts[screens]))
    {
        std::get<1> (mix.devices).siemens = Pair (tremolo.getSiemens());
        mix.deviceChanged();
    }

    jacks.process();
    const auto mixGrid = preamp.process (in * Pair (jacks[0]), around(), normal.getCathode(), mixCathode - restingMixCathode);
    const auto other = normal.process (in * Pair (jacks[1]), volts[early], now.meeting, preamp.getCathode());
    const auto afterMix = mix.process ({ mixGrid, volts[early], now.inverterCathode, now.inverterPlate, now.tail, other });
    const auto grid = afterMix[0];
    mixCathode = afterMix[1];
    const auto afterInverter = inverter.section.process ({ grid, volts[late], now.feedback, Pair (0.0) });
    output.process (afterInverter[inverter.upper], afterInverter[inverter.lower], volts[anodes], volts[screens]);

    now = { mixTube.cathode (mixGrid, afterMix[1]), mixTube.plate (mixGrid, afterMix[2]), afterMix[3], inverterTube.cathode (grid, afterInverter[inverter.cathode]),
            inverterTube.plate (grid, afterInverter[inverter.plate]), afterInverter[inverter.tail],
            parts.inverter.speaker.late (Pair (0.0) - output.windingVolts (parts.feedbackWinding), afterInverter[inverter.upper], afterInverter[inverter.lower]) };

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BlackfaceCircuit::Rest BlackfaceCircuit::getRest() const
{
    const auto& v = supply.volts;
    return { { v[0].largest(), v[1].largest(), v[2].largest(), v[3].largest() }, output.anodeCurrent().largest() / (2.0 * parts.tubesPerSide) };
}
}
