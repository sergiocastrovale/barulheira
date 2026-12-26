#include "Marechal2205Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 4.0;                             // ohms
constexpr double never = 1.0e9;

/** V2a and V5 have no capacitor at the cathode, and D1 holds that of V1b. The gains are those far above the music, which count
    here: C22 shorts most of what V3a does there. */
constexpr NextGrid v2 { 0.84, 9.5 }, v1b { 0.02, 85.0 }, v3 { 0.0, 4.0 }, v4 { 0.5, 10.0 }, v5 { 0.25, 10.0 };
constexpr Feedback fromSpeaker { -0.3 };

/** 1N4007 and the diodes inside the bridge W005, with the values that Diodes Incorporated publishes for SPICE. */
constexpr DiodePair::Type rectifier { 76.9e-12, 1.45 };

/** No data for the original transformer, Marshall 789-139. Hammond 1750N, sold as a replacement for 50 watt Marshalls. The
    capacitance is an estimate. */
constexpr OutputTransformer transformer { 3200.0, 18.3, 13.41e-3, 84.9, 0.770, 16.0, 1.5e-9 };

/** A cabinet with four Celestion G12M Greenback, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 13.1, 0.4e-3, 0.9e-3, 20.0, 110.0, 85.0, 6.0 };
}

Marechal2205Circuit::Marechal2205Circuit()
    : first (Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      normal (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      gain (Triode (TriodeType::ecc83()), Diode (rectifier), DiodePair (rectifier, 3, 3), v3.device (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), v4.device (TriodeType::ecc83())),
      lift (Triode (TriodeType::ecc83()), v5.device (TriodeType::ecc83())),
      reverb ({ &TriodeType::ecc83(), 220.0e3, 0.01e-6, 1.0e6, 1.0e3, 4.7e-9, 100.0e3, 1.5e3, 0.0, 0.01e-6, 10.0e3, 100.0e3, true, 1.0e12, 22.0e-6, 0.0, SpringTank::medium }),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 1.0),
      output (PentodeType::el34(), 1.0),
      supply ({ { { 160.0, 0.0, 50.0e-6 },              // mains transformer, C43
                  { 150.0, 5.0, 50.0e-6 },              // T3, C43
                  { 10.0e3, 0.0, 50.0e-6 },             // R59, C44
                  { 10.0e3, 0.0, 50.0e-6 } } }, 367.0)  // R58, C44
{
    draw();
}

void Marechal2205Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input();
        const std::array<int, 2> cathodes { n.input(), n.input() }, plates { n.input(), n.input() };
        const auto grid = n.node(), cathode = n.node(), plate = n.node();
        n.capacitor (in, grid, 0.047e-6);                           // C1
        n.resistor (grid, n.ground, 1.0e6);                         // R1
        n.resistor (high, plate, 100.0e3);                          // R4
        n.resistor (cathode, n.ground, 2.7e3);                      // R2
        n.capacitor (cathode, n.ground, 0.47e-6);                   // C2

        const auto low = n.node(), bassWiper = n.node(), foot = n.node(), trebleWiper = n.node(), high1 = n.node(), high2 = n.node(), after = n.node(), gridV2 = n.node();
        n.capacitor (plate, low, 0.022e-6);                         // C6
        bassTop = n.resistor (low, bassWiper, 500.0e3);             // VR3
        bassBottom = n.resistor (bassWiper, foot, 500.0e3);
        n.resistor (foot, n.ground, 100.0e3);                       // R26
        n.capacitor (plate, bassWiper, 5.0e-9);                     // C3
        n.resistor (bassWiper, trebleWiper, 100.0e3);               // R5
        n.resistor (trebleWiper, after, 330.0e3);                   // R6
        n.capacitor (after, high1, 0.01e-6);                        // C5
        trebleTop = n.resistor (high1, trebleWiper, 500.0e3);       // VR2
        trebleBottom = n.resistor (trebleWiper, high2, 500.0e3);
        n.capacitor (high2, n.ground, 2.0e-9);                      // C23
        volumeTop = n.resistor (after, gridV2, 500.0e3);            // VR1
        volumeBottom = n.resistor (gridV2, n.ground, 500.0e3);
        n.capacitor (after, gridV2, 100.0e-12);                     // C4
        n.capacitor (gridV2, plates[0], v2.capacitance (gridToPlate) + gridToCathode);

        const auto coupled = n.node(), top = n.node(), wiper = n.node(), gridV1 = n.node();
        n.capacitor (plate, coupled, 2.0e-9);                       // C7
        n.resistor (coupled, top, 100.0e3);                         // R11
        gainTop = n.resistor (top, wiper, 500.0e3);                 // VR4A
        gainBottom = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (wiper, gridV1, 0.047e-6);                      // C39
        n.resistor (gridV1, n.ground, 220.0e3);                     // R12
        n.capacitor (gridV1, plates[1], v1b.capacitance (gridToPlate) + gridToCathode);

        // IC1 connects the grids of the channel that is off to ground, through capacitors.
        const auto mute = [&n] (int node)
        {
            const auto behind = n.node();
            n.capacitor (node, behind, 0.22e-6);                    // C40, C11
            return n.resistor (behind, n.ground, never);
        };

        mutes = { mute (gridV2), mute (gridV1) };

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (gridV2, cathodes[0], gridV2, n.ground);
        n.port (gridV1, cathodes[1], gridV1, n.ground);
        n.output (gridV2);
        n.output (gridV1);
    }

    {
        auto& n = normal.net;
        const auto grid = n.input(), high = n.input(), sum = n.input();
        const auto cathode = n.node(), plate = n.node(), gridB = n.node(), cathodeB = n.node(), plateB = n.node(), after = n.node(), out = n.node();
        n.resistor (high, plate, 150.0e3);                          // R14
        n.resistor (cathode, n.ground, 10.0e3);                     // R13
        n.capacitor (plate, gridB, 0.022e-6);                       // C13
        n.resistor (gridB, n.ground, 470.0e3);                      // R15
        n.capacitor (gridB, plateB, gridToPlate);
        n.resistor (high, plateB, 100.0e3);                         // R17
        n.resistor (cathodeB, n.ground, 1.5e3);                     // R16
        n.capacitor (plateB, after, 0.022e-6);                      // C14
        n.resistor (after, out, 150.0e3);                           // R18
        n.resistor (out, n.ground, 100.0e3);                        // R19
        n.capacitor (out, n.ground, 470.0e-12);                     // C15
        n.resistor (out, sum, 470.0e3);                             // R21

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (gridB, cathodeB);
        n.port (plateB, cathodeB);
        n.output (out);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = gain.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), top = n.node(), wiper = n.node(), clipped = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 470.0e3);                          // R7
        n.resistor (cathode, n.ground, 10.0e3);                     // R3
        n.capacitor (plate, top, 0.022e-6);                         // C8
        gain2Top = n.resistor (top, wiper, 500.0e3);                // VR4B
        gain2Bottom = n.resistor (wiper, n.ground, 500.0e3);
        n.resistor (wiper, clipped, 27.0e3);                        // R20
        n.capacitor (wiper, clipped, 2.0e-9);                       // C16
        boostTop = n.resistor (clipped, nextGrid, 500.0e3);         // VR5
        boostBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        n.capacitor (nextGrid, nextCathode, 47.0e-12 + gridToCathode);      // C48
        n.capacitor (nextGrid, nextPlate, v3.capacitance (gridToPlate));

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (cathode, n.ground);
        n.port (clipped, n.ground);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = tone.net;
        const auto grid = n.input(), high = n.input(), fromNormal = n.input(), wet = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), start = n.node();
        n.resistor (high, plate, 100.0e3);                          // R27
        n.capacitor (high, plate, 2.0e-9);                          // C22
        n.resistor (cathode, n.ground, 1.5e3);                      // R24
        n.capacitor (cathode, n.ground, 22.0e-6);                   // C18
        n.resistor (plate, start, 10.0e3);                          // R28

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node();
        n.capacitor (start, top, 470.0e-12);                        // C17
        trebleTop2 = n.resistor (top, wiper, 110.0e3);              // VR6
        trebleBottom2 = n.resistor (wiper, bottom, 110.0e3);
        n.resistor (start, slope, 56.0e3);                          // R23
        n.capacitor (slope, bottom, 0.022e-6);                      // C19
        n.capacitor (slope, middle, 0.022e-6);                      // C21
        middle2 = n.resistor (middle, n.ground, 50.0e3);            // VR7
        bass2 = n.resistor (bottom, n.ground, 500.0e3);             // R33, VR8
        n.capacitor (bottom, n.ground, 2.0e-9);                     // C20

        const auto sum = n.node(), send = n.node(), nextGrid = n.node();
        n.resistor (wiper, sum, 100.0e3);                           // R22
        master = n.resistor (sum, n.ground, 500.0e3);               // VR10
        normalOhms = n.resistor (sum, fromNormal, 470.0e3);         // R21
        n.resistor (sum, n.ground, 1.22e6);                         // R35, R36
        n.resistor (sum, send, 470.0e3);                            // R32
        n.capacitor (sum, send, 100.0e-12);                         // C24
        n.resistor (send, n.ground, 10.0e3);                        // R29
        wetOhms = n.resistor (send, wet, 100.0e3);                  // R31, VR9
        n.capacitor (send, nextGrid, 0.22e-6);                      // C26
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R34
        n.capacitor (nextGrid, nextPlate, v4.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (sum);
    }

    {
        auto& n = lift.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R30
        n.resistor (cathode, n.ground, 1.5e3);                      // R25
        n.capacitor (plate, nextGrid, 0.022e-6);                    // C25
        n.resistor (nextGrid, tail, 330.0e3);                       // R41
        n.capacitor (nextGrid, nextPlate, v5.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // Two power tubes put 15.2 pF at each grid, and 1.1 pF from there to the anode. The bias is Marshall's, see the docs.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 22.0e3, 120.0e3, 4.7e3, 100.0e3, 0.1e-6, 0.022e-6, 220.0e3, 5.6e3, 100.0e-12 + 17.0e-12, -30.0, fromSpeaker });
    auto& i = inverter.section.net;
    const auto wiper = i.node();
    i.capacitor (inverter.foot, wiper, 0.1e-6);                     // C31
    presence = i.resistor (wiper, i.ground, 11.0e3);                // VR11

    first.highVoltage = normal.highVoltage = gain.highVoltage = tone.highVoltage = lift.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, builtWith, 1.0e3);                    // R62, R63
}

void Marechal2205Circuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, volumeTop, volumeBottom, 1.0e6, audioTaper (c.volume));
    pot (first, bassTop, bassBottom, 1.0e6, audioTaper (c.bass));
    pot (first, trebleTop, trebleBottom, 1.0e6, audioTaper (c.treble));
    pot (first, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));
    pot (gain, gain2Top, gain2Bottom, 1.0e6, audioTaper (c.gain));
    pot (gain, boostTop, boostBottom, 1.0e6, audioTaper (c.boostVolume));

    const auto springs = audioTaper (c.reverb);
    pot (tone, trebleTop2, trebleBottom2, 220.0e3, c.boostTreble);
    tone.setOhms (middle2, 100.0e3 * audioTaper (c.boostMiddle));
    tone.setOhms (bass2, 4.7e3 + 1.0e6 * audioTaper (c.boostBass));
    tone.setOhms (master, 1.0e6 * audioTaper (c.master));
    tone.setOhms (normalOhms, c.boost ? 535.0e3 : 470.0e3);         // asleep, the other channel is still there: R18, R19
    tone.setOhms (wetOhms, 56.0e3 + reverb.sourceOhms (springs));
    reverb.setKnob (springs);

    inverter.section.setOhms (presence, 22.0e3 * (1.0 - c.presence));
    open = c.boost ? 1 : 0;

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Marechal2205Circuit::setMute (size_t channel, bool muted)
{
    first.setOhms (mutes[channel], muted ? 50.0 : never);
}

void Marechal2205Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    normal.refresh();
    gain.refresh();
    tone.refresh();
    lift.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

Supply<4>::Volts Marechal2205Circuit::getDraws() const
{
    const auto preamp = first.portCurrent (1) + normal.portCurrent (1) + normal.portCurrent (3) + gain.portCurrent (1) + tone.portCurrent (1) + lift.portCurrent (1);
    return { output.anodeCurrent(), output.screenCurrent() + reverb.driverCurrent(), inverter.current(), preamp + reverb.recoveryCurrent() };
}

void Marechal2205Circuit::setTolerance (double signal, double power)
{
    normal.tolerance = gain.tolerance = tone.tolerance = lift.tolerance = inverter.section.tolerance = signal;
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    output.section.tolerance = power;
}

void Marechal2205Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);
    setMute (0, true);                                  // charges the capacitors behind the switches
    setMute (1, true);
    doorStep = 1.0 / (0.01 * rate);
    awakeFor = (int) (0.3 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto gridV4 = zero, gridV5 = Pair (45.0);
    now = { { Pair (3.0), Pair (0.6) }, { Pair (250.0), Pair (100.0) }, Pair (1.5), Pair (200.0), Pair (1.5), Pair (200.0), Pair (47.0), Pair (230.0), gridV5, {}, zero, zero, zero, zero, zero };
    Supply<4>::Volts draws { Pair (0.07), Pair (0.012), Pair (2.0e-3), Pair (6.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        auto& g = now.grids;
        g = first.prepare (rate, { zero, v[early], v2.cathode (g[0], now.cathodes[0]), v1b.cathode (g[1], now.cathodes[1]), v2.plate (g[0], now.plates[0]), v1b.plate (g[1], now.plates[1]) });
        const auto afterV2 = normal.prepare (rate, { g[0], v[early], now.sum });
        const auto afterV1 = gain.prepare (rate, { g[1], v[early], v3.cathode (now.v3Grid, now.v3Cathode), v3.plate (now.v3Grid, now.v3Plate) });
        const auto afterV3 = tone.prepare (rate, { afterV1[0], v[early], afterV2[0], zero, v4.cathode (gridV4, now.v4Cathode), v4.plate (gridV4, now.v4Plate) });
        gridV4 = afterV3[0];
        const auto afterV4 = lift.prepare (rate, { gridV4, v[early], v5.cathode (gridV5, now.v5Cathode), v5.plate (gridV5, now.v5Plate), now.v5Tail });
        reverb.prepare (rate, now.sum, v[screens], v[early], audioTaper (c.reverb));

        gridV5 = inverter.findGrid (rate, { gridV5, v[late], zero, zero }, now.v5Tail - afterV4[0]);
        const auto afterV5 = inverter.section.prepare (rate, { gridV5, v[late], zero, zero });
        output.prepare (rate, afterV5[inverter.upper], afterV5[inverter.lower], v[anodes], v[screens]);

        now = { { afterV2[1], afterV1[1] }, { afterV2[2], afterV1[2] }, afterV3[1], afterV3[2], afterV4[1], afterV4[2], afterV5[inverter.cathode], afterV5[inverter.plate], afterV5[inverter.tail],
                g, afterV1[0], afterV2[0], afterV3[3], zero, zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto& g = now.grids;
    resting = now;
    resting.cathodes = { v2.cathode (g[0], now.cathodes[0]), v1b.cathode (g[1], now.cathodes[1]) };
    resting.plates = { v2.plate (g[0], now.plates[0]), v1b.plate (g[1], now.plates[1]) };
    resting.v3Cathode = v3.cathode (now.v3Grid, now.v3Cathode);
    resting.v3Plate = v3.plate (now.v3Grid, now.v3Plate);
    resting.v4Cathode = v4.cathode (gridV4, now.v4Cathode);
    resting.v4Plate = v4.plate (gridV4, now.v4Plate);
    resting.v5Cathode = v5.cathode (gridV5, now.v5Cathode);
    resting.v5Plate = v5.plate (gridV5, now.v5Plate);
    reset (c);
}

void Marechal2205Circuit::reset (const Controls& c)
{
    change (c);
    for (size_t i = 0; i < doors.size(); ++i)
    {
        setMute (i, i != open);
        doors[i] = { i == open ? 1.0 : 0.0, i == open ? awakeFor : 0 };
    }

    first.reset();
    normal.reset();
    gain.reset();
    tone.reset();
    lift.reset();
    reverb.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    now = resting;
}

/** Tubes that are not solved for a while rest, and draw the current of that. It also counts for the supply of the others. */
void Marechal2205Circuit::sleep (size_t channel)
{
    if (channel == 0)
    {
        normal.reset();
        now.normalOut = resting.normalOut;
    }
    else
    {
        gain.reset();
        now.v3Grid = resting.v3Grid;
    }

    now.cathodes[channel] = resting.cathodes[channel];
    now.plates[channel] = resting.plates[channel];
}

