#include "Laranja120Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 16.0;                            // ohms
constexpr double bias = -37.0;                                      // volts

constexpr NextGrid v1 { 0.0, 60.0 }, v2 { 0.0, 60.0 };
/** The first triode of the inverter amplifies much more than those of other amps, and all of that is inside the feedback. So that
    part runs twice per step, which halves the delay. */
constexpr int turns = 2;
constexpr StrongFeedback fromSpeaker { { 0.05 }, 0.7 };

/** Two makers of replacements give 1800 ohms, and one of those that Matamp sold has 27 ohms of wire. The leakage is that of a
    Hammond 1750U, scaled. The inductance and the capacitance are estimates. */
constexpr OutputTransformer transformer { 1800.0, 30.0, 8.44e-3, 27.0, 0.24, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Greenbacks, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** Two windings of 180 volts in a row, which give 3 % more while they are not fully loaded, and eight diodes. 28 ohms make the
    480 volts of the drawing. */
const Rectifier& diodes()
{
    static const Rectifier bridge (370.0, 28.0, 5.0);
    return bridge;
}

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

Laranja120Circuit::Laranja120Circuit()
    : first (Triode (TriodeType::ecc83()), v1.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())),
      inverter (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), PentodeGrids { &PentodeType::el34(), 2.0 }, PentodeGrids { &PentodeType::el34(), 2.0 }),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 0.0, 0.0, 50.0e-6 },                // two of 100 uF in a row
                  { 360.0, 5.0, 16.0e-6 },              // choke, two of 32 uF in a row
                  { 33.0e3, 0.0, 16.0e-6 },
                  { 33.0e3, 0.0, 16.0e-6 } } }, diodes())
{
    draw();
}

