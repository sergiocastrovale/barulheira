#include "Prateado1484Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // as in the other amps
constexpr double largeGridToPlate = 4.0e-12, largeGridToCathode = 2.3e-12;      // 6CG7, General Electric's data sheet
constexpr double bias = -36.0, oscillatorBias = bias * 2.2e3 / 102.2e3;         // R60, R61

constexpr NextGrid v2 { 0.7, 17.0 }, v3a { 0.21, 14.0 };

/** 8100 ohms: an owner measured 45:1 from the whole primary to the winding for 4 ohms. The drawing gives the wire of the primary.
    Everything else is that of a Hammond 1750K for about the same power, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 8100.0, 25.3, 6.76e-3, 170.0, 0.36, 4.0, 0.7e-9 };

/** Two twelve inch speakers in an open cabinet. */
constexpr SpeakerLoad builtWith { 8.0, 6.2, 0.3e-3, 0.6e-3, 18.0, 100.0, 50.0, 5.0 };

/** One long spring between two ceramic discs. Nobody has published numbers, so all of them are estimates: one way through it, its
    decay, and the volts at the second disc for one at the first. */
constexpr SpringTank::Type springsType { { 0.0371, 0.0371 }, 2.2, 0.010 };
constexpr double discFarads = 1.0e-9;

/** The cell 306-2H has no data either. Siemens when the lamp gets that many amperes, and how fast it follows. */
constexpr double brightLamp = 150.0e-6, brightest = 1.0 / 60.0e3, dark = 1.0 / 5.0e6, attackSeconds = 0.006, releaseSeconds = 0.022;
constexpr int stepsOfStart = 40;                                    // about 13 ms with some volts at the grid of the oscillator
}

//==============================================================================
Prateado1484Circuit::Springs::Springs()
    : driver (Triode (TriodeType::ecc83()), Triode (TriodeType::tube6CG7()), Triode (TriodeType::tube6CG7())), tank (springsType)
{
    auto& n = driver.net;
    const auto in = n.input(), highEarly = n.input(), high = n.input();
    const auto grid4 = n.node(), cathode4 = n.node(), plate4 = n.node(), gridA = n.node(), cathode = n.node(), plateA = n.node(), plateB = n.node(), gridB = n.node();
    const auto one = n.node(), other = n.node();
    knobTop = n.resistor (in, grid4, 500.0e3);                      // R37
    knobBottom = n.resistor (grid4, n.ground, 500.0e3);
    n.capacitor (grid4, plate4, gridToPlate);
    n.resistor (cathode4, n.ground, 2.2e3);                         // R38
    n.capacitor (cathode4, n.ground, 25.0e-6);                      // C17
    n.resistor (highEarly, plate4, 100.0e3);                        // R39
    n.capacitor (plate4, gridA, 0.01e-6);                           // C16
    n.resistor (gridA, n.ground, 1.0e6);                            // R43
    n.resistor (cathode, n.ground, 820.0);                          // R44
    n.resistor (high, plateA, 27.0e3);                              // R45
    n.resistor (high, plateB, 27.0e3);                              // R46
    n.capacitor (plateA, one, 0.02e-6);                             // C18
    n.capacitor (plateB, other, 0.02e-6);                           // C19
    n.resistor (one, gridB, 1.0e6);                                 // R47: the second half of V5 turns a small part of the first one around
    n.resistor (gridB, n.ground, 68.0e3);                           // R48
    n.resistor (other, n.ground, 10.0e6);
    n.capacitor (one, other, discFarads);
    n.port (grid4, cathode4);
    n.port (plate4, cathode4);
    n.port (gridA, cathode);
    n.port (plateA, cathode);
    n.port (gridB, cathode);
    n.port (plateB, cathode);
    n.output (one, other);
    driver.highVoltage = true;
    driver.tolerance = 2.0e-2;
}

void Prateado1484Circuit::Springs::turn (double knob)
{
    driver.setOhms (knobTop, 1.0e6 * (1.0 - knob));
    driver.setOhms (knobBottom, 1.0e6 * knob);
}

void Prateado1484Circuit::Springs::prepare (double sampleRate, Pair send, Pair earlySupply, Pair screenSupply, double knob)
{
    const auto rate = sampleRate / slowdown;
    turn (knob);
    const auto usual = std::exchange (driver.tolerance, 1.0e-9);    // what is missing here would be heard as a thump
    driver.prepare (rate, { send, earlySupply, screenSupply });
    driver.tolerance = usual;
    restingEarly = driver.portCurrent (1);
    restingFromScreens = driver.portCurrent (3) + driver.portCurrent (5);
    tank.prepare (rate);
    reset();
}

