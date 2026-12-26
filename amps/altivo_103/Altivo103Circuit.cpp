#include "Altivo103Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 16.0;                            // ohms

constexpr NextGrid v2 { 0.0, 60.0 }, v3 { 0.0, 40.0 }, v4 { 0.5, 5.0 };

/** This transformer reaches higher than any other, so the grids of the power tubes move the feedback sooner. */
constexpr StrongFeedback fromSpeaker { { -0.7 }, 0.2 };

/** Partridge TG5479. Published are 1750 ohms and a range from 3.6 Hz to 112 kHz, which make the inductances when the source has
    as many ohms as the load. The wire is that of Partridge's transformer for 200 W, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1750.0, 38.7, 4.97e-3, 28.0, 0.256, 16.0, 1.0e-9 };

/** A cabinet with four Fane Ascension F70, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 16.4, 0.99e-3, 2.31e-3, 16.4, 125.0, 164.0, 7.8 };

/** Partridge TG9302: one winding of 350 volts and four diodes. 29 ohms make the 460 volts of the drawing. */
const Rectifier& diodes()
{
    static const Rectifier bridge (350.0, 29.0, 2.5);
    return bridge;
}

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

Altivo103Circuit::Altivo103Circuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v4.device (TriodeType::ecc81())),
      inverter (TriodeType::ecc81(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 0.0, 0.0, 110.0e-6 },               // two of 220 uF in a row
                  { 100.0, 0.0, 34.4e-6 },              // two of 50 uF, for this and the next one, that stand on 220 uF together
                  { 1.0e3, 0.0, 34.4e-6 },
                  { 22.0e3, 0.0, 32.0e-6 },
                  { 10.0e3, 0.0, 16.0e-6 } } }, diodes())
{
    draw();
}

