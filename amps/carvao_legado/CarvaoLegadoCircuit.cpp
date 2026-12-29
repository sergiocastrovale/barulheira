#include "CarvaoLegadoCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // as in the other amps
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double never = 1.0e9;

/** V3b and V2b have no capacitor at the cathode. The gains are those far above the music, which count here. */
constexpr NextGrid v3b { 0.45, 30.0 }, v1a { 0.02, 20.0 }, v2b { 0.6, 10.0 }, v2a { 0.0, 15.0 };
constexpr StrongFeedback fromSpeaker { { 0.3 }, 0.6 };

/** C31 and the capacitance of the tube behind it, one after the other. */
constexpr double springsFarads = 1.0 / (1.0 / 82.0e-12 + 1.0 / 85.0e-12);
constexpr double followerOhms = 400.0e3;                            // what Q5 takes from the signal, with R82 and R83
constexpr double reverbPot = 100.0e3, reverbSeries = 100.0e3;       // P10, R39

/** The tank that is sold in place of Carvin's 70-00927: 8333 ohms at 1 kHz, 735 ohms of wire, "medium" decay. A coil with more
    ohms has more turns, and so gives more for the same current. */
constexpr double coilOhms = 735.0, coilHenries = 1.321;
constexpr SpringTank::Type tankType { SpringTank::medium.seconds, SpringTank::medium.decay, SpringTank::medium.voltsPerAmpere * 32.27 };

/** The upper plate gets C41, and the first grid both the signal and the feedback. */
constexpr LongTail<8>::Parts ofInverter { 100.0e3, 100.0e3, 560.0, 22.0e3, 100.0e3, 22.0e3, 0.0, 0.047e-6, 0.047e-6, 220.0e3, 4.7e3 / 2.0, 33.0e-12, -42.73, fromSpeaker, 100.0e3, 0.0, 0.0, 0.047e-6, 100.0e3 };

/** No data for the original transformer, Carvin 15-02116. The same as for Marechal 800-2203, which has the same four tubes. The
    capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** What the springs look like from the node that they feed. */
double springsOhms (double knob)
{
    constexpr auto plate = 90.0e3;                                  // of V4a with its resistor
    const auto below = knob * reverbPot, behind = plate + reverbSeries;
    return juce::jmax (1.0, (1.0 - knob) * reverbPot + below * behind / (below + behind));
}
}

//==============================================================================
CarvaoLegadoCircuit::Springs::Springs() : driver (Triode (TriodeType::ecc83())), recovery (Triode (TriodeType::ecc83())), tank (tankType)
{
    {
        auto& n = driver.net;
        const auto in = n.input(), high = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), coil = n.node(), wire = n.node();
        n.capacitor (in, grid, 82.0e-12);                           // C31
        n.resistor (grid, n.ground, 2.2e6);                         // R32
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (cathode, n.ground, 220.0);                      // R33
        n.capacitor (cathode, n.ground, 10.0e-6);                   // C32
        n.resistor (high, plate, 47.0e3);                           // R34
        n.capacitor (plate, coil, 0.047e-6);                        // C33
        n.inductor (coil, wire, coilHenries);
        n.resistor (wire, n.ground, coilOhms);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (wire);
        driver.highVoltage = true;
        driver.tolerance = 2.0e-2;
    }

    {
        auto& n = recovery.net;
        const auto in = n.input(), high = n.input();
        const auto wire = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), after = n.node(), wiper = n.node(), top = n.node();
        n.resistor (in, wire, 200.0);                               // the second coil: 2575 ohms at 1 kHz
        n.inductor (wire, grid, 0.4086);
        n.capacitor (grid, n.ground, 2.2e-9);                       // C34
        n.resistor (grid, n.ground, 220.0e3);                       // R36
        n.capacitor (grid, plate, 27.0e-12 + gridToPlate);          // C60
        n.resistor (cathode, n.ground, 1.5e3);                      // R37
        n.capacitor (cathode, n.ground, 10.0e-6);                   // C35
        n.resistor (high, plate, 220.0e3);                          // R38
        n.capacitor (plate, after, 1.0e-9);                         // C36
        n.resistor (after, wiper, reverbSeries);                    // R39
        knobTop = n.resistor (top, wiper, 0.5 * reverbPot);         // P10
        knobBottom = n.resistor (wiper, n.ground, 0.5 * reverbPot);
        n.resistor (top, n.ground, 1.0e12);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (top);
        recovery.highVoltage = true;
        recovery.tolerance = 2.0e-3;
    }
}