void Laranja120Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), top = n.node();
        fromJack = n.resistor (in, grid, 68.0e3);
        toGround = n.resistor (grid, n.ground, 68.0e3);
        n.resistor (grid, n.ground, 220.0e3);
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (cathode, n.ground, 2.2e3);
        n.capacitor (cathode, n.ground, 47.0e-6);
        n.resistor (plus, plate, 220.0e3);
        n.capacitor (plate, top, 68.0e-9);

        const auto bassIn = n.node(), bassWiper = n.node(), bassOut = n.node(), trebleIn = n.node(), trebleOut = n.node(), wiper = n.node();
        n.resistor (top, bassIn, 100.0e3);
        bassTop = n.resistor (bassIn, bassWiper, 500.0e3);
        bassBottom = n.resistor (bassWiper, bassOut, 500.0e3);
        n.capacitor (bassIn, bassWiper, 2.2e-9);
        n.capacitor (bassWiper, bassOut, 22.0e-9);
        n.resistor (bassOut, n.ground, 22.0e3);
        n.resistor (bassWiper, wiper, 100.0e3);
        n.capacitor (top, trebleIn, 1.5e-9);
        trebleTop = n.resistor (trebleIn, wiper, 500.0e3);
        trebleBottom = n.resistor (wiper, trebleOut, 500.0e3);
        n.capacitor (trebleOut, n.ground, 10.0e-9);

        const auto nextGrid = n.node();
        gainTop = n.resistor (wiper, nextGrid, 500.0e3);
        gainBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        n.capacitor (wiper, nextGrid, 330.0e-12);
        n.capacitor (nextGrid, nextPlate, v1.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), arm = n.node();
        n.resistor (cathode, n.ground, 2.2e3);
        n.capacitor (cathode, n.ground, 47.0e-6);
        n.resistor (plus, plate, 220.0e3);
        n.capacitor (plate, arm, 68.0e-9);

        // Each position puts one more capacitor into the way.
        constexpr std::array<double, positions - 1> farads { 4.7e-9, 4.7e-9, 2.2e-9, 1.0e-9, 330.0e-12 };
        auto tap = n.node();
        const auto end = tap;
        taps[0] = n.resistor (arm, tap, 1.0);
        for (size_t i = 0; i < farads.size(); ++i)
        {
            const auto next = n.node();
            n.capacitor (tap, next, farads[i]);
            taps[i + 1] = n.resistor (arm, next, 1.0e9);
            tap = next;
        }

        const auto nextGrid = n.node();
        n.resistor (end, nextGrid, 100.0e3);
        n.resistor (nextGrid, n.ground, 1.0e6);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = inverter.net;
        const auto grid = n.input(), plus = n.input(), feedback = n.input(), biasNode = n.input();
        const auto cathode = n.node(), plate = n.node(), wiper = n.node(), shunt = n.node(), cathodeB = n.node(), plateB = n.node();
        n.resistor (plus, plate, 390.0e3);
        n.capacitor (plus, plate, 1.0e-9);
        n.resistor (cathode, n.ground, 1.5e3);
        n.resistor (feedback, cathode, 15.0e3);
        driveBottom = n.resistor (wiper, n.ground, 500.0);
        driveTop = n.resistor (cathode, wiper, 500.0);
        n.capacitor (wiper, shunt, 0.47e-6);
        n.resistor (shunt, n.ground, 1.0);                          // of the capacitor itself

        n.capacitor (plate, plateB, gridToPlate);
        n.capacitor (plate, cathodeB, gridToCathode);
        n.resistor (plus, plateB, 100.0e3);
        n.resistor (cathodeB, n.ground, 100.0e3);

        const auto upperSide = n.node(), lowerSide = n.node(), upper = n.node(), lower = n.node();
        n.capacitor (plateB, upperSide, 68.0e-9);
        n.capacitor (cathodeB, lowerSide, 68.0e-9);
        n.resistor (upperSide, biasNode, 220.0e3);
        n.resistor (lowerSide, biasNode, 220.0e3);
        n.resistor (upperSide, upper, 2.2e3 / 2.0);
        n.resistor (lowerSide, lower, 2.2e3 / 2.0);
        n.capacitor (upper, lower, 17.0e-12);

        fromSpeaker.draw (n, feedback, upper, lower);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, cathodeB);
        n.port (plateB, cathodeB);
        n.port (upper, n.ground);
        n.port (lower, n.ground);
        n.output (upper);
        n.output (lower);
        n.output (cathode);
        n.output (plate);
    }

    output.draw (transformer, builtWith, 1.0e3 / 2.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Laranja120Circuit::setSwitches()
{
    first.setOhms (fromJack, 1.0 / jacks[0]);
    first.setOhms (toGround, 1.0 / jacks[1]);

    for (size_t i = 0; i < positions; ++i)
        second.setOhms (taps[i], 1.0 / fac[i]);
}

void Laranja120Circuit::turn (const Controls& c)
{
    pot (first, bassTop, bassBottom, 1.0e6, audioTaper (c.bass));
    pot (first, trebleTop, trebleBottom, 1.0e6, audioTaper (c.treble));
    pot (first, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));
    pot (inverter, driveTop, driveBottom, 1.0e3, c.drive);

    // The jack for loud signals reaches the grid through both resistors. The other one uses the second as half of a divider.
    jacks.aim (c.input == high ? std::array { 1.0 / 34.0e3, 1.0e-9 } : std::array { 1.0 / 68.0e3, 1.0 / 68.0e3 });

    std::array<double, positions> closed;
    closed.fill (1.0e-9);
    closed[(size_t) c.fac] = 1.0e-2;
    fac.aim (closed);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Laranja120Circuit::setControls (const Controls& c)
{
    turn (c);
    forAll ([] (auto& section) { section.refresh(); });
}

Supply<4>::Volts Laranja120Circuit::getDraws() const
{
    return { output.anodeCurrent(),
             output.screenCurrent() + supply.volts[screens] * Pair (1.0 / 200.0e3),
             inverter.portCurrent (1) + inverter.portCurrent (3),
             first.portCurrent (1) + second.portCurrent (1) };
}

void Laranja120Circuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void Laranja120Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    fac.prepare (rate);
    turn (c);
    jacks.jump();
    fac.jump();
    setSwitches();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = zero;
    memory = { { Pair (1.3), Pair (200.0) }, { Pair (0.5), Pair (60.0) }, zero, zero, {} };
    Supply<4>::Volts draws { Pair (0.16), Pair (2.0e-2), Pair (1.4e-3), Pair (1.2e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2 = first.prepare (rate, { zero, v[early], v1.cathode (g2, memory.v1.cathode), v1.plate (g2, memory.v1.plate) })[0];
        const auto afterV1 = second.prepare (rate, { g2, v[early], v2.cathode (g3, memory.v2.cathode), v2.plate (g3, memory.v2.plate) });
        g3 = afterV1[0];
        const auto afterV2 = inverter.prepare (turns * rate, { g3, v[late], zero, Pair (bias) });
        output.prepare (turns * rate, afterV2[0], afterV2[1], v[anodes], v[screens]);

        memory = { { afterV1[1], afterV1[2] }, { afterV2[2], afterV2[3] }, g3, zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v1, g2, memory.v1), seen (v2, g3, memory.v2), g3, zero, {} };
    reset (c);
}

void Laranja120Circuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump();
    fac.jump();
    setSwitches();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair Laranja120Circuit::process (Pair in)
{
    if (const auto jack = jacks.process(), step = fac.process(); jack || step)
    {
        setSwitches();
        first.refresh();
        second.refresh();
    }

    const auto& v = supply.volts;
    const auto g2 = first.process ({ in, v[early], memory.v1.cathode, memory.v1.plate })[0];
    const auto afterV1 = second.process ({ g2, v[early], memory.v2.cathode, memory.v2.plate });
    const auto g3 = afterV1[0];
    std::array<Pair, 4> afterV2;

    for (int turn = 1; turn <= turns; ++turn)
    {
        const auto between = memory.g3 + (g3 - memory.g3) * Pair ((double) turn / turns);
        afterV2 = inverter.process ({ between, v[late], memory.feedback, Pair (bias) });
        output.process (afterV2[0], afterV2[1], v[anodes], v[screens]);
        memory.feedback = fromSpeaker.late (memory.speaker, output.windingVolts (feedbackWinding), afterV2[0], afterV2[1]);
    }

    memory.g3 = g3;
    memory.v1 = { v1.cathode (g2, afterV1[1]), v1.plate (g2, afterV1[2]) };
    memory.v2 = { v2.cathode (g3, afterV2[2]), v2.plate (g3, afterV2[3]) };

    supply.process (getDraws());
    return output.speakerVolts();
}

Laranja120Circuit::Rest Laranja120Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
