#include "AmparoB15Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 3.5e-12, gridToCathode = 3.2e-12;    // 2.8 and 3.2 pF inside a 6SL7, the rest is socket and wiring
constexpr double feedbackWinding = 16.0;                            // ohms

constexpr NextGrid v1 { 0.45, 18.0 }, v3 { 0.16, 70.0 };
constexpr Feedback fromSpeaker { -0.55 };

/** Ampeg OT-208, of which only its 6500 ohms are known. The wire makes the 10 volts between supply and plates on the drawing.
    Everything else is that of a Hammond 1750H, which has 6600 ohms and about the same power, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 6500.0, 21.1, 13.3e-3, 278.0, 0.41, 8.0, 0.5e-9 };

/** One Jensen C15N, 8 ohms. */
constexpr SpeakerLoad builtWith { 8.0, 6.17, 0.406e-3, 0.943e-3, 6.9, 110.0, 16.2, 5.04 };

/** 5AR4: 46 volts at one ampere. Ampeg's PT-108 is not published, so it has the ohms of a similar one, and the volts that make the
    440 of the drawing. */
const Rectifier& tube5AR4()
{
    static const Rectifier tube (370.0, 84.0, 46.0);
    return tube;
}

template <typename Section>
void pot (Section& section, int upper, int lower, double share)
{
    section.setOhms (upper, 1.0e6 * (1.0 - share));
    section.setOhms (lower, 1.0e6 * share);
}
}

AmparoB15Circuit::AmparoB15Circuit()
    : first (Triode (TriodeType::tube6SL7()), v1.device (TriodeType::tube6SL7())),
      second (Triode (TriodeType::tube6SL7()), v3.device (TriodeType::tube6SL7())),
      inverter (Triode (TriodeType::tube6SL7()), Triode (TriodeType::tube6SL7()), PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }, PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }),
      output (PentodeType::tube6L6GC(), 1.0),
      supply ({ { { 1.0, 0.0, 40.0e-6 },
                  { 1.0e3, 0.0, 40.0e-6 },
                  { 22.0e3, 0.0, 20.0e-6, screens },
                  { 22.0e3, 0.0, 20.0e-6, screens } } }, tube5AR4()),
      bias (250.0, 50.0e-6)
{
    draw();
}

/** From behind the coupling capacitor of a channel to the grid where both channels meet. */
AmparoB15Circuit::Knobs AmparoB15Circuit::drawTone (Netlist& n, int from, int mixed)
{
    const auto bassIn = n.node(), bassWiper = n.node(), bassOut = n.node(), trebleIn = n.node(), trebleOut = n.node(), wiper = n.node();
    Knobs knobs;
    n.resistor (from, bassIn, 220.0e3);
    knobs.bassTop = n.resistor (bassIn, bassWiper, 500.0e3);
    knobs.bassBottom = n.resistor (bassWiper, bassOut, 500.0e3);
    n.capacitor (bassIn, bassWiper, 1.0e-9);
    n.capacitor (bassWiper, bassOut, 10.0e-9);
    n.resistor (bassOut, n.ground, 22.0e3);
    n.resistor (bassWiper, n.ground, 270.0e3);
    n.resistor (bassWiper, wiper, 120.0e3);
    n.capacitor (from, trebleIn, 470.0e-12);
    knobs.trebleTop = n.resistor (trebleIn, wiper, 500.0e3);
    knobs.trebleBottom = n.resistor (wiper, trebleOut, 500.0e3);
    n.capacitor (trebleOut, n.ground, 4.7e-9);
    n.resistor (wiper, mixed, 270.0e3);
    return knobs;
}