void CarvaoLegadoCircuit::Springs::turn (double knob)
{
    recovery.setOhms (knobTop, reverbPot * (1.0 - knob));
    recovery.setOhms (knobBottom, reverbPot * knob);
}

void CarvaoLegadoCircuit::Springs::prepare (double sampleRate, Pair send, Pair driverSupply, Pair recoverySupply, double knob)
{
    const auto rate = sampleRate / slowdown;
    turn (knob);
    const std::array usual { driver.tolerance, recovery.tolerance };
    driver.tolerance = recovery.tolerance = 1.0e-9;                 // what is missing here would be heard as a thump
    driver.prepare (rate, { send, driverSupply });
    recovery.prepare (rate, { Pair (0.0), recoverySupply });
    driver.tolerance = usual[0];
    recovery.tolerance = usual[1];
    restingDrivers = driver.portCurrent (1);
    restingRecoveries = recovery.portCurrent (1);
    tank.prepare (rate);
    reset();
}

void CarvaoLegadoCircuit::Springs::reset()
{
    driver.reset();
    recovery.reset();
    tank.reset();
    collected = now = step = Pair (0.0);
    drivers = restingDrivers;
    recoveries = restingRecoveries;
    phase = 0;
}

Pair CarvaoLegadoCircuit::Springs::process (Pair send, Pair driverSupply, Pair recoverySupply)
{
    collected = collected + send;
    now = now + step;

    if (++phase == slowdown)
    {
        phase = 0;
        const auto amperes = driver.process ({ collected * Pair (1.0 / slowdown), driverSupply })[0] * Pair (1.0 / coilOhms);
        const auto after = recovery.process ({ tank.process (amperes), recoverySupply })[0];
        step = (after - now) * Pair (1.0 / slowdown);
        collected = Pair (0.0);
        drivers = driver.portCurrent (1);
        recoveries = recovery.portCurrent (1);
    }

    return now;
}

//==============================================================================
CarvaoLegadoCircuit::CarvaoLegadoCircuit()
    : first (Triode (TriodeType::ecc83()), v3b.device (TriodeType::ecc83()), v1a.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      fourth (Triode (TriodeType::ecc83())), clean (Triode (TriodeType::ecc83())), lift (Triode (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 100.0, 0.0, 66.0e-6 },              // mains transformer and diodes, C51, C52, C56
                  { 350.0, 0.0, 22.0e-6 },              // R57, C50
                  { 2.2e3, 0.0, 22.0e-6 },              // R56, C49
                  { 4.7e3, 0.0, 22.0e-6 } } }, 455.0)   // R55, C48
{
    draw();
}