void Prateado1484Circuit::Springs::reset()
{
    driver.reset();
    tank.reset();
    phase = 0;
    collected = now = step = Pair (0.0);
    drawnEarly = restingEarly;
    drawnFromScreens = restingFromScreens;
}

Pair Prateado1484Circuit::Springs::process (Pair send, Pair earlySupply, Pair screenSupply)
{
    collected = collected + send;
    if (++phase == slowdown)
    {
        phase = 0;
        const auto discs = driver.process ({ collected * Pair (1.0 / slowdown), earlySupply, screenSupply })[0];
        collected = Pair (0.0);
        drawnEarly = driver.portCurrent (1);
        drawnFromScreens = driver.portCurrent (3) + driver.portCurrent (5);
        step = (tank.process (discs) - now) * Pair (1.0 / slowdown);
    }

    now = now + step;
    return now;
}

//==============================================================================
Prateado1484Circuit::CellTremolo::CellTremolo() : section (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), NeonLamp { 80.0 })
{
    auto& n = section.net;
    const auto high = n.input(), highEarly = n.input(), start = n.input();
    const auto plate = n.node(), grid = n.node(), second = n.node(), first = n.node(), shaped = n.node(), wiper = n.node(), lampPlate = n.node(), cathode = n.node();
    n.resistor (high, plate, 330.0e3);                              // R53
    n.capacitor (plate, first, 0.02e-6);                            // C22
    speedOhms = n.resistor (first, n.ground, 568.0e3);              // R51, R52
    n.capacitor (first, second, 0.01e-6);                           // C21
    n.resistor (second, n.ground, 560.0e3);                         // R50
    n.capacitor (second, grid, 0.01e-6);                            // C20
    n.resistor (grid, start, 2.2e6);                                // R49
    const auto behind = n.node();
    n.capacitor (plate, behind, 0.05e-6);                           // C24
    n.resistor (behind, shaped, 560.0e3);                           // R54
    n.capacitor (shaped, n.ground, 0.5e-6);                         // C23
    top = n.resistor (shaped, wiper, 50.0e3);                       // R55
    bottom = n.resistor (wiper, n.ground, 50.0e3);
    n.resistor (cathode, n.ground, 68.0e3);                         // R56
    n.resistor (highEarly, lampPlate, 100.0e6);                     // what leaks past the lamp
    n.port (grid, n.ground);
    n.port (plate, n.ground);
    n.port (wiper, cathode);
    n.port (lampPlate, cathode);
    n.port (highEarly, lampPlate);
    n.output (cathode);
    section.highVoltage = true;
    section.tolerance = 1.0e-2;
}

void Prateado1484Circuit::CellTremolo::turn (double speed, double strength)
{
    section.setOhms (speedOhms, 68.0e3 + 1.0e6 * (1.0 - speed));
    section.setOhms (top, 100.0e3 * (1.0 - strength));
    section.setOhms (bottom, 100.0e3 * strength);
}

double Prateado1484Circuit::CellTremolo::brightness() const
{
    return dark + brightest * std::pow (juce::jmax (section.portCurrent (4).largest(), 0.0) / brightLamp, 0.7);
}

void Prateado1484Circuit::CellTremolo::prepare (double sampleRate, Pair screenSupply, Pair earlySupply, double speed, double strength)
{
    turn (speed, strength);
    section.prepare (sampleRate / slowdown, { screenSupply, earlySupply, Pair (oscillatorBias) });
    drawnFromScreens = section.portCurrent (1);
    drawnEarly = section.portCurrent (4);
    resting = brightness();

    const auto perStep = [&] (double seconds) { return 1.0 - std::exp (-cellInterval / (seconds * sampleRate)); };
    rising = perStep (attackSeconds);
    falling = perStep (releaseSeconds);
    reset();
}

void Prateado1484Circuit::CellTremolo::reset()
{
    section.reset();
    siemens = target = resting;
    untilStep = steps = 0;
}

bool Prateado1484Circuit::CellTremolo::process (Pair screenSupply, Pair earlySupply)
{
    if (untilStep-- == 0)
    {
        untilStep = slowdown - 1;
        section.process ({ screenSupply, earlySupply, Pair (oscillatorBias + (steps < stepsOfStart ? 2.0 : 0.0)) });
        steps = juce::jmin (steps + 1, stepsOfStart);
        target = brightness();
    }

    if (untilStep % cellInterval != 0 || std::abs (target - siemens) < 1.0e-4 * siemens)
        return false;

    siemens += (target - siemens) * (target > siemens ? rising : falling);
    return true;
}

