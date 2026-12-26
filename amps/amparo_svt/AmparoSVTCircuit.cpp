#include "AmparoSVTCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double openOhms = 1.0e9, closedOhms = 100.0;
constexpr double minus = -150.0, bias = -66.4;                      // volts. The second one sets 24 mA for each power tube, as Ampeg asks
constexpr double feedbackWinding = 4.0, cathodeOhms = 1.0;

// Picofarads from grid to plate and to cathode.
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 12AX7
constexpr double plate12AU7 = 1.5e-12, plate12BH7 = 2.5e-12, cathode12BH7 = 3.1e-12;

constexpr NextGrid v3a { 0.34, 9.0 }, v3b { 0.8, 12.0 }, v2b { 0.68, 18.0 }, v1 { 0.73, 20.0 }, driver { 0.38, 8.6 };
constexpr NextGrid junctionV3b { 0.7, 0.0 }, mixedNode { 0.6, 0.0 };  // the same idea for what two resistors lead to
constexpr StrongFeedback fromSpeaker { { 6.0 }, 0.2 };

/** Ampeg 320825-1, of which only the ratio is known: 372 volts at a plate make 34.6 at 4 ohms. Everything else is that of a Hammond
    1650WA, which has 1900 ohms and 280 watts, scaled. The capacitance is an estimate. The 5.1 ohms in front of each plate are in here. */
constexpr OutputTransformer transformer { 1850.0, 152.0, 3.56e-3, 32.0 + 2.0 * 5.1 / 3.0, 0.135, 4.0, 1.0e-9 };

/** One Jensen C15N, 8 ohms. */
constexpr SpeakerLoad builtWith { 8.0, 6.17, 0.406e-3, 0.943e-3, 6.9, 110.0, 16.2, 5.04 };

/** The part of the coil between the knob and each tap, the resistance of its wire, and the capacitor behind it. At 220 Hz there is none. */
struct Range { double henries, wire, farads, end; };
constexpr std::array ranges { Range { 0.77, 150.0, 0.15e-6, 1.0 }, Range { 0.31, 95.17, 0.15e-6, 220.0e3 }, Range { 0.088, 50.71, 33.0e-9, 220.0e3 } };

template <typename Section>
void turnPot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