void Altivo103Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto normalGrid = n.node(), brillGrid = n.node(), nextGrid = n.node();
        jacks.draw (n, in, normalGrid, brillGrid, 68.0e3, 68.0e3);

        const auto cathodeN = n.node(), plateN = n.node(), topN = n.node(), wiperN = n.node();
        n.capacitor (normalGrid, plateN, gridToPlate);
        n.resistor (cathodeN, n.ground, 2.2e3);
        n.resistor (high, plateN, 220.0e3);
        n.capacitor (plateN, topN, 22.0e-9);
        normalTop = n.resistor (topN, wiperN, 235.0e3);
        normalBottom = n.resistor (wiperN, n.ground, 235.0e3);
        n.resistor (wiperN, nextGrid, 470.0e3);

        const auto cathodeB = n.node(), plateB = n.node(), topB = n.node(), wiperB = n.node();
        n.capacitor (brillGrid, plateB, gridToPlate);
        n.resistor (cathodeB, n.ground, 2.2e3);
        n.capacitor (cathodeB, n.ground, 47.0e-9);
        n.resistor (high, plateB, 220.0e3);
        n.capacitor (plateB, topB, 1.0e-9);
        brillTop = n.resistor (topB, wiperB, 235.0e3);
        brillBottom = n.resistor (wiperB, n.ground, 235.0e3);
        n.resistor (wiperB, nextGrid, 470.0e3);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (normalGrid, cathodeN);
        n.port (plateN, cathodeN);
        n.port (brillGrid, cathodeB);
        n.port (plateB, cathodeB);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.0e3);
        n.capacitor (cathode, n.ground, 47.0e-9);

        const auto trebleIn = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), middleNode = n.node(), bassNode = n.node(), slope = n.node();
        n.capacitor (plate, trebleIn, 1.0e-9);
        n.capacitor (trebleIn, top, 220.0e-12);
        n.resistor (trebleIn, bottom, 220.0e3);
        trebleTop = n.resistor (top, wiper, 110.0e3);
        trebleBottom = n.resistor (wiper, bottom, 110.0e3);
        n.resistor (bottom, middleNode, 22.0e3);
        middleOhms = n.resistor (middleNode, bassNode, 50.0e3);
        n.capacitor (middleNode, bassNode, 1.0e-9);
        n.resistor (plate, slope, 100.0e3);
        n.capacitor (slope, bassNode, 47.0e-9);
        n.capacitor (slope, n.ground, 47.0e-9);
        bassOhms = n.resistor (bassNode, n.ground, 235.0e3);

        const auto masterNode = n.node(), nextGrid = n.node();
        n.resistor (wiper, masterNode, 22.0e3);
        masterTop = n.resistor (masterNode, nextGrid, 110.0e3);
        masterBottom = n.resistor (nextGrid, n.ground, 110.0e3);
        n.capacitor (nextGrid, nextPlate, v3.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // The presence pot shorts the high notes of V3A to ground at one end, and those of the feedback at the other. 100 ohms below
    // its wiper keep both sides apart, so each has its own part of the pot.
    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), divider = n.node(), held = n.node(), shunt = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.resistor (high, divider, 1.0e6);
        n.resistor (divider, n.ground, 220.0e3);
        n.resistor (held, n.ground, 220.0e3);
        n.capacitor (plate, shunt, 1.0e-9);
        presenceDrive = n.resistor (shunt, n.ground, 50.0e3);
        n.capacitor (plate, nextGrid, 22.0e-9);
        n.resistor (held, nextGrid, 100.0e3);
        n.capacitor (nextGrid, nextPlate, v4.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (divider, held);
        n.port (high, held);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (held);
    }

    inverter.draw ({ 82.0e3, 91.0e3, 0.0, 22.0e3, 1.0e6, 2.2e3, 10.0e3, 0.1e-6, 47.0e-9, 100.0e3, 22.0e3 / 2.0, 17.0e-12, -38.0, fromSpeaker });
    auto& i = inverter.section.net;
    const auto zobel = i.node(), shunt = i.node();
    i.resistor (inverter.foot, zobel, 470.0);
    i.capacitor (zobel, i.ground, 10.0e-9);
    i.capacitor (inverter.foot, shunt, 0.1e-6);
    presenceFeedback = i.resistor (shunt, i.ground, 50.0e3);

    output.draw (transformer, builtWith, 100.0 / 2.0, 470.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Altivo103Circuit::turn (const Controls& c)
{
    pot (first, normalTop, normalBottom, 470.0e3, audioTaper (c.normal));
    pot (first, brillTop, brillBottom, 470.0e3, audioTaper (c.brill));
    pot (second, trebleTop, trebleBottom, 220.0e3, c.treble);
    second.setOhms (middleOhms, 100.0e3 * c.middle);
    second.setOhms (bassOhms, 470.0e3 * audioTaper (c.bass));
    pot (second, masterTop, masterBottom, 220.0e3, audioTaper (c.master));
    third.setOhms (presenceDrive, 100.0 + 100.0e3 * c.presence);
    inverter.section.setOhms (presenceFeedback, 100.0 + 100.0e3 * (1.0 - c.presence));

    jacks.turn (c.input);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Altivo103Circuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void Altivo103Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

Supply<5>::Volts Altivo103Circuit::getDraws() const
{
    // Two resistors of 220 kilohms discharge the capacitors of the first two.
    return { output.anodeCurrent() + supply.volts[anodes] * Pair (1.0 / 440.0e3),
             output.screenCurrent() + supply.volts[screens] * Pair (1.0 / 440.0e3),
             inverter.current(),
             second.portCurrent (1),
             first.portCurrent (1) + first.portCurrent (3) + third.portCurrent (1) + third.portCurrent (3) + supply.volts[early] * Pair (1.0 / 1.22e6) };
}

void Altivo103Circuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void Altivo103Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    turn (c);
    jacks.jump (first);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = zero, g4 = Pair (61.0);
    memory = { { Pair (1.4), Pair (215.0) }, { Pair (1.6), Pair (218.0) }, { Pair (66.0), Pair (330.0) }, zero, {} };
    Supply<5>::Volts draws { Pair (0.16), Pair (2.0e-2), Pair (2.8e-3), Pair (1.4e-3), Pair (2.9e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2 = first.prepare (rate, { zero, v[early], v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate) })[0];
        const auto afterV2 = second.prepare (rate, { g2, v[middle], v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate) });
        g3 = afterV2[0];
        const auto afterV3 = third.prepare (rate, { g3, v[early], v4.cathode (g4, memory.v4.cathode), v4.plate (g4, memory.v4.plate) });
        g4 = afterV3[0];
        const auto afterV4 = inverter.section.prepare (rate, { g4, v[late], zero, zero, afterV3[3] });
        output.prepare (rate, afterV4[inverter.upper], afterV4[inverter.lower], v[anodes], v[screens]);

        memory = { { afterV2[1], afterV2[2] }, { afterV3[1], afterV3[2] }, { afterV4[inverter.cathode], afterV4[inverter.plate] }, zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v2, g2, memory.v2), seen (v3, g3, memory.v3), seen (v4, g4, memory.v4), zero, {} };
    reset (c);
}

void Altivo103Circuit::reset (const Controls& c)
{
    turn (c);
    jacks.jump (first);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair Altivo103Circuit::process (Pair in)
{
    if (jacks.process (first))
        first.refresh();

    const auto& v = supply.volts;
    const auto g2 = first.process ({ in, v[early], memory.v2.cathode, memory.v2.plate })[0];
    const auto afterV2 = second.process ({ g2, v[middle], memory.v3.cathode, memory.v3.plate });
    const auto g3 = afterV2[0];
    const auto afterV3 = third.process ({ g3, v[early], memory.v4.cathode, memory.v4.plate });
    const auto g4 = afterV3[0];
    const auto afterV4 = inverter.section.process ({ g4, v[late], memory.feedback, Pair (0.0), afterV3[3] });
    output.process (afterV4[inverter.upper], afterV4[inverter.lower], v[anodes], v[screens]);

    memory.v2 = { v2.cathode (g2, afterV2[1]), v2.plate (g2, afterV2[2]) };
    memory.v3 = { v3.cathode (g3, afterV3[1]), v3.plate (g3, afterV3[2]) };
    memory.v4 = { v4.cathode (g4, afterV4[inverter.cathode]), v4.plate (g4, afterV4[inverter.plate]) };
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), afterV4[inverter.upper], afterV4[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Altivo103Circuit::Rest Altivo103Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