//==============================================================================
Prateado1484Circuit::Prateado1484Circuit()
    : channels { ChannelSection (Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())), ChannelSection (Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())) },
      mixer (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3a.device (TriodeType::tube6CG7())),
      splitter (Triode (TriodeType::tube6CG7()), Triode (TriodeType::tube6CG7()), PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }, PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }),
      output (PentodeType::tube6L6GC(), 1.0),
      supply ({ { { 210.0, 0.0, 25.0e-6 },                          // mains transformer and four diodes, C26 to C29 on top of each other
                  { 1.0e3, 4.0, 20.0e-6, 0, 0.75 },                 // the choke hangs below the uppermost of them, C25A
                  { 68.0e3, 0.0, 10.0e-6 },                         // R58, C25B
                  { 68.0e3, 0.0, 5.0e-6 } } }, 480.0)               // R59, C25C
{
    draw();
}

void Prateado1484Circuit::draw()
{
    for (size_t i = 0; i < 2; ++i)
    {
        auto& n = channels[i].net;
        const auto second = i == 1;
        const auto in = n.input(), high = n.input(), cathode = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node(), plate = n.node(), top = n.node();
        n.resistor (in, grid, 68.0e3);                              // R1, R3
        n.resistor (grid, n.ground, 1.0e6);
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 220.0e3);                          // R8, R7

        const auto coupled = second ? n.node() : top;
        n.capacitor (plate, coupled, 0.02e-6);                      // C3, C2
        if (second)
        {
            n.resistor (coupled, top, 330.0e3);                     // R9
            cell = n.resistor (top, n.ground, 1.0e6);
        }
        else
            n.resistor (grid, top, 1.0e6);                          // R5, a feedback that only this channel has

        auto& p = pots[i];
        const auto bassTop = n.node(), bassWiper = n.node(), bassEnd = n.node(), wiper = n.node(), trebleTop = n.node(), trebleEnd = n.node(), nextGrid = n.node();
        n.resistor (top, bassTop, 100.0e3);                         // R10, R15
        p.bassTop = n.resistor (bassTop, bassWiper, 500.0e3);       // R11, R14
        p.bassBottom = n.resistor (bassWiper, bassEnd, 500.0e3);
        n.capacitor (bassTop, bassWiper, 1.5e-9);                   // C4, C7
        n.capacitor (bassWiper, bassEnd, 0.02e-6);                  // C5, C6
        n.resistor (bassEnd, n.ground, 68.0e3);                     // R12, R13
        n.resistor (bassWiper, wiper, 100.0e3);                     // R16, R17
        n.capacitor (top, trebleTop, 680.0e-12);                    // C8, C9
        p.trebleTop = n.resistor (trebleTop, wiper, 500.0e3);       // R18, R19
        p.trebleBottom = n.resistor (wiper, trebleEnd, 500.0e3);
        n.capacitor (trebleEnd, n.ground, 0.01e-6);                 // C10, C11
        p.volumeTop = n.resistor (wiper, nextGrid, 500.0e3);        // R20, R21
        p.volumeBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate));
        if (second)
            n.resistor (wiper, n.ground, 1.0e6);                    // R37, which leads to the springs

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (wiper);
    }

    {
        auto& n = mixer.net;
        const std::array grids { n.input(), n.input() };
        const auto high = n.input(), wet = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto mix = n.node();
        std::array<int, 2> cathodes {}, plates {};
        for (size_t i = 0; i < 2; ++i)
        {
            cathodes[i] = n.node();
            plates[i] = n.node();
            n.resistor (cathodes[i], n.ground, 4.7e3);              // R22, R23
            n.resistor (plates[i], mix, 68.0e3);                    // R24, R25
            n.port (grids[i], cathodes[i]);
            n.port (plates[i], cathodes[i]);
        }

        n.resistor (high, mix, 220.0e3);                            // R27

        const auto grid = n.node(), cathode = n.node(), plate = n.node(), nextGrid = n.node();
        n.resistor (wet, grid, 560.0e3);                            // R40
        n.resistor (grid, n.ground, 68.0e3);                        // R41
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (cathode, n.ground, 10.0e3);                     // R42
        n.resistor (mix, plate, 560.0e3);                           // R26
        n.port (grid, cathode);
        n.port (plate, cathode);

        n.capacitor (mix, nextGrid, 0.01e-6);                       // C12
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R28
        n.capacitor (nextGrid, nextPlate, v3a.capacitance (largeGridToPlate));
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        for (size_t i = 0; i < 2; ++i)
        {
            n.output (cathodes[i]);
            n.output (plates[i]);
        }
    }

    {
        auto& n = splitter.net;
        const auto grid = n.input(), high = n.input(), leaks = n.supply (bias);
        const auto cathode = n.node(), plate = n.node(), splitGrid = n.node(), splitCathode = n.node(), foot = n.node(), splitPlate = n.node(), upper = n.node(), lower = n.node();
        n.resistor (cathode, n.ground, 1.5e3);                      // R29
        n.resistor (high, plate, 100.0e3);                          // R34
        n.capacitor (plate, splitGrid, 0.01e-6);                    // C13
        n.resistor (splitGrid, foot, 1.0e6);                        // R31
        n.capacitor (splitGrid, splitPlate, largeGridToPlate);
        n.capacitor (splitGrid, splitCathode, largeGridToCathode);
        n.resistor (splitCathode, foot, 2.2e3);                     // R32
        n.resistor (foot, n.ground, 68.0e3);                        // R30
        n.resistor (high, splitPlate, 68.0e3);                      // R33
        n.capacitor (foot, upper, 0.02e-6);                         // C14
        n.capacitor (splitPlate, lower, 0.02e-6);                   // C15
        n.resistor (upper, leaks, 330.0e3);                         // R35
        n.resistor (lower, leaks, 330.0e3);                         // R36
        n.capacitor (upper, n.ground, 16.0e-12);                    // with what the anode adds to the grid
        n.capacitor (lower, n.ground, 16.0e-12);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (splitGrid, splitCathode);
        n.port (splitPlate, splitCathode);
        n.port (upper, n.ground);
        n.port (lower, n.ground);
        n.output (upper);
        n.output (lower);
        n.output (cathode);
        n.output (plate);
    }

    output.draw (transformer, builtWith, 1.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Prateado1484Circuit::change (const Controls& c)
{
    for (size_t i = 0; i < 2; ++i)
    {
        const auto& knobs = i == 0 ? c.first : c.second;
        const auto pot = [&section = channels[i]] (int upper, int lower, double share)
        {
            section.setOhms (upper, 1.0e6 * (1.0 - share));
            section.setOhms (lower, 1.0e6 * share);
        };

        pot (pots[i].bassTop, pots[i].bassBottom, knobs.bass);      // Bass and Volume are linear in the parts list
        pot (pots[i].trebleTop, pots[i].trebleBottom, audioTaper (knobs.treble));
        pot (pots[i].volumeTop, pots[i].volumeBottom, knobs.volume);
    }

    open = c.intoSecond ? 1 : 0;
    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Prateado1484Circuit::setControls (const Controls& c)
{
    change (c);
    forAll ([] (auto& section) { section.refresh(); });
    springs.setKnob (c.reverb);
    tremolo.setKnobs (c.speed, c.strength);
}

Supply<4>::Volts Prateado1484Circuit::getDraws() const
{
    return { output.anodeCurrent(),
             output.screenCurrent() + splitter.portCurrent (1) + splitter.portCurrent (3) + springs.screensCurrent() + tremolo.screensCurrent(),
             mixer.portCurrent (1) + mixer.portCurrent (3) + mixer.portCurrent (5),
             now.plateCurrents[0] + now.plateCurrents[1] + springs.earlyCurrent() + tremolo.earlyCurrent() };
}

void Prateado1484Circuit::setTolerance (double signal, double power)
{
    for (auto& channel : channels)
        channel.tolerance = 0.25 * signal;                          // their signals are the smallest

    mixer.tolerance = splitter.tolerance = signal;
    output.section.tolerance = power;
}

void Prateado1484Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    shared.prepare (rate);
    change (c);
    doorStep = 1.0 / (0.010 * rate);
    awakeFor = juce::roundToInt (0.6 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    std::array<Pair, 2> grids { zero, zero };
    std::array<Tube, 2> tubes { Tube { Pair (1.0), Pair (100.0) }, Tube { Pair (1.0), Pair (100.0) } };
    Tube third { Pair (3.7), Pair (100.0) };
    auto gridV3 = zero;
    Supply<4>::Volts draws { Pair (0.05), Pair (0.022), Pair (0.6e-3), Pair (1.2e-3) };
    supply.settle (draws);
    shared.volts = shared.resting = Pair (0.9);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = supply.volts;
        tremolo.prepare (rate, v[screens], v[early], c.speed, c.strength);
        channels[1].setOhms (cell, 1.0 / tremolo.getSiemens());
        auto amperes = zero;
        for (size_t i = 0; i < 2; ++i)
        {
            const auto after = channels[i].prepare (rate, { zero, v[early], shared.volts, v2.cathode (grids[i], tubes[i].cathode), v2.plate (grids[i], tubes[i].plate) });
            grids[i] = after[0];
            now.send = after[1];                                    // of the second channel. Its grid current keeps it a little below zero
            now.plateCurrents[i] = channels[i].portCurrent (1);
            now.cathodeCurrents[i] = now.plateCurrents[i] + channels[i].portCurrent (0);
            amperes = amperes + now.cathodeCurrents[i];
        }

        shared.settle (amperes);
        const auto mixed = mixer.prepare (rate, { grids[0], grids[1], v[middle], zero, v3a.cathode (gridV3, third.cathode), v3a.plate (gridV3, third.plate) });
        gridV3 = mixed[0];
        tubes = { Tube { mixed[1], mixed[2] }, Tube { mixed[3], mixed[4] } };
        const auto split = splitter.prepare (rate, { gridV3, v[screens] });
        third = { split[2], split[3] };
        output.prepare (rate, split[0], split[1], v[anodes], v[screens]);
        springs.prepare (rate, now.send, v[early], v[screens], c.reverb);

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = now;
    for (size_t i = 0; i < 2; ++i)
        resting.v2[i] = { v2.cathode (grids[i], tubes[i].cathode), v2.plate (grids[i], tubes[i].plate) };
    resting.v3 = { v3a.cathode (gridV3, third.cathode), v3a.plate (gridV3, third.plate) };
    resting.grids = grids;
    resting.gridV3 = gridV3;
    resting.wet = zero;
    reset (c);
}

void Prateado1484Circuit::reset (const Controls& c)
{
    change (c);
    tremolo.reset();
    channels[1].setOhms (cell, 1.0 / tremolo.getSiemens());
    forAll ([] (auto& section) { section.reset(); });
    springs.setKnob (c.reverb);
    springs.reset();
    tremolo.setKnobs (c.speed, c.strength);
    output.reset();
    supply.reset();
    shared.reset();
    now = resting;
    for (size_t i = 0; i < 2; ++i)
        doors[i] = i == open ? Door { 1.0, awakeFor } : Door { 0.0, 0 };
}

/** Puts a channel to rest that has nothing left to say. */
void Prateado1484Circuit::wake (size_t i)
{
    channels[i].reset();
    now.grids[i] = resting.grids[i];
    now.plateCurrents[i] = resting.plateCurrents[i];
    now.cathodeCurrents[i] = resting.cathodeCurrents[i];
    if (i == 1)
        now.send = resting.send;
}

Pair Prateado1484Circuit::process (Pair in)
{
    const auto& v = supply.volts;

    if (tremolo.process (v[screens], v[early]) && doors[1].stillAwake > 0)
    {
        channels[1].setOhms (cell, 1.0 / tremolo.getSiemens());
        channels[1].refresh();
    }

    for (size_t i = 0; i < 2; ++i)
    {
        auto& door = doors[i];
        if (i == open)
        {
            door.level = juce::jmin (1.0, door.level + doorStep);
            door.stillAwake = awakeFor;
        }
        else if (door.stillAwake == 0)
            continue;
        else
        {
            door.level = juce::jmax (0.0, door.level - doorStep);
            if (--door.stillAwake == 0)
            {
                wake (i);
                continue;
            }
        }

        const auto after = channels[i].process ({ in * Pair (door.level), v[early], shared.volts, now.v2[i].cathode, now.v2[i].plate });
        now.grids[i] = after[0];
        now.plateCurrents[i] = channels[i].portCurrent (1);
        now.cathodeCurrents[i] = now.plateCurrents[i] + channels[i].portCurrent (0);
        if (i == 1)
            now.send = after[1];
    }

    shared.process (now.cathodeCurrents[0] + now.cathodeCurrents[1]);

    const auto mixed = mixer.process ({ now.grids[0], now.grids[1], v[middle], now.wet, now.v3.cathode, now.v3.plate });
    for (size_t i = 0; i < 2; ++i)
        now.v2[i] = { v2.cathode (now.grids[i], mixed[1 + 2 * i]), v2.plate (now.grids[i], mixed[2 + 2 * i]) };

    const auto split = splitter.process ({ mixed[0], v[screens] });
    now.v3 = { v3a.cathode (mixed[0], split[2]), v3a.plate (mixed[0], split[3]) };
    now.wet = springs.process (now.send, v[early], v[screens]);

    output.process (split[0], split[1], v[anodes], v[screens]);
    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Prateado1484Circuit::Rest Prateado1484Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 2.0;
    return r;
}
}