void AmparoB15Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), top = n.node(), nextGrid = n.node();
        fromJack = n.resistor (in, grid, 120.0e3);
        toGround = n.resistor (grid, n.ground, 220.0e3);
        leak = n.resistor (grid, n.ground, 5.6e6);
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (cathode, n.ground, 5.6e3);
        n.resistor (plus, plate, 470.0e3);
        n.capacitor (plate, top, 22.0e-9);
        volumeTop = n.resistor (top, nextGrid, 500.0e3);
        volumeBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        n.capacitor (nextGrid, nextPlate, v1.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), nextGrid = n.node();

        const auto channel = [&] (int from)
        {
            const auto behind = n.node();
            n.capacitor (from, behind, 22.0e-9);
            return drawTone (n, behind, nextGrid);
        };

        n.resistor (cathode, n.ground, 2.2e3);
        n.resistor (plus, plate, 220.0e3);
        inUse = channel (plate);

        // The other channel is silent, so its tube is only a resistor: 250k with what is under its cathode, beside the 220k above it.
        const auto silent = n.node();
        n.resistor (silent, n.ground, 117.0e3);
        idle = channel (silent);
        n.capacitor (nextGrid, nextPlate, v3.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = inverter.net;
        const auto grid = n.input(), plus = n.input(), feedback = n.input(), powerCathodes = n.input();
        const auto cathodeA = n.node(), plateA = n.node(), cathodes = n.node(), gridB = n.node(), plateB = n.node(), between = n.node();
        n.resistor (plus, plateA, 47.0e3);
        n.resistor (feedback, cathodeA, 10.0e3);
        n.resistor (cathodeA, cathodes, 220.0);
        n.resistor (cathodes, n.ground, 1.0e3);
        n.capacitor (cathodes, n.ground, 25.0e-6);

        n.resistor (plateA, between, 470.0e3);
        n.resistor (plateB, between, 510.0e3);
        n.capacitor (between, gridB, 22.0e-9);
        n.resistor (gridB, n.ground, 470.0e3);
        n.capacitor (gridB, plateB, gridToPlate);
        n.resistor (plus, plateB, 47.0e3);

        const auto upperSide = n.node(), lowerSide = n.node(), upper = n.node(), lower = n.node();
        n.capacitor (plateA, upperSide, 22.0e-9);
        n.capacitor (plateB, lowerSide, 22.0e-9);
        n.resistor (upperSide, n.ground, 270.0e3);
        n.resistor (lowerSide, n.ground, 270.0e3);
        n.resistor (upperSide, upper, 1.0e3);
        n.resistor (lowerSide, lower, 1.0e3);
        n.capacitor (upper, lower, 10.5e-12);                       // the power tubes

        fromSpeaker.draw (n, feedback, upper, lower);

        n.port (grid, cathodeA);
        n.port (plateA, cathodeA);
        n.port (gridB, cathodes);
        n.port (plateB, cathodes);
        n.port (upper, powerCathodes);
        n.port (lower, powerCathodes);
        n.output (upper);
        n.output (lower);
        n.output (cathodeA);
        n.output (plateA);
    }

    // The screens have no resistors of their own, only one for both.
    output.draw (transformer, builtWith, 1.0, 1.5e3);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void AmparoB15Circuit::setTone (const Knobs& knobs, const Channel& c)
{
    // Ampeg says that both are flat in the middle. That needs a tenth there, like in every tone control of this kind.
    pot (second, knobs.bassTop, knobs.bassBottom, audioTaper (c.bass, 0.1));
    pot (second, knobs.trebleTop, knobs.trebleBottom, audioTaper (c.treble, 0.1));
}

void AmparoB15Circuit::setSwitches()
{
    first.setOhms (fromJack, jacks[0]);
    first.setOhms (toGround, 1.0 / jacks[1]);
    first.setOhms (leak, 1.0 / jacks[2]);

    // While the cable moves from one channel to the other, so do the knobs.
    const auto share = jacks[3];
    const auto between = [share] (const Channel& a, const Channel& b)
    {
        const auto mix = [share] (double x, double y) { return x + (y - x) * share; };
        return Channel { mix (a.volume, b.volume), mix (a.treble, b.treble), mix (a.bass, b.bass) };
    };

    const auto used = between (channels[0], channels[1]);
    pot (first, volumeTop, volumeBottom, audioTaper (used.volume));
    setTone (inUse, used);
    setTone (idle, between (channels[1], channels[0]));
}