Pair Marechal2205Circuit::process (Pair in)
{
    const auto& v = supply.volts;

    for (size_t i = 0; i < doors.size(); ++i)
    {
        auto& d = doors[i];

        if (i == open)
        {
            if (d.level <= 0.0)
            {
                setMute (i, false);
                first.refresh();
            }

            d.level = juce::jmin (1.0, d.level + doorStep);
            d.stillAwake = awakeFor;
        }
        else if (d.stillAwake > 0)
        {
            if (d.level > 0.0 && (d.level -= doorStep) <= 0.0)
            {
                d.level = 0.0;
                setMute (i, true);
                first.refresh();
            }

            if (--d.stillAwake <= 0)
                sleep (i);
        }
    }

    now.grids = first.process ({ in, v[early], now.cathodes[0], now.cathodes[1], now.plates[0], now.plates[1] });
    std::array<Pair, 2> grids;
    for (size_t i = 0; i < grids.size(); ++i)
        grids[i] = resting.grids[i] + (now.grids[i] - resting.grids[i]) * Pair (doors[i].level);

    // What the tubes behind the doors do follows from what they hear, not from what is in front of the doors. Otherwise a
    // half open door lets the grid push itself up.
    if (doors[0].stillAwake > 0)
    {
        const auto after = normal.process ({ grids[0], v[early], now.sum });
        now.normalOut = after[0];
        now.cathodes[0] = v2.cathode (grids[0], after[1]);
        now.plates[0] = v2.plate (grids[0], after[2]);
    }

    if (doors[1].stillAwake > 0)
    {
        const auto after = gain.process ({ grids[1], v[early], now.v3Cathode, now.v3Plate });
        now.v3Grid = after[0];
        now.cathodes[1] = v1b.cathode (grids[1], after[1]);
        now.plates[1] = v1b.plate (grids[1], after[2]);
    }

    const auto afterV3 = tone.process ({ now.v3Grid, v[early], now.normalOut, now.wet, now.v4Cathode, now.v4Plate });
    now.v3Cathode = v3.cathode (now.v3Grid, afterV3[1]);
    now.v3Plate = v3.plate (now.v3Grid, afterV3[2]);
    now.sum = afterV3[3];
    now.wet = reverb.process (now.sum, v[screens], v[early]);

    const auto afterV4 = lift.process ({ afterV3[0], v[early], now.v5Cathode, now.v5Plate, now.v5Tail });
    now.v4Cathode = v4.cathode (afterV3[0], afterV4[1]);
    now.v4Plate = v4.plate (afterV3[0], afterV4[2]);

    const auto afterV5 = inverter.section.process ({ afterV4[0], v[late], now.feedback, Pair (0.0) });
    output.process (afterV5[inverter.upper], afterV5[inverter.lower], v[anodes], v[screens]);
    now.v5Cathode = v5.cathode (afterV4[0], afterV5[inverter.cathode]);
    now.v5Plate = v5.plate (afterV4[0], afterV5[inverter.plate]);
    now.v5Tail = afterV5[inverter.tail];
    now.feedback = fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), afterV5[inverter.upper], afterV5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Marechal2205Circuit::Rest Marechal2205Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 2.0;
    return r;
}
}
