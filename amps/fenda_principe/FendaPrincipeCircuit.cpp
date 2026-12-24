#include "FendaPrincipeCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12;
constexpr double bias = -34.0;
constexpr NextGrid mixTube { 0.03, 50.0 };

constexpr Feedback fromSpeaker { 0.4 };

/** Hammond 1750E, sold as the replacement for Fender's 125A10B. Its data sheet gives a leakage that contradicts its own
    frequency response, so that is the one of its sister 1750H, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 8500.0, 24.0, 17.4e-3, 300.0, 0.450, 8.0, 0.5e-9 };
constexpr SpeakerLoad builtWith { 8.0, 7.19, 0.32e-3, 0.47e-3, 6.0, 94.6, 39.7, 9.3 };
}

FendaPrincipeCircuit::FendaPrincipeCircuit()
    : preamp ({ 6.8e3, 0.1e-6, 0.047e-6, 1.5e3, 25.0e-6, 0.0, 3.3e6, fenderReverb (0.002e-6, 1.5e3, 25.0e-6) }, mixTube),
      inverter (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), PentodeGrids { &PentodeType::tube6V6GT(), 1.0 }, PentodeGrids { &PentodeType::tube6V6GT(), 1.0 }),
      output (PentodeType::tube6V6GT(), 1.0),
      supply ({ { { 450.0, 0.0, 20.0e-6 }, { 1.0e3, 0.0, 20.0e-6 }, { 18.0e3, 0.0, 20.0e-6 }, { 18.0e3, 0.0, 20.0e-6 } } }, 420.0)
{
    auto& n = inverter.net;
    const auto grid = n.input(), high = n.input(), feedback = n.input(), biasNode = n.input();
    const auto cathode = n.node(), foot = n.node(), plate = n.node(), nextGrid = n.node(), cathodeB = n.node(), tail = n.node(), plateB = n.node();
    n.resistor (cathode, foot, 1.5e3);
    n.capacitor (cathode, foot, 25.0e-6);
    n.resistor (foot, n.ground, 47.0);
    n.resistor (feedback, foot, 2.7e3);
    n.resistor (high, plate, 100.0e3);
    n.capacitor (plate, nextGrid, 0.02e-6);
    n.resistor (nextGrid, tail, 1.0e6);
    n.capacitor (nextGrid, plateB, gridToPlate);
    n.resistor (cathodeB, tail, 1.0e3);
    n.resistor (tail, n.ground, 56.0e3);
    n.resistor (high, plateB, 56.0e3);

    const auto upper = n.node(), lower = n.node();
    n.capacitor (plateB, upper, 0.1e-6);
    n.capacitor (cathodeB, lower, 0.1e-6);
    n.capacitor (upper, lower, 13.0e-12);                           // the power tubes: 9 pF at each grid and 0.7 pF to its anode
    n.resistor (upper, biasNode, 220.0e3);
    n.resistor (lower, biasNode, 220.0e3);

    fromSpeaker.draw (n, feedback, upper, lower);

    n.port (grid, cathode);
    n.port (plate, cathode);
    n.port (nextGrid, cathodeB);
    n.port (plateB, cathodeB);
    n.port (upper, n.ground);
    n.port (lower, n.ground);
    n.output (upper);
    n.output (lower);
    n.output (cathode);
    n.output (plate);

    inverter.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, builtWith, 1.0);
}

void FendaPrincipeCircuit::change (const Controls& c)
{
    preamp.change (c.preamp);
    tremolo.setKnobs (c.speed, c.intensity);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FendaPrincipeCircuit::setControls (const Controls& c)
{
    change (c);
    preamp.refresh();
    output.section.refresh();
}

Supply<4>::Volts FendaPrincipeCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent() + preamp.reverbCurrent() + tremolo.current(), Pair (0.0),
             preamp.current() + inverter.portCurrent (1) + inverter.portCurrent (3) };
}

void FendaPrincipeCircuit::settle (double rate, const Controls& c)
{
    change (c);

    const auto zero = Pair (0.0);
    auto grid = zero;
    now = { Pair (1.2), Pair (150.0), zero };
    decltype (supply)::Volts draws { Pair (0.05), Pair (8.0e-3), zero, Pair (4.5e-3) };
    supply.settle (draws);

    const auto exact = 1.0e-9;
    preamp.setTolerance (exact);
    inverter.tolerance = output.section.tolerance = exact;

    for (int round = 0; round < 20; ++round)
    {
        const auto& v = supply.volts;
        grid = preamp.settle (rate, { mixTube.cathode (grid, now.mixCathode), mixTube.plate (grid, now.mixPlate), v[early], v[screens] });
        const auto after = inverter.prepare (rate, { grid, v[early], zero, Pair (bias) });
        output.prepare (rate, after[0], after[1], v[anodes], v[screens]);
        now = { after[2], after[3], zero };

        if (round % 5 == 0)
        {
            preamp.finish (rate, c.preamp, { zero, zero, v[early], v[screens] });
            tremolo.prepare (rate, c.speed, c.intensity, v[screens]);
        }

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    preamp.finish (rate, c.preamp, { zero, zero, supply.volts[early], supply.volts[screens] });
    preamp.setTolerance (2.0e-3);
    inverter.tolerance = 2.0e-3;
    output.section.tolerance = 5.0e-2;
    resting = { mixTube.cathode (grid, now.mixCathode), mixTube.plate (grid, now.mixPlate), zero };
}

void FendaPrincipeCircuit::prepare (double sampleRate, const Controls& c)
{
    supply.prepare (sampleRate);
    settle (sampleRate, c);
    reset (c);
}

void FendaPrincipeCircuit::reset (const Controls& c)
{
    change (c);
    preamp.reset (c.preamp);
    inverter.reset();
    output.reset();
    supply.reset();
    tremolo.reset();
    now = resting;
}

Pair FendaPrincipeCircuit::process (Pair in)
{
    const auto& volts = supply.volts;
    const auto grid = preamp.process (in, around());
    const auto after = inverter.process ({ grid, volts[early], now.feedback, Pair (bias) + tremolo.process (volts[screens]) });
    output.process (after[0], after[1], volts[anodes], volts[screens]);
    now = { mixTube.cathode (grid, after[2]), mixTube.plate (grid, after[3]), fromSpeaker.late (output.windingVolts (transformer.secondaryNominal), after[0], after[1]) };

    supply.process (getDraws());
    return output.speakerVolts();
}

FendaPrincipeCircuit::Rest FendaPrincipeCircuit::getRest() const
{
    const auto& v = supply.volts;
    return { { v[0].largest(), v[1].largest(), v[2].largest(), v[3].largest() }, output.anodeCurrent().largest() / 2.0 };
}
}