AmparoSVTCircuit::AmparoSVTCircuit()
    : firstOne (Triode (TriodeType::ecc83()), Triode (TriodeType::tube12AU7()), v3a.device (TriodeType::tube12AU7())),
      toneOne (Triode (TriodeType::tube12AU7()), v3b.device (TriodeType::ecc83())),
      middleOne (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Triode (TriodeType::tube12AU7())),
      firstTwo (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      mixer (Triode (TriodeType::ecc83()), Triode (TriodeType::tube12AU7()), DiodePair (DiodePair::silicon, 1, 1), v1.device (TriodeType::ecc83())),
      splitter (Triode (TriodeType::ecc83()), Triode (TriodeType::tube12AU7()), driver.device (TriodeType::tube12BH7()), driver.device (TriodeType::tube12BH7())),
      sides { decltype (sides)::value_type (Triode (TriodeType::tube12BH7()), Triode (TriodeType::tube12BH7()), PentodeGrids { &PentodeType::tube6550(), 3.0 }),
              decltype (sides)::value_type (Triode (TriodeType::tube12BH7()), Triode (TriodeType::tube12BH7()), PentodeGrids { &PentodeType::tube6550(), 3.0 }) },
      output (PentodeType::tube6550(), 3.0),
      high ({ { { 105.0, 0.0, 50.0e-6 },
                { 8.2e3, 0.0, 30.0e-6 },
                { 15.0e3, 0.0, 40.0e-6 },
                { 8.2e3, 0.0, 40.0e-6, between } } }, 660.4),
      low ({ { { 417.0, 0.0, 100.0e-6 },
               { 1.0e3, 0.0, 40.0e-6 } } }, 350.0)
{
    draw();
}

AmparoSVTCircuit::Jacks AmparoSVTCircuit::drawJacks (Netlist& n, int in, int grid)
{
    const auto behind = n.node();
    Jacks jacks;
    jacks.normal = n.resistor (in, grid, 47.0e3);
    jacks.bright = n.resistor (in, behind, closedOhms);
    n.resistor (behind, grid, 100.0e3);
    n.capacitor (behind, grid, 4.7e-9);
    jacks.ground = n.resistor (grid, n.ground, 47.0e3);
    n.resistor (grid, n.ground, 5.6e6);
    return jacks;
}

AmparoSVTCircuit::Tone AmparoSVTCircuit::drawTone (Netlist& n, int from, int wiper)
{
    const auto bassIn = n.node(), bassWiper = n.node(), bassOut = n.node(), trebleIn = n.node(), trebleOut = n.node();
    Tone tone;
    n.resistor (from, bassIn, 220.0e3);
    tone.bass.upper = n.resistor (bassIn, bassWiper, 500.0e3);
    tone.bass.lower = n.resistor (bassWiper, bassOut, 500.0e3);
    n.capacitor (bassIn, bassWiper, 1.0e-9);
    n.capacitor (bassWiper, bassOut, 10.0e-9);
    n.resistor (bassOut, n.ground, 22.0e3);
    n.resistor (bassWiper, wiper, 120.0e3);
    n.capacitor (from, trebleIn, 470.0e-12);
    tone.treble.upper = n.resistor (trebleIn, wiper, 500.0e3);
    tone.treble.lower = n.resistor (wiper, trebleOut, 500.0e3);
    n.capacitor (trebleOut, n.ground, 4.7e-9);
    return tone;
}

void AmparoSVTCircuit::draw()
{
    {
        auto& n = firstOne.net;
        const auto in = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), follower = n.node();
        jacks1 = drawJacks (n, in, grid);
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (plus, plate, 220.0e3);
        n.resistor (cathode, n.ground, 3.3e3);
        n.resistor (follower, n.ground, 47.0e3);

        // Off: from a to b. Cut: only through the two capacitors. Ultra Low: through both halves of a bridge that cancels 600 Hz.
        const auto a = n.node(), b = n.node(), middleOfR = n.node(), end = n.node(), middleOfC = n.node(), foot = n.node(), nextGrid = n.node(), boosted = n.node();
        n.capacitor (follower, a, 0.1e-6);
        n.resistor (a, n.ground, 100.0e3);
        n.resistor (a, middleOfR, 150.0e3);
        n.capacitor (middleOfR, n.ground, 2.0e-9);
        n.resistor (middleOfR, end, 150.0e3);
        n.capacitor (a, middleOfC, 2.0e-9);
        n.capacitor (middleOfC, b, 2.0e-9);
        n.resistor (middleOfC, foot, 820.0e3);
        n.resistor (foot, n.ground, 68.0e3);
        flat1 = { n.resistor (a, b, closedOhms), n.resistor (b, middleOfC, closedOhms) };
        scoop1 = { n.resistor (end, b, openOhms), n.resistor (middleOfC, foot, openOhms) };

        volume1 = { n.resistor (b, nextGrid, 500.0e3), n.resistor (nextGrid, n.ground, 500.0e3) };
        n.capacitor (b, boosted, 500.0e-12);
        bright1Contact = n.resistor (boosted, nextGrid, openOhms);
        n.capacitor (nextGrid, nextPlate, v3a.capacitance (plate12AU7) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (plus, follower);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (grid);
    }

    {
        auto& n = toneOne.net;
        const auto grid = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input(), junction = n.input();
        const auto cathode = n.node(), plate = n.node(), from = n.node(), wiper = n.node(), nextGrid = n.node();
        n.resistor (plus, plate, 47.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (plate, from, 0.1e-6);
        tone1 = drawTone (n, from, wiper);
        n.capacitor (wiper, nextGrid, 10.0e-9);
        n.resistor (nextGrid, junction, 1.0e6 / (1.0 - junctionV3b.follow));
        n.capacitor (nextGrid, nextPlate, v3b.capacitance (gridToPlate));

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = middleOne.net;
        const auto grid = n.input(), plus = n.input(), mixed = n.input();
        const auto cathode = n.node(), junction = n.node(), plate = n.node(), grid4 = n.node(), cathode4 = n.node(), plate4 = n.node();
        const auto follower = n.node(), out = n.node();
        n.resistor (plus, plate, 220.0e3);
        n.resistor (cathode, junction, 560.0);
        n.resistor (junction, n.ground, 7.5e3);
        n.resistor (grid, junction, 1.0e6);
        n.capacitor (plate, grid4, 10.0e-9);
        n.resistor (grid4, n.ground, 1.0e6);
        n.capacitor (grid4, plate4, gridToPlate);
        n.resistor (plus, plate4, 470.0e3);
        n.resistor (cathode4, n.ground, 3.3e3);
        n.resistor (follower, out, 47.0e3);
        n.resistor (out, n.ground, 6.8e3);
        n.resistor (follower, cathode, 56.0e3);

        // The knob moves the coil from the cathode, where it makes more of its frequency, to the output, where it takes it away.
        const auto front = n.node(), boost = n.node(), wiper = n.node(), cut = n.node(), behind = n.node(), inside = n.node(), tap = n.node();
        n.capacitor (cathode, front, 0.68e-6);
        n.resistor (front, boost, 470.0);
        middle = { n.resistor (boost, wiper, 25.0e3), n.resistor (wiper, cut, 25.0e3) };
        n.resistor (cut, n.ground, 220.0e3);
        n.resistor (cut, behind, 620.0);
        n.capacitor (behind, out, 0.68e-6);
        coil = n.inductor (wiper, inside, ranges[1].henries);
        coilWire = n.resistor (inside, tap, ranges[1].wire);
        coilCapacitor = n.capacitor (tap, n.ground, ranges[1].farads);
        coilEnd = n.resistor (tap, n.ground, ranges[1].end);

        const auto load = n.node();
        n.capacitor (out, load, 0.1e-6);
        n.resistor (load, mixed, 100.0e3 / (1.0 - mixedNode.follow));

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (grid4, cathode4);
        n.port (plate4, cathode4);
        n.port (plate4, follower);
        n.port (plus, follower);
        n.output (out);
        n.output (cathode);
        n.output (plate);
        n.output (junction);
    }

    {
        auto& n = firstTwo.net;
        const auto in = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), from = n.node(), load = n.node(), end = n.node(), top = n.node(), nextGrid = n.node(), boosted = n.node();
        jacks2 = drawJacks (n, in, grid);
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (plus, plate, 220.0e3);
        n.resistor (cathode, n.ground, 3.3e3);
        n.capacitor (plate, from, 0.1e-6);

        // Ultra Low lets everything through and takes some of all but the lowest notes away.
        n.capacitor (from, load, 0.1e-6);
        n.resistor (load, end, 68.0e3);
        n.resistor (end, n.ground, 1.0e6);
        n.resistor (from, top, 10.0e6);
        n.capacitor (from, top, 1.0e-9);
        scoop2 = { n.resistor (from, top, closedOhms), n.resistor (end, n.ground, closedOhms) };

        volume2 = { n.resistor (top, nextGrid, 500.0e3), n.resistor (nextGrid, n.ground, 500.0e3) };
        n.capacitor (top, boosted, 500.0e-12);
        bright2Contact = n.resistor (boosted, nextGrid, openOhms);
        n.capacitor (nextGrid, nextPlate, v2b.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = mixer.net;
        const auto grid = n.input(), one = n.input(), plus = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), from = n.node(), wiper = n.node(), mixed = n.node();
        n.resistor (plus, plate, 100.0e3);
        n.resistor (cathode, n.ground, 3.3e3);
        n.capacitor (plate, from, 0.1e-6);
        tone2 = drawTone (n, from, wiper);
        n.resistor (wiper, mixed, 100.0e3);

        const auto behind = n.node(), followerGrid = n.node(), follower = n.node(), junction = n.node(), out = n.node(), nextGrid = n.node();
        n.capacitor (one, behind, 0.1e-6);
        n.resistor (behind, mixed, 100.0e3);
        n.capacitor (mixed, followerGrid, 20.0e-9);
        n.resistor (followerGrid, junction, 1.0e6);
        n.resistor (follower, junction, 1.0e3);
        n.resistor (junction, n.ground, 47.0e3);
        n.capacitor (follower, out, 0.1e-6);
        n.resistor (out, n.ground, 100.0e3);
        n.resistor (out, nextGrid, 2.0e3);
        n.resistor (nextGrid, n.ground, 470.0e3);
        n.capacitor (nextGrid, nextPlate, v1.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (followerGrid, follower);
        n.port (plus, follower);
        n.port (nextGrid, n.ground);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (mixed);
    }

    {
        auto& n = splitter.net;
        const auto grid = n.input(), plus = n.input(), feedback = n.input(), upperCathode = n.input(), lowerCathode = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), gridB = n.node(), cathodeB = n.node(), plateB = n.node(), tail = n.node();
        n.resistor (plus, plate, 220.0e3);
        n.resistor (cathode, foot, 2.2e3);
        n.resistor (foot, n.ground, 220.0);
        n.resistor (feedback, foot, 47.0e3);
        n.capacitor (feedback, foot, 120.0e-12);

        n.capacitor (plate, gridB, 0.1e-6);
        n.capacitor (gridB, n.ground, 120.0e-12 + 1.9 * plate12AU7);
        n.capacitor (plate, plateB, 20.0e-12);
        n.resistor (plus, plateB, 15.0e3);
        n.resistor (cathodeB, tail, 1.0e3);
        n.resistor (tail, n.ground, 14.0e3);                        // the balance control is set to equal halves
        n.resistor (gridB, tail, 1.0e6);

        const auto upper = n.node(), lower = n.node();
        for (const auto side : { upper, lower })
        {
            n.capacitor (side == upper ? plateB : cathodeB, side, 0.1e-6);
            n.resistor (side, n.ground, 470.0e3);
            n.capacitor (side, n.ground, driver.capacitance (plate12BH7) + (1.0 - driver.follow) * cathode12BH7);
        }

        fromSpeaker.draw (n, feedback, upper, lower);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (gridB, cathodeB);
        n.port (plateB, cathodeB);
        n.port (upper, upperCathode, upper, n.ground);
        n.port (lower, lowerCathode, lower, n.ground);
        n.output (upper);
        n.output (lower);
        n.output (cathode);
        n.output (plate);
    }

    for (auto& side : sides)
    {
        auto& n = side.net;
        const auto grid = n.input(), driverPlus = n.input(), plus = n.input(), powerCathodes = n.input();
        const auto negative = n.supply (minus), fixed = n.supply (bias);
        const auto cathode = n.node(), plate = n.node(), behind = n.node(), followerGrid = n.node(), follower = n.node(), power = n.node();
        n.resistor (driverPlus, plate, 47.0e3);
        n.resistor (cathode, n.ground, 1.8e3);
        n.capacitor (plate, behind, 47.0e-9);
        n.resistor (behind, fixed, 150.0e3);
        n.resistor (behind, followerGrid, 150.0e3);
        n.capacitor (followerGrid, n.ground, plate12BH7 + 0.1 * cathode12BH7);
        n.resistor (follower, negative, 47.0e3);
        n.resistor (follower, power, 47.0e3 / 3.0);
        n.capacitor (power, n.ground, 3.0 * (15.0e-12 + 12.0 * 0.85e-12));      // their anodes move eleven times as far

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (followerGrid, follower);
        n.port (plus, follower);
        n.port (power, powerCathodes, power, n.ground);
        n.output (power);
        n.output (cathode);
    }

    output.draw (transformer, builtWith, 22.0 / 3.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void AmparoSVTCircuit::setSwitches()
{
    const auto setJacks = [] (auto& section, const Jacks& j, double normal, double bright, double ground)
    {
        section.setOhms (j.normal, 1.0 / normal);
        section.setOhms (j.bright, bright);
        section.setOhms (j.ground, 1.0 / ground);
    };

    setJacks (firstOne, jacks1, ways[normalSiemens1], contacts[brightJack1], ways[groundSiemens1]);
    setJacks (firstTwo, jacks2, ways[normalSiemens2], contacts[brightJack2], ways[groundSiemens2]);

    for (size_t i = 0; i < 2; ++i)
    {
        firstOne.setOhms (flat1[i], contacts[through1]);
        firstOne.setOhms (scoop1[i], contacts[low1]);
        firstTwo.setOhms (scoop2[i], contacts[low2]);
    }

    firstOne.setOhms (bright1Contact, contacts[high1]);
    firstTwo.setOhms (bright2Contact, contacts[high2]);
    middleOne.setHenries (coil, contacts[henries]);
    middleOne.setOhms (coilWire, contacts[wire]);
    middleOne.setFarads (coilCapacitor, contacts[farads]);
    middleOne.setOhms (coilEnd, contacts[coilToGround]);
}

void AmparoSVTCircuit::setKnobs (const Controls& c)
{
    turnPot (firstOne, volume1.upper, volume1.lower, 1.0e6, c.one.volume);
    turnPot (firstTwo, volume2.upper, volume2.lower, 1.0e6, c.two.volume);
    turnPot (middleOne, middle.upper, middle.lower, 50.0e3, c.middle);

    // Ampeg says that both are flat in the middle. That needs a tenth there, like in every tone control of this kind.
    turnPot (toneOne, tone1.bass.upper, tone1.bass.lower, 1.0e6, audioTaper (c.one.bass, 0.1));
    turnPot (toneOne, tone1.treble.upper, tone1.treble.lower, 1.0e6, audioTaper (c.one.treble, 0.1));
    turnPot (mixer, tone2.bass.upper, tone2.bass.lower, 1.0e6, audioTaper (c.two.bass, 0.1));
    turnPot (mixer, tone2.treble.upper, tone2.treble.lower, 1.0e6, audioTaper (c.two.treble, 0.1));
}

void AmparoSVTCircuit::turn (const Controls& c)
{
    const auto contact = [] (bool closed) { return closed ? closedOhms : openOhms; };
    const auto& range = ranges[(size_t) c.range];
    const auto brightOne = c.input == bright1 || c.input == both;
    contacts.aim ({ contact (brightOne), contact (c.input == bright2), contact (c.one.bassSwitch == 0), contact (c.one.bassSwitch > 0), contact (c.one.ultraHigh),
                    contact (c.two.bassSwitch > 0), contact (c.two.ultraHigh), range.henries, range.wire, range.farads, range.end });

    // An empty normal jack connects its 47k to ground. The cable between both normal jacks goes through both of these resistors, so
    // the first grid then also sees the 5.6M of the other one.
    constexpr double none = 1.0e-9, one = 1.0 / 47.0e3;
    const auto normalOne = c.input == normal1, normalTwo = c.input == normal2, cable = c.input == both;
    ways.aim ({ brightOne || normalOne ? 1.0 : 0.0, normalOne ? one : none, normalOne ? none : cable ? 1.0 / 5.694e6 : one,
                c.input == bright2 || normalTwo ? 1.0 : 0.0, cable ? 1.0 : 0.0, normalTwo ? one : cable ? 0.5 * one : none, normalTwo || cable ? none : one });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void AmparoSVTCircuit::setControls (const Controls& c)
{
    turn (c);
    setKnobs (c);
    forAll ([] (auto& section) { section.refresh(); });
}

Supply<4>::Volts AmparoSVTCircuit::getHighDraws() const
{
    return { output.anodeCurrent(), Pair (0.0), splitter.portCurrent (1) + splitter.portCurrent (3),
             firstOne.portCurrent (1) + firstOne.portCurrent (3) + toneOne.portCurrent (1) + middleOne.portCurrent (1) + middleOne.portCurrent (3) + middleOne.portCurrent (5)
                 + firstTwo.portCurrent (1) + mixer.portCurrent (1) + mixer.portCurrent (3) };
}

Supply<2>::Volts AmparoSVTCircuit::getLowDraws() const
{
    return { output.screenCurrent() + sides[0].portCurrent (3) + sides[1].portCurrent (3), sides[0].portCurrent (1) + sides[1].portCurrent (1) };
}

void AmparoSVTCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    firstOne.tolerance = firstTwo.tolerance = 0.25 * signal;        // their signals are the smallest
    output.section.tolerance = power;
}

void AmparoSVTCircuit::prepare (double rate, const Controls& c)
{
    high.prepare (rate);
    low.prepare (rate);
    contacts.prepare (rate);
    ways.prepare (rate);
    turn (c);
    contacts.jump();
    ways.jump();
    setSwitches();
    setKnobs (c);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto w1 = zero, g4 = zero, w2 = zero, gp = zero, leak = Pair (19.7);
    std::array<Pair, 2> gd { zero, zero };
    memory = { { Pair (5.3), Pair (134.0) }, { Pair (21.0), Pair (197.0) }, { Pair (2.0), Pair (239.0) }, { Pair (1.65), Pair (203.0) },
               zero, zero, { Pair (7.3), Pair (7.3) }, zero, { Pair (0.07), Pair (0.07) } };
    Supply<4>::Volts highDraws { Pair (0.14), zero, Pair (6.8e-3), Pair (18.0e-3) };
    Supply<2>::Volts lowDraws { Pair (0.012), Pair (8.0e-3) };
    high.settle (highDraws);
    low.settle (lowDraws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto plus = high.volts[preamp];
        const auto afterV1 = firstOne.prepare (rate, { zero, plus, v3a.cathode (w1, memory.v3a.cathode), v3a.plate (w1, memory.v3a.plate) });
        w1 = afterV1[0];
        const auto afterV3a = toneOne.prepare (rate, { w1, plus, v3b.cathode (g4, memory.v3b.cathode), v3b.plate (g4, memory.v3b.plate), leak });
        g4 = afterV3a[0];
        const auto one = middleOne.prepare (rate, { g4, plus, memory.mixed });
        leak = leak + (junctionV3b.cathode (g4, one[3]) - leak) * Pair (0.3);     // at rest that tube follows less, so not all at once
        w2 = firstTwo.prepare (rate, { afterV1[1] * Pair (ways[oneToTwo]), plus, v2b.cathode (w2, memory.v2b.cathode), v2b.plate (w2, memory.v2b.plate) })[0];
        const auto mix = mixer.prepare (rate, { w2, one[0], plus, v1.cathode (gp, memory.v1.cathode), v1.plate (gp, memory.v1.plate) });
        gp = mix[0];
        const auto split = splitter.prepare (rate, { gp, high.volts[early], zero, driver.cathode (gd[0], memory.drivers[0]), driver.cathode (gd[1], memory.drivers[1]) });

        std::array<Pair, 2> power;
        for (size_t i = 0; i < 2; ++i)
        {
            gd[i] = split[i];
            const auto after = sides[i].prepare (rate, { gd[i], low.volts[drivers], low.volts[screens], memory.cathodes[i] });
            power[i] = after[0] - memory.cathodes[i];
            memory.drivers[i] = after[1];
        }

        output.prepare (rate, power[0], power[1], high.volts[anodes], low.volts[screens]);
        memory = { { afterV3a[1], afterV3a[2] }, { one[1], one[2] }, { mix[1], mix[2] }, { split[2], split[3] }, leak, mixedNode.cathode (one[0], mix[3]), memory.drivers, zero, memory.cathodes };

        const auto foundHigh = getHighDraws();
        const auto foundLow = getLowDraws();
        for (size_t i = 0; i < highDraws.size(); ++i)
            highDraws[i] = highDraws[i] + (foundHigh[i] - highDraws[i]) * Pair (0.5);
        for (size_t i = 0; i < lowDraws.size(); ++i)
            lowDraws[i] = lowDraws[i] + (foundLow[i] - lowDraws[i]) * Pair (0.5);

        high.settle (highDraws);
        low.settle (lowDraws);
        memory.cathodes.fill ((output.anodeCurrent() + output.screenCurrent()) * Pair (0.5 * cathodeOhms));
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = memory;
    resting.v3a = seen (v3a, w1, memory.v3a);
    resting.v3b = seen (v3b, g4, memory.v3b);
    resting.v2b = seen (v2b, w2, memory.v2b);
    resting.v1 = seen (v1, gp, memory.v1);
    for (size_t i = 0; i < 2; ++i)
        resting.drivers[i] = driver.cathode (gd[i], memory.drivers[i]);

    reset (c);
}

void AmparoSVTCircuit::reset (const Controls& c)
{
    turn (c);
    contacts.jump();
    ways.jump();
    setSwitches();
    setKnobs (c);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    high.reset();
    low.reset();
    memory = resting;
}

Pair AmparoSVTCircuit::process (Pair in)
{
    const auto moved = contacts.process(), changed = ways.process();
    if (moved || changed)
    {
        setSwitches();
        firstOne.refresh();
        middleOne.refresh();
        firstTwo.refresh();
    }

    const auto plus = high.volts[preamp];
    const auto one = firstOne.process ({ in * Pair (ways[toOne]), plus, memory.v3a.cathode, memory.v3a.plate });
    const auto afterV3a = toneOne.process ({ one[0], plus, memory.v3b.cathode, memory.v3b.plate, memory.junction });
    const auto middleOut = middleOne.process ({ afterV3a[0], plus, memory.mixed });
    const auto two = firstTwo.process ({ in * Pair (ways[toTwo]) + one[1] * Pair (ways[oneToTwo]), plus, memory.v2b.cathode, memory.v2b.plate });
    const auto mix = mixer.process ({ two[0], middleOut[0], plus, memory.v1.cathode, memory.v1.plate });
    const auto split = splitter.process ({ mix[0], high.volts[early], memory.feedback, memory.drivers[0], memory.drivers[1] });

    std::array<Pair, 2> power;
    for (size_t i = 0; i < 2; ++i)
    {
        const auto after = sides[i].process ({ split[i], low.volts[drivers], low.volts[screens], memory.cathodes[i] });
        power[i] = after[0] - memory.cathodes[i];
        memory.drivers[i] = driver.cathode (split[i], after[1]);
    }

    const auto cathodes = (memory.cathodes[0] + memory.cathodes[1]) * Pair (0.5);
    output.process (power[0], power[1], high.volts[anodes] - cathodes, low.volts[screens] - cathodes);

    memory.v3a = { v3a.cathode (one[0], afterV3a[1]), v3a.plate (one[0], afterV3a[2]) };
    memory.v3b = { v3b.cathode (afterV3a[0], middleOut[1]), v3b.plate (afterV3a[0], middleOut[2]) };
    memory.junction = junctionV3b.cathode (afterV3a[0], middleOut[3]);
    memory.mixed = mixedNode.cathode (middleOut[0], mix[3]);
    memory.v2b = { v2b.cathode (two[0], mix[1]), v2b.plate (two[0], mix[2]) };
    memory.v1 = { v1.cathode (mix[0], split[2]), v1.plate (mix[0], split[3]) };
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), split[0], split[1]);
    for (size_t i = 0; i < 2; ++i)
        memory.cathodes[i] = (output.section.portCurrent (2 * i) + output.section.portCurrent (2 * i + 1) + sides[i].portCurrent (4)) * Pair (cathodeOhms);

    high.process (getHighDraws());
    low.process (getLowDraws());
    return Pair (0.0) - output.speakerVolts();
}

AmparoSVTCircuit::Rest AmparoSVTCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < 4; ++i)
        r.supply[i] = high.volts[i].largest();
    for (size_t i = 0; i < 2; ++i)
        r.supply[4 + i] = low.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 6.0;
    return r;
}
}
