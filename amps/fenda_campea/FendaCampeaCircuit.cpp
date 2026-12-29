#include "FendaCampeaCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside a 12AX7, the rest is socket and wiring

/** The cathode of the second half has no capacitor, so it follows its grid half of the way. */
constexpr NextGrid v2 { 0.5, 25.0 };

/** Hammond 1750C, made to replace the one of this amp: 8000 ohms to 3.2. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 8000.0, 20.42, 74.48e-3, 329.7, 0.295, 3.2, 0.3e-9 };
constexpr double originalOhms = 3.2;                                // of the speaker, so also of the winding that the feedback comes from

/** One Jensen P8R, 8 ohms. */
constexpr SpeakerLoad builtWith { 8.0, 7.24, 0.223e-3, 0.268e-3, 2.56, 129.8, 23.7, 8.01 };

/** 5Y3GT: 50 volts at 125 mA, which makes 200 at one ampere. In front of it the taps for twice 275 volts of Hammond's 290AX: 297 volts
    without a load, 117 ohms for each half and 24 more from the primary. */
const Rectifier& tube5Y3()
{
    static const Rectifier tube (297.3, 141.0, 200.0);
    return tube;
}
}

FendaCampeaCircuit::FendaCampeaCircuit()
    : first (Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), SignalPentode (PentodeType::tube6V6GT())),
      supply ({ { { 1.0, 0.0, 16.0e-6 }, { 10.0e3, 0.0, 8.0e-6 }, { 22.0e3, 0.0, 8.0e-6 } } }, tube5Y3()),
      bias (470.0, 25.0e-6)
{
    draw();
}

void FendaCampeaCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), cathodeA = n.node(), plateA = n.node(), top = n.node(), nextGrid = n.node();
        fromGuitar = n.resistor (in, grid, 34.0e3);
        toGround = n.resistor (grid, n.ground, 1.0e9);
        n.capacitor (grid, plateA, gridToPlate);
        n.resistor (cathodeA, n.ground, 1.5e3);
        n.resistor (high, plateA, 100.0e3);
        n.capacitor (plateA, top, 0.02e-6);
        volumeTop = n.resistor (top, nextGrid, 0.5e6);
        volumeBottom = n.resistor (nextGrid, n.ground, 0.5e6);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathodeA);
        n.port (plateA, cathodeA);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (plateA);
    }

    {
        // As in PushPull the transformer disappears: "upper" is how far the anode is below its supply. Here that is the whole primary.
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), powerCathode = n.input(), above = n.input();
        const auto cathodeB = n.node(), plateB = n.node(), nextGrid = n.node(), upper = n.node(), core = n.node(), wire = n.node(), winding = n.node();
        const auto anodeMoves = n.copy (upper, -1.0), feedback = n.copy (winding, -1.0 / std::sqrt (transformer.primary / originalOhms));
        n.resistor (cathodeB, n.ground, 1.5e3);
        n.resistor (cathodeB, feedback, 22.0e3);
        n.resistor (high, plateB, 100.0e3);
        n.capacitor (grid, plateB, gridToPlate);
        n.capacitor (plateB, nextGrid, 0.02e-6);
        n.resistor (nextGrid, n.ground, 220.0e3);
        n.capacitor (nextGrid, n.ground, 9.0e-12);
        n.capacitor (nextGrid, anodeMoves, 0.7e-12);

        n.resistor (upper, core, transformer.primaryOhms);
        n.inductor (core, n.ground, transformer.inductance);
        n.capacitor (core, n.ground, transformer.capacitance);
        n.resistor (core, wire, transformer.secondaryOhms * transformer.primary / transformer.secondaryNominal);
        n.inductor (wire, winding, transformer.leakage);

        const auto coil = n.node(), lossy = n.node(), cone = n.node();
        coilOhms = n.resistor (winding, coil, 1.0);
        coilHenries = n.inductor (coil, lossy, 1.0);
        lossOhms = n.resistor (lossy, cone, 1.0);
        lossHenries = n.inductor (lossy, cone, 1.0);
        coneOhms = n.resistor (cone, n.ground, 1.0);
        coneFarads = n.capacitor (cone, n.ground, 1.0);
        coneHenries = n.inductor (cone, n.ground, 1.0);
        connect (builtWith);

        n.port (grid, cathodeB);
        n.port (plateB, cathodeB);
        n.port (nextGrid, powerCathode);
        n.port (above, upper, n.ground, upper);
        n.output (winding);
        n.output (cathodeB);
        n.output (plateB);
        n.output (nextGrid);
        n.output (upper);
    }

    forAll ([] (auto& section) { section.highVoltage = true; });
}