void CarvaoLegadoCircuit::draw()
{
    {
        auto& n = first.net;
        const auto grid = n.input(), high = n.input();
        const std::array<int, 2> cathodes { n.input(), n.input() }, plates { n.input(), n.input() };
        const auto cathode = n.node(), plate = n.node(), both = n.node();
        n.resistor (high, plate, 220.0e3);                          // R3
        n.resistor (cathode, n.ground, 910.0);                      // R2
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C1
        n.capacitor (plate, both, 0.047e-6);                        // C2

        const auto slope = n.node(), bassWiper = n.node(), bassFoot = n.node(), trebleHead = n.node(), trebleWiper = n.node(), trebleFoot = n.node();
        n.resistor (both, slope, 100.0e3);                          // R4
        cleanBassTop = n.resistor (slope, bassWiper, 500.0e3);      // P2
        cleanBassBottom = n.resistor (bassWiper, bassFoot, 500.0e3);
        n.capacitor (slope, bassWiper, 0.0047e-6);                  // C3
        n.capacitor (bassWiper, bassFoot, 0.022e-6);                // C4
        cleanMiddle = n.resistor (bassFoot, n.ground, 12.5e3);      // P3
        n.resistor (bassWiper, trebleWiper, 100.0e3);               // R5
        n.capacitor (both, trebleHead, 250.0e-12);                  // C5
        cleanTrebleTop = n.resistor (trebleHead, trebleWiper, 500.0e3);    // P4
        cleanTrebleBottom = n.resistor (trebleWiper, trebleFoot, 500.0e3);
        n.capacitor (trebleFoot, n.ground, 0.0022e-6);              // C6

        const auto after = n.node(), volume = n.node(), bright = n.node(), gridV3 = n.node();
        n.capacitor (trebleWiper, after, 0.01e-6);                  // C17
        n.resistor (after, volume, 470.0e3);                        // R67
        cleanBright = n.resistor (after, bright, never);            // S6
        n.resistor (bright, n.ground, 4.7e6);                       // R69
        n.capacitor (bright, volume, 330.0e-12);                    // C7
        n.resistor (volume, n.ground, 220.0e3);                     // R66
        cleanVolumeTop = n.resistor (volume, gridV3, 500.0e3);      // P1
        cleanVolumeBottom = n.resistor (gridV3, n.ground, 500.0e3);
        n.capacitor (gridV3, n.ground, 82.0e-12 + gridToCathode);   // C63
        n.capacitor (gridV3, plates[0], v3b.capacitance (gridToPlate));

        const auto lead = n.node(), top = n.node(), gridV1 = n.node();
        leadIn = n.resistor (both, lead, never);                    // L1-A
        leadToGround = n.resistor (lead, n.ground, 50.0);           // R16
        n.capacitor (lead, top, 0.0022e-6);                         // C11
        driveTop = n.resistor (top, gridV1, 250.0e3);               // P5
        driveBottom = n.resistor (gridV1, n.ground, 250.0e3);
        n.capacitor (gridV1, n.ground, 560.0e-12 + gridToCathode);  // C12
        n.capacitor (gridV1, plates[1], v1a.capacitance (gridToPlate));

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (gridV3, cathodes[0], gridV3, n.ground);
        n.port (gridV1, cathodes[1], gridV1, n.ground);
        n.output (gridV3);
        n.output (gridV1);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), low = n.node(), next = n.node();
        n.resistor (high, plate, 220.0e3);                          // R10
        n.capacitor (high, plate, 560.0e-12);                       // C23
        n.resistor (cathode, n.ground, 1.5e3);                      // R9
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C13
        n.capacitor (plate, after, 0.0022e-6);                      // C14
        n.resistor (after, n.ground, 1.0e6);                        // R17
        n.resistor (after, low, 470.0e3);                           // R11
        n.capacitor (after, low, 560.0e-12);                        // C24
        n.capacitor (low, next, 0.0047e-6);                         // C25
        n.resistor (next, n.ground, 68.0e3);                        // R26
        n.capacitor (next, nextPlate, v2b.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (next, nextCathode, next, n.ground);
        n.output (next);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), bright = n.node(), low = n.node(), next = n.node();
        n.resistor (high, plate, 150.0e3);                          // R19
        n.capacitor (high, plate, 1120.0e-12);                      // C38, C16
        n.resistor (cathode, n.ground, 3.3e3);                      // R12
        n.resistor (plate, low, 470.0e3);                           // R62
        n.capacitor (plate, bright, 560.0e-12);                     // C27
        n.resistor (bright, low, 220.0e3);                          // R30
        n.capacitor (low, next, 0.0022e-6);                         // C26
        n.resistor (next, n.ground, 470.0e3);                       // R63
        n.capacitor (next, nextPlate, v2a.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (next, nextCathode, next, n.ground);
        n.output (next);
        n.output (cathode);
        n.output (plate);
    }

    // Both channels end at the relay L1-B, with the springs and the divider of 20 dB behind it.
    const auto toLoop = [] (Netlist& n, int send, int wet)
    {
        const auto divided = n.node();
        n.capacitor (send, n.ground, springsFarads);
        n.resistor (send, divided, 180.0e3);                        // R20
        n.resistor (divided, n.ground, 33.0e3);                     // R21
        n.resistor (divided, n.ground, followerOhms);
        n.output (divided);
        n.output (send);
        return n.resistor (divided, wet, reverbPot);
    };

    {
        auto& n = fourth.net;
        const auto grid = n.input(), high = n.input(), wet = n.input();
        const auto cathode = n.node(), plate = n.node(), start = n.node(), slope = n.node(), bassWiper = n.node(), bassEnd = n.node();
        const auto trebleStart = n.node(), trebleWiper = n.node(), trebleEnd = n.node();
        n.resistor (high, plate, 220.0e3);                          // R13
        n.capacitor (high, plate, 560.0e-12);                       // C18
        n.resistor (cathode, n.ground, 2.2e3);                      // R18
        n.capacitor (cathode, n.ground, 47.0e-6);                   // C15
        n.capacitor (plate, start, 0.01e-6);                        // C8
        n.resistor (start, slope, 100.0e3);                         // R14
        bassTop = n.resistor (slope, bassWiper, 500.0e3);           // P7
        bassBottom = n.resistor (bassWiper, bassEnd, 500.0e3);
        n.capacitor (slope, bassWiper, 0.01e-6);                    // C54
        n.capacitor (bassWiper, bassEnd, 11.12e-9);                 // C28, C47, C57
        middle = n.resistor (bassEnd, n.ground, 12.5e3);            // P8
        n.resistor (bassWiper, trebleWiper, 100.0e3);               // R15
        n.capacitor (start, trebleStart, 250.0e-12);                // C19
        trebleTop = n.resistor (trebleStart, trebleWiper, 500.0e3); // P9
        trebleBottom = n.resistor (trebleWiper, trebleEnd, 500.0e3);
        n.capacitor (trebleEnd, n.ground, 0.0022e-6);               // C21

        const auto after = n.node(), top = n.node(), wiper = n.node(), dark = n.node();
        n.capacitor (trebleWiper, after, 0.033e-6);                 // C22
        n.resistor (after, top, 47.0e3);                            // R58
        volumeTop = n.resistor (top, wiper, 500.0e3);               // P6
        volumeBottom = n.resistor (wiper, n.ground, 500.0e3);
        presence = n.resistor (wiper, dark, 250.0e3);               // P15
        n.capacitor (dark, n.ground, 0.0022e-6);                    // C58
        n.port (grid, cathode);
        n.port (plate, cathode);
        wetOhms[leadChannel] = toLoop (n, wiper, wet);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = clean.net;
        const auto grid = n.input(), high = n.input(), wet = n.input();
        const auto cathode = n.node(), plate = n.node(), send = n.node();
        n.resistor (high, plate, 220.0e3);                          // R7
        n.resistor (cathode, n.ground, 1.5e3);                      // R6
        n.capacitor (plate, send, 0.047e-6);                        // C10
        n.resistor (send, n.ground, 2.2e6);                         // R8
        n.port (grid, cathode);
        n.port (plate, cathode);
        wetOhms[cleanChannel] = toLoop (n, send, wet);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = lift.net;
        const auto in = n.input(), high = n.input(), next = n.input();
        const auto base = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), coupled = n.node();
        n.capacitor (in, base, 0.047e-6);                           // C66
        n.resistor (base, n.ground, followerOhms);
        n.capacitor (n.copy (base, 1.0), grid, 0.01e-6);            // Q5, C37
        n.resistor (grid, n.ground, 1.0e6);                         // R40
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 100.0e3);                          // R31
        n.resistor (cathode, n.ground, 910.0);                      // R41
        n.capacitor (cathode, n.ground, 10.0e-6);                   // C59
        n.capacitor (plate, coupled, 0.047e-6);                     // C39
        n.resistor (coupled, next, 100.0e3);                        // R81
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (plate);
    }

    inverter.draw (ofInverter);
    auto& i = inverter.section.net;
    const auto behind = i.node();
    i.capacitor (inverter.winding, behind, 2.2e-6);                 // C69 has 10 uF, and takes a minute to forget loud notes
    i.resistor (behind, inverter.gridA, 360.0e3);                   // R91
    i.capacitor (behind, inverter.gridA, 10.0e-12);                 // C70
    i.capacitor (inverter.gridA, inverter.plateA, 27.0e-12 + gridToPlate);      // C41

    first.highVoltage = second.highVoltage = third.highVoltage = fourth.highVoltage = clean.highVoltage = lift.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, builtWith, 350.0 / 2.0);              // R72, R73, R76, R77
}

void CarvaoLegadoCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, driveTop, driveBottom, 500.0e3, audioTaper (c.drive));
    pot (first, cleanBassTop, cleanBassBottom, 1.0e6, c.cleanBass);
    pot (first, cleanTrebleTop, cleanTrebleBottom, 1.0e6, c.cleanTreble);
    pot (first, cleanVolumeTop, cleanVolumeBottom, 1.0e6, audioTaper (c.cleanVolume));
    first.setOhms (cleanMiddle, 25.0e3 * audioTaper (c.cleanMiddle));
    first.setOhms (cleanBright, c.cleanPresence ? 1.0 : never);

    pot (fourth, bassTop, bassBottom, 1.0e6, c.bass);
    pot (fourth, trebleTop, trebleBottom, 1.0e6, c.treble);
    pot (fourth, volumeTop, volumeBottom, 1.0e6, c.volume);
    fourth.setOhms (middle, 25.0e3 * audioTaper (c.middle));
    fourth.setOhms (presence, 500.0e3 * audioTaper (c.presence));

    springs.setKnob (c.reverb);
    fourth.setOhms (wetOhms[leadChannel], springsOhms (c.reverb));
    clean.setOhms (wetOhms[cleanChannel], springsOhms (c.reverb));
    open = c.lead ? leadChannel : cleanChannel;

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

