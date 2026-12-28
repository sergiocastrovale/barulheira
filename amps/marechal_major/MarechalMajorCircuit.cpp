#include "MarechalMajorCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double driverToPlate = 1.5e-12;                           // ECC82
constexpr double feedbackWinding = 16.0;                            // ohms
constexpr double taps = 0.4;                                        // GEC's own share for the KT88
constexpr double bias = -83.2;                                      // volts, for 40 mA in each tube, see the docs

constexpr NextGrid v2a { 0.1, 30.0 }, v3 { 0.0, 13.0 };
constexpr StrongFeedback fromSpeaker { { 4.5 }, 0.0 };

/** No data for the original, Dagnall C2008. GEC asks for 4.5 kOhm for a pair of KT88 that is used like this. Everything else is that
    of a Hammond 1650WA, which has 1900 ohms and 280 watts, scaled, as in AmparoSVTCircuit. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2250.0, 185.0, 4.33e-3, 38.9, 0.54, 16.0, 1.0e-9 };

/** A 4x12 with Celestion G12M, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };
}

MarechalMajorCircuit::MarechalMajorCircuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3.device (TriodeType::tube12AU7()), v3.device (TriodeType::tube12AU7())),
      driver (Triode (TriodeType::tube12AU7()), Triode (TriodeType::tube12AU7()), PentodeGrids { &PentodeType::kt88(), 2.0 }, PentodeGrids { &PentodeType::kt88(), 2.0 }),
      output (PentodeType::kt88(), 2.0),
      supply ({ { { 60.0, 0.0, 187.5e-6 },              // mains transformer, two of 375 uF in a row
                  { 1.8e3, 0.0, 100.0e-6 },             // two of 200 uF in a row
                  { 25.0e3, 0.0, 50.0e-6 },
                  { 10.0e3, 0.0, 50.0e-6 } } }, 600.0)
{
    draw();
}

void MarechalMajorCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid1 = n.node(), grid2 = n.node();
        jacks.draw (n, in, grid1, grid2, 68.0e3);

        const auto cathode1 = n.node(), plate1 = n.node(), hot1 = n.node(), wiper1 = n.node();
        n.capacitor (grid1, plate1, gridToPlate);
        n.resistor (high, plate1, 100.0e3);
        n.resistor (cathode1, n.ground, 2.7e3);
        n.capacitor (cathode1, n.ground, 0.68e-6);
        n.capacitor (plate1, hot1, 0.0022e-6);
        top1 = n.resistor (hot1, wiper1, 500.0e3);                  // Loudness 1
        bottom1 = n.resistor (wiper1, n.ground, 500.0e3);

        const auto cathode2 = n.node(), plate2 = n.node(), hot2 = n.node(), wiper2 = n.node(), nextGrid = n.node();
        n.capacitor (grid2, plate2, gridToPlate);
        n.resistor (high, plate2, 100.0e3);
        n.resistor (cathode2, n.ground, 820.0);
        n.capacitor (cathode2, n.ground, 250.0e-6);
        n.capacitor (plate2, hot2, 0.022e-6);
        top2 = n.resistor (hot2, wiper2, 500.0e3);                  // Loudness 2
        bottom2 = n.resistor (wiper2, n.ground, 500.0e3);

        n.resistor (wiper1, nextGrid, 470.0e3);
        n.capacitor (wiper1, nextGrid, 500.0e-12);
        n.resistor (wiper2, nextGrid, 470.0e3);
        n.capacitor (nextGrid, nextPlate, v2a.capacitance (gridToPlate) + gridToCathode);

        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = tone.net;
        const auto grid = n.input(), high = n.input(), feedback = n.input(), nextCathode = n.input(), nextPlateA = n.input(), nextPlateB = n.input();
        const auto cathode = n.node(), foot = n.node(), wiper = n.node(), plate = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, foot, 470.0);
        n.capacitor (cathode, foot, 25.0e-6);
        n.resistor (foot, n.ground, 470.0);
        n.resistor (foot, feedback, 47.0e3);
        presenceTop = n.resistor (foot, wiper, 2.5e3);
        presenceBottom = n.resistor (wiper, n.ground, 2.5e3);
        n.capacitor (wiper, n.ground, 0.68e-6);

        const auto top = n.node(), trebleWiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node(), scoop = n.node();
        n.capacitor (plate, top, 500.0e-12);
        trebleTop = n.resistor (top, trebleWiper, 125.0e3);
        trebleBottom = n.resistor (trebleWiper, bottom, 125.0e3);
        n.resistor (plate, slope, 33.0e3);
        n.capacitor (slope, bottom, 0.022e-6);
        n.capacitor (slope, scoop, 0.022e-6);
        bass = n.resistor (bottom, middle, 500.0e3);
        middleTop = n.resistor (middle, scoop, 12.5e3);
        middleBottom = n.resistor (scoop, n.ground, 12.5e3);

        const auto splitGrid = n.node(), splitCathode = n.node(), splitFoot = n.node(), splitPlate = n.node(), gridA = n.node(), gridB = n.node();
        n.capacitor (trebleWiper, splitGrid, 0.022e-6);
        n.resistor (splitGrid, splitFoot, 1.0e6);
        n.capacitor (splitGrid, splitPlate, gridToPlate);
        n.resistor (high, splitPlate, 100.0e3);
        n.resistor (splitCathode, splitFoot, 2.7e3);
        n.resistor (splitFoot, n.ground, 100.0e3);
        n.capacitor (splitPlate, gridA, 0.047e-6);
        n.capacitor (splitFoot, gridB, 0.047e-6);
        n.resistor (gridA, n.ground, 270.0e3);
        n.resistor (gridB, n.ground, 270.0e3);
        n.capacitor (gridA, nextPlateA, v3.capacitance (driverToPlate) + gridToCathode);
        n.capacitor (gridB, nextPlateB, v3.capacitance (driverToPlate) + gridToCathode);

        fromSpeaker.draw (n, feedback, gridA, gridB);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (splitGrid, splitCathode);
        n.port (splitPlate, splitCathode);
        n.port (gridA, nextCathode, gridA, n.ground);
        n.port (gridB, nextCathode, gridB, n.ground);
        n.output (gridA);
        n.output (gridB);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = driver.net;
        const auto gridA = n.input(), gridB = n.input(), high = n.input(), leaks = n.supply (bias);
        const auto cathode = n.node(), plateA = n.node(), plateB = n.node(), upperSide = n.node(), lowerSide = n.node(), upperGrids = n.node(), lowerGrids = n.node();
        n.resistor (cathode, n.ground, 1.5e3);
        n.resistor (high, plateA, 47.0e3);
        n.resistor (high, plateB, 47.0e3);
        n.capacitor (plateA, upperSide, 0.047e-6);
        n.capacitor (plateB, lowerSide, 0.047e-6);
        n.resistor (upperSide, leaks, 68.0e3);
        n.resistor (lowerSide, leaks, 68.0e3);
        n.resistor (upperSide, upperGrids, 5.6e3 / 2.0);
        n.resistor (lowerSide, lowerGrids, 5.6e3 / 2.0);
        // Two tubes on each side. Each has 9.3 pF at the grid, 6.7 to the screen, which moves with the tap, and 1.2 to the anode.
        n.capacitor (upperGrids, lowerGrids, 46.0e-12);

        n.port (gridA, cathode);
        n.port (plateA, cathode);
        n.port (gridB, cathode);
        n.port (plateB, cathode);
        n.port (upperGrids, n.ground);
        n.port (lowerGrids, n.ground);
        n.output (upperGrids);
        n.output (lowerGrids);
        n.output (cathode);
        n.output (plateA);
        n.output (plateB);
    }

    output.draw (transformer, builtWith, 250.0 / 2.0);
    output.setTap (taps);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void MarechalMajorCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, top1, bottom1, 1.0e6, audioTaper (c.volume1));
    pot (first, top2, bottom2, 1.0e6, audioTaper (c.volume2));
    pot (tone, trebleTop, trebleBottom, 250.0e3, c.treble);
    pot (tone, middleTop, middleBottom, 25.0e3, c.middle);
    tone.setOhms (bass, 1.0e6 * audioTaper (c.bass));
    pot (tone, presenceTop, presenceBottom, 5.0e3, c.presence);
    jacks.turn (c.input);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void MarechalMajorCircuit::setControls (const Controls& c)
{
    change (c);
    forAll ([] (auto& section) { section.refresh(); });
}

Supply<4>::Volts MarechalMajorCircuit::getDraws() const
{
    // Also two of 56 kOhm across the second capacitors, and 100 kOhm across the third one.
    return { output.anodeCurrent() + output.screenCurrent(),
             driver.portCurrent (1) + driver.portCurrent (3) + supply.volts[late] * Pair (1.0 / 112.0e3),
             tone.portCurrent (1) + tone.portCurrent (3) + supply.volts[second] * Pair (1.0 / 100.0e3),
             first.portCurrent (1) + first.portCurrent (3) };
}

void MarechalMajorCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void MarechalMajorCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    change (c);
    jacks.jump (first);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid2 = zero, gridA = zero, gridB = zero;
    auto cathode2 = Pair (2.0), plate2 = Pair (180.0), cathode3 = Pair (12.0), plateA = Pair (300.0), plateB = plateA;
    Supply<4>::Volts draws { Pair (0.16), Pair (0.013), Pair (5.0e-3), Pair (2.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        grid2 = first.prepare (rate, { zero, v[early], v2a.cathode (grid2, cathode2), v2a.plate (grid2, plate2) })[0];
        const auto after2 = tone.prepare (rate, { grid2, v[second], zero, v3.cathode (gridA, cathode3), v3.plate (gridA, plateA), v3.plate (gridB, plateB) });
        gridA = after2[0];
        gridB = after2[1];
        cathode2 = after2[2];
        plate2 = after2[3];
        const auto after3 = driver.prepare (rate, { gridA, gridB, v[late] });
        cathode3 = after3[2];
        plateA = after3[3];
        plateB = after3[4];
        output.prepare (rate, after3[0], after3[1], v[anodes], v[anodes]);

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = { v2a.cathode (grid2, cathode2), v2a.plate (grid2, plate2), v3.cathode (gridA, cathode3), v3.plate (gridA, plateA), v3.plate (gridB, plateB), zero, {} };
    reset (c);
}

void MarechalMajorCircuit::reset (const Controls& c)
{
    change (c);
    jacks.jump (first);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair MarechalMajorCircuit::process (Pair in)
{
    if (jacks.process (first))
        first.refresh();

    const auto& v = supply.volts;
    const auto grid2 = first.process ({ in, v[early], now.cathode2, now.plate2 })[0];

    const auto after2 = tone.process ({ grid2, v[second], now.feedback, now.cathode3, now.plateA, now.plateB });
    now.cathode2 = v2a.cathode (grid2, after2[2]);
    now.plate2 = v2a.plate (grid2, after2[3]);

    const auto after3 = driver.process ({ after2[0], after2[1], v[late] });
    now.cathode3 = v3.cathode (after2[0], after3[2]);
    now.plateA = v3.plate (after2[0], after3[3]);
    now.plateB = v3.plate (after2[1], after3[4]);

    output.process (after3[0], after3[1], v[anodes], v[anodes]);
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after2[0], after2[1]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

MarechalMajorCircuit::Rest MarechalMajorCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