void FendaCampeaCircuit::connect (const SpeakerLoad& s)
{
    const auto scale = transformer.primary / s.nominal, omega = juce::MathConstants<double>::twoPi * s.resonance;
    second.setOhms (coilOhms, s.coil * scale);
    second.setHenries (coilHenries, s.inductance * scale);
    second.setOhms (lossOhms, s.lossOhms * scale);
    second.setHenries (lossHenries, s.lossyInductance * scale);
    second.setOhms (coneOhms, s.peakOhms * scale);
    second.setHenries (coneHenries, s.peakOhms * scale / (omega * s.quality));
    second.setFarads (coneFarads, s.quality / (omega * s.peakOhms * scale));
}

void FendaCampeaCircuit::setJacks()
{
    first.setOhms (fromGuitar, 1.0 / jacks[0]);
    first.setOhms (toGround, 1.0 / jacks[1]);
}

void FendaCampeaCircuit::turn (const Controls& c)
{
    const auto share = audioTaper (c.volume);
    first.setOhms (volumeTop, 1.0e6 * (1.0 - share));
    first.setOhms (volumeBottom, 1.0e6 * share);

    // Jack 1 has both resistors side by side. A plug in jack 2 has its own, and the other one leads to ground.
    jacks.aim (c.input == loud ? std::array { 1.0 / 34.0e3, 1.0e-9 } : std::array { 1.0 / 68.0e3, 1.0 / 68.0e3 });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        connect (*c.speaker);
}

void FendaCampeaCircuit::setControls (const Controls& c)
{
    turn (c);
    first.refresh();
    second.refresh();
}

FendaCampeaCircuit::First::Inputs FendaCampeaCircuit::toFirst (Pair in) const
{
    return { in, supply.volts[early], v2Now.cathode, v2Now.plate };
}

FendaCampeaCircuit::Second::Inputs FendaCampeaCircuit::toSecond (Pair grid) const
{
    return { grid, supply.volts[early], bias.volts, supply.volts[anode] - bias.volts };
}

void FendaCampeaCircuit::setScreen()
{
    std::get<1> (second.devices).screen = supply.volts[screen] - bias.volts;
}

void FendaCampeaCircuit::finish (const First::Outputs& before, const Second::Outputs& after)
{
    v2Now = { v2.cathode (before[0], after[cathode]), v2.plate (before[0], after[plate]) };
    plates = before[1] + after[plate];
    screenAmperes = std::get<1> (second.devices).screenCurrent (after[powerGrid] - bias.volts, supply.volts[anode] - bias.volts - after[primary]);
}

Supply<3>::Volts FendaCampeaCircuit::getDraws() const
{
    // The resistors at the anodes of V1 also charge the capacitors behind them, so the current of the tubes alone would be wrong here.
    return { second.portCurrent (3), screenAmperes, (supply.volts[early] + supply.volts[early] - plates) * Pair (1.0 / 100.0e3) };
}

Pair FendaCampeaCircuit::cathodeCurrent() const
{
    return second.portCurrent (2) + second.portCurrent (3) + screenAmperes;
}

void FendaCampeaCircuit::setTolerance (double signal, double power)
{
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    second.tolerance = power;
}

void FendaCampeaCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    bias.prepare (rate);
    jacks.prepare (rate);
    turn (c);
    jacks.jump();
    setJacks();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    v2Now = { v2.cathode (zero, Pair (1.5)), v2.plate (zero, Pair (150.0)) };
    bias.volts = Pair (18.0);
    Supply<3>::Volts draws { Pair (0.036), Pair (2.5e-3), Pair (2.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        setScreen();
        const auto before = first.prepare (rate, toFirst (zero));
        finish (before, second.prepare (rate, toSecond (before[0])));

        const auto found = getDraws();
        bias.settle (cathodeCurrent());
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.35);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-3);
    v2Resting = v2Now;
    platesResting = plates;
    screenResting = screenAmperes;
    reset (c);
}

void FendaCampeaCircuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump();
    setJacks();
    first.reset();
    second.reset();
    supply.reset();
    bias.reset();
    v2Now = v2Resting;
    plates = platesResting;
    screenAmperes = screenResting;
}

Pair FendaCampeaCircuit::process (Pair in)
{
    if (jacks.process())
    {
        setJacks();
        first.refresh();
    }

    const auto before = first.process (toFirst (in));
    setScreen();
    second.deviceChanged();
    const auto after = second.process (toSecond (before[0]));
    finish (before, after);
    bias.process (cathodeCurrent());
    supply.process (getDraws());
    return after[terminal] * Pair (-std::sqrt (16.0 / transformer.primary));
}

FendaCampeaCircuit::Rest FendaCampeaCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.cathodes = bias.volts.largest();
    r.amperesPerTube = cathodeCurrent().largest();
    return r;
}
}