/** The relay takes the signal away from Lead. That of Clean is always there, and only its end is let go. */
void CarvaoLegadoCircuit::setMute (size_t channel, bool muted)
{
    if (channel != leadChannel)
        return;

    first.setOhms (leadIn, muted ? never : 1.0);
    first.setOhms (leadToGround, muted ? 50.0 : 4.7e6);
}

void CarvaoLegadoCircuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    fourth.refresh();
    clean.refresh();
    output.section.refresh();
}

Supply<4>::Volts CarvaoLegadoCircuit::getDraws() const
{
    const auto preamp = first.portCurrent (1) + second.portCurrent (1) + third.portCurrent (1) + fourth.portCurrent (1) + clean.portCurrent (1) + lift.portCurrent (1);
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current() + springs.driverCurrent(), preamp + springs.recoveryCurrent() };
}

void CarvaoLegadoCircuit::setTolerance (double signal, double power)
{
    second.tolerance = third.tolerance = fourth.tolerance = clean.tolerance = lift.tolerance = inverter.section.tolerance = signal;
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    output.section.tolerance = power;
}

void CarvaoLegadoCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);
    setMute (leadChannel, true);
    doorStep = 1.0 / (0.01 * rate);
    awakeFor = (int) (0.3 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    now = {};
    now.tubes = { Tube { Pair (1.4), Pair (187.0) }, Tube { Pair (1.4), Pair (187.0) } };
    now.v2b = { Pair (2.4), Pair (280.0) };
    now.v2a = { Pair (1.7), Pair (217.0) };
    now.inverterGrid = Pair (104.0);
    Supply<4>::Volts draws { Pair (0.075), Pair (0.01), Pair (6.0e-3), Pair (7.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        auto& g = now.grids;
        g = first.prepare (rate, { zero, v[early], v3b.cathode (g[0], now.tubes[0].cathode), v1a.cathode (g[1], now.tubes[1].cathode), v3b.plate (g[0], now.tubes[0].plate), v1a.plate (g[1], now.tubes[1].plate) });
        const auto afterV3b = clean.prepare (rate, { g[0], v[early], zero });
        const auto afterV1a = second.prepare (rate, { g[1], v[early], v2b.cathode (now.gridV2b, now.v2b.cathode), v2b.plate (now.gridV2b, now.v2b.plate) });
        now.gridV2b = afterV1a[0];
        const auto afterV2b = third.prepare (rate, { now.gridV2b, v[early], v2a.cathode (now.gridV2a, now.v2a.cathode), v2a.plate (now.gridV2a, now.v2a.plate) });
        now.gridV2a = afterV2b[0];
        const auto afterV2a = fourth.prepare (rate, { now.gridV2a, v[early], zero });
        springs.prepare (rate, zero, v[late], v[early], c.reverb);
        const auto afterV3a = lift.prepare (rate, { zero, v[early], now.inverterGrid });
        const auto afterV5 = inverter.section.prepare (rate, { afterV3a[0], v[late], zero, zero });
        output.prepare (rate, afterV5[inverter.upper], afterV5[inverter.lower], v[anodes], v[screens]);

        now.tubes = { Tube { afterV3b[2], afterV3b[3] }, Tube { afterV1a[1], afterV1a[2] } };
        now.v2b = { afterV2b[1], afterV2b[2] };
        now.v2a = { afterV2a[2], afterV2a[3] };
        now.returns = { afterV3b[0], afterV2a[0] };
        now.sends = { afterV3b[1], afterV2a[1] };
        now.inverterGrid = afterV5[inverter.firstGrid];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = now;
    resting.tubes = { Tube { v3b.cathode (now.grids[0], now.tubes[0].cathode), v3b.plate (now.grids[0], now.tubes[0].plate) },
                      Tube { v1a.cathode (now.grids[1], now.tubes[1].cathode), v1a.plate (now.grids[1], now.tubes[1].plate) } };
    resting.v2b = { v2b.cathode (now.gridV2b, now.v2b.cathode), v2b.plate (now.gridV2b, now.v2b.plate) };
    resting.v2a = { v2a.cathode (now.gridV2a, now.v2a.cathode), v2a.plate (now.gridV2a, now.v2a.plate) };
    reset (c);
}

void CarvaoLegadoCircuit::reset (const Controls& c)
{
    change (c);
    for (size_t i = 0; i < doors.size(); ++i)
    {
        setMute (i, i != open);
        doors[i] = { i == open ? 1.0 : 0.0, i == open ? awakeFor : 0 };
    }

    first.reset();
    second.reset();
    third.reset();
    fourth.reset();
    clean.reset();
    lift.reset();
    springs.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    now = resting;
}

/** Tubes that are not solved for a while rest, and draw the current of that. It also counts for the supply of the others. */
void CarvaoLegadoCircuit::sleep (size_t channel)
{
    if (channel == cleanChannel)
    {
        clean.reset();
    }
    else
    {
        second.reset();
        third.reset();
        fourth.reset();
        now.gridV2b = resting.gridV2b;
        now.gridV2a = resting.gridV2a;
        now.v2b = resting.v2b;
        now.v2a = resting.v2a;
    }

    now.tubes[channel] = resting.tubes[channel];
    now.sends[channel] = resting.sends[channel];
    now.returns[channel] = resting.returns[channel];
}

Pair CarvaoLegadoCircuit::process (Pair in)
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

    now.grids = first.process ({ in, v[early], now.tubes[0].cathode, now.tubes[1].cathode, now.tubes[0].plate, now.tubes[1].plate });
    std::array<Pair, 2> grids;
    for (size_t i = 0; i < grids.size(); ++i)
        grids[i] = resting.grids[i] + (now.grids[i] - resting.grids[i]) * Pair (doors[i].level);

    // What the tubes behind the doors do follows from what they hear, not from what is in front of the doors.
    if (doors[cleanChannel].stillAwake > 0)
    {
        const auto after = clean.process ({ grids[0], v[early], now.wet });
        now.returns[cleanChannel] = after[0];
        now.sends[cleanChannel] = after[1];
        now.tubes[0] = { v3b.cathode (grids[0], after[2]), v3b.plate (grids[0], after[3]) };
    }

    if (doors[leadChannel].stillAwake > 0)
    {
        const auto afterV1a = second.process ({ grids[1], v[early], now.v2b.cathode, now.v2b.plate });
        now.gridV2b = afterV1a[0];
        now.tubes[1] = { v1a.cathode (grids[1], afterV1a[1]), v1a.plate (grids[1], afterV1a[2]) };
        const auto afterV2b = third.process ({ now.gridV2b, v[early], now.v2a.cathode, now.v2a.plate });
        now.gridV2a = afterV2b[0];
        now.v2b = { v2b.cathode (now.gridV2b, afterV2b[1]), v2b.plate (now.gridV2b, afterV2b[2]) };
        const auto after = fourth.process ({ now.gridV2a, v[early], now.wet });
        now.v2a = { v2a.cathode (now.gridV2a, after[2]), v2a.plate (now.gridV2a, after[3]) };
        now.returns[leadChannel] = after[0];
        now.sends[leadChannel] = after[1];
    }

    // The channel that goes out takes its share of the springs along.
    const auto closing = Pair (doors[cleanChannel].level), opening = Pair (doors[leadChannel].level), all = closing + opening;
    const auto mix = [&] (const std::array<Pair, 2>& both) { return (both[cleanChannel] * closing + both[leadChannel] * opening) / all; };
    const auto returned = mix (now.returns);
    now.wet = springs.process (mix (now.sends), v[late], v[early]);

    const auto afterV3a = lift.process ({ returned, v[early], now.inverterGrid });
    const auto afterV5 = inverter.section.process ({ afterV3a[0], v[late], now.feedback, Pair (0.0) });
    output.process (afterV5[inverter.upper], afterV5[inverter.lower], v[anodes], v[screens]);
    now.inverterGrid = afterV5[inverter.firstGrid];
    now.feedback = fromSpeaker.late (now.strong, output.windingVolts (feedbackWinding), afterV5[inverter.upper], afterV5[inverter.lower]);

    supply.process (getDraws());
    return output.speakerVolts();
}

CarvaoLegadoCircuit::Rest CarvaoLegadoCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