void AmparoB15Circuit::turn (const Controls& c)
{
    channels = c.channels;

    // With nothing in the jack for a bass, that one connects 100k to ground, in a row with its own 120k.
    // What lies in the way of the signal glides in ohms, what lies beside it in siemens. So its level changes evenly.
    constexpr double open = 1.0e-9;
    jacks.aim (c.input == guitar ? std::array { 120.0e3, 1.0 / 220.0e3, 1.0 / 5.6e6, 0.0 }
             : c.input == bass   ? std::array { 120.0e3, open, 1.0 / 5.6e6, 0.0 }
                                 : std::array { 100.0, open, 1.0 / 2.2e6, 1.0 });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void AmparoB15Circuit::setControls (const Controls& c)
{
    turn (c);
    setSwitches();
    first.refresh();
    second.refresh();
    output.section.refresh();
}

Supply<4>::Volts AmparoB15Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.portCurrent (1) + inverter.portCurrent (3),
             first.portCurrent (1) + second.portCurrent (1) + idleAmperes };
}

Pair AmparoB15Circuit::cathodeCurrent() const
{
    return output.anodeCurrent() + output.screenCurrent() + inverter.portCurrent (4) + inverter.portCurrent (5);
}

void AmparoB15Circuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void AmparoB15Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    bias.prepare (rate);
    jacks.prepare (rate);
    turn (c);
    jacks.jump();
    setSwitches();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = zero;
    memory = { { Pair (1.9), Pair (175.0) }, { Pair (3.0), Pair (290.0) }, zero };
    bias.volts = Pair (33.0);
    Supply<4>::Volts draws { Pair (0.12), Pair (9.0e-3), Pair (3.0e-3), Pair (2.6e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = supply.volts;
        g2 = first.prepare (rate, { zero, v[early], v1.cathode (g2, memory.v1.cathode), v1.plate (g2, memory.v1.plate) })[0];
        const auto afterV1 = second.prepare (rate, { g2, v[early], v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate) });
        g3 = afterV1[0];
        const auto after = inverter.prepare (rate, { g3, v[late], zero, bias.volts });
        output.prepare (rate, after[0] - bias.volts, after[1] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);

        memory = { { afterV1[1], afterV1[2] }, { after[2], after[3] }, zero };
        idleAmperes = first.portCurrent (1) + second.portCurrent (1);

        // Less voltage means less current, which means more voltage. Small steps end that soonest.
        const auto found = getDraws();
        bias.settle (cathodeCurrent());
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.35);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v1, g2, memory.v1), seen (v3, g3, memory.v3), zero };
    reset (c);
}

void AmparoB15Circuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump();
    setSwitches();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    bias.reset();
    memory = resting;
}

Pair AmparoB15Circuit::process (Pair in)
{
    if (jacks.process())
    {
        setSwitches();
        first.refresh();
        second.refresh();
    }

    const auto& v = supply.volts;
    const auto g2 = first.process ({ in, v[early], memory.v1.cathode, memory.v1.plate })[0];
    const auto afterV1 = second.process ({ g2, v[early], memory.v3.cathode, memory.v3.plate });
    const auto g3 = afterV1[0];
    const auto after = inverter.process ({ g3, v[late], memory.feedback, bias.volts });
    output.process (after[0] - bias.volts, after[1] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);

    memory = { { v1.cathode (g2, afterV1[1]), v1.plate (g2, afterV1[2]) },
               { v3.cathode (g3, after[2]), v3.plate (g3, after[3]) },
               fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), after[0], after[1]) };

    bias.process (cathodeCurrent());
    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

AmparoB15Circuit::Rest AmparoB15Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.cathodes = bias.volts.largest();
    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 2.0;
    return r;
}
}
