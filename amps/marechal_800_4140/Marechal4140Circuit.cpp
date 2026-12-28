#include "Marechal4140Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 4.0;                             // ohms: the tap of the lowest one
constexpr double open = 1.0e9;
constexpr double bleeder = 112.0e3;                                 // two of 56 kOhm across C28 and C29

constexpr NextGrid v1b { 0.0, 45.0 }, v7a { 0.7, 10.0 }, v3a { 0.6, 20.0 }, v3b { 0.7, 12.0 }, v6 { 0.25, 10.0 };
constexpr StrongFeedback fromSpeaker { { -0.3 }, 0.1 };

/** No data for the original one, Marshall C2668. These are measurements of a Hammond 1750U, sold as a replacement in 100 watt
    Marshalls, the same as in Marechal2203Circuit. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** Its own two speakers of 16 ohms side by side. */
constexpr SpeakerLoad builtWith { 8.0, 6.5, 0.2e-3, 0.45e-3, 11.0, 90.0, 40.0, 5.0 };

/** What Marshall draws behind the second tube of each channel. Returns the wiper of Treble. */
int drawTone (Netlist& n, int plate, int& trebleTop, int& trebleBottom, int& bass, int& middle)
{
    const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), foot = n.node();
    n.capacitor (plate, top, 250.0e-12);                            // C6, C17
    trebleTop = n.resistor (top, wiper, 125.0e3);                   // VR2, VR7
    trebleBottom = n.resistor (wiper, bottom, 125.0e3);
    n.resistor (plate, slope, 82.0e3);                              // R48, R31
    n.capacitor (slope, bottom, 0.047e-6);                          // C7, C18
    n.capacitor (slope, foot, 0.047e-6);                            // C8, C19
    bass = n.resistor (bottom, foot, 500.0e3);                      // VR4, VR9
    middle = n.resistor (foot, n.ground, 12.5e3);                   // VR3, VR8
    return wiper;
}
}

Marechal4140Circuit::Marechal4140Circuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83()), v7a.device (TriodeType::ecc83())),
      tone1 (Triode (TriodeType::ecc83()), v3a.device (TriodeType::ecc83())),
      tone2 (Triode (TriodeType::ecc83())),
      mixer (Triode (TriodeType::ecc83()), v3b.device (TriodeType::ecc83())),
      lift (Triode (TriodeType::ecc83()), v6.device (TriodeType::ecc83())),
      // R13, C11, R15, R16, 5 nF, R18, R17, C14, VR5, and what R20 leads to. The springs are a Hammond 4FB2A1C.
      reverb ({ &TriodeType::ecc83(), 1.0e6, 500.0e-12, 1.0e6, 820.0, 5.0e-9, 100.0e3, 820.0, 0.0, 2.0e-9, 0.0, 250.0e3, false, 775.0e3, 25.0e-6, 0.0, SpringTank::medium }),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 110.0, 0.0, 50.0e-6 },              // mains transformer, two of 100 uF
                  { 115.0, 5.0, 50.0e-6 },              // choke 1411-263, two of 100 uF
                  { 10.0e3, 0.0, 100.0e-6 },            // two of 50 uF side by side
                  { 10.0e3, 0.0, 50.0e-6 },
                  { 10.0e3, 0.0, 50.0e-6, late } } }, 470.0)
{
    draw();
}

void Marechal4140Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high1 = n.input(), high2 = n.input(), cathodeV1b = n.input(), plateV1b = n.input(), cathodeV7a = n.input(), plateV7a = n.input();
        const auto grid1 = n.node(), grid2 = n.node();
        jacks.draw (n, in, grid1, grid2, 68.0e3);                   // R1, R2, R24, R25

        const auto cathode1 = n.node(), plate1 = n.node(), under = n.node(), hot1 = n.node(), behind = n.node(), wiper1 = n.node();
        n.capacitor (grid1, plate1, gridToPlate);
        n.resistor (high1, plate1, 100.0e3);                        // R4
        n.resistor (cathode1, n.ground, 4.7e3);                     // R5
        n.capacitor (cathode1, under, 0.47e-6);                     // C2
        boost = n.resistor (under, n.ground, 100.0e3);              // R6 and the switch
        n.capacitor (plate1, hot1, 0.022e-6);                       // C3
        top1 = n.resistor (hot1, wiper1, 500.0e3);                  // VR1
        bottom1 = n.resistor (wiper1, n.ground, 500.0e3);
        n.capacitor (hot1, behind, 250.0e-12);                      // C4
        bright = n.resistor (behind, wiper1, open);
        n.capacitor (wiper1, plateV1b, v1b.capacitance (gridToPlate) + gridToCathode);

        const auto cathode2 = n.node(), plate2 = n.node(), hot2 = n.node(), wiper2 = n.node();
        n.capacitor (grid2, plate2, gridToPlate);
        n.resistor (high2, plate2, 100.0e3);                        // R27
        n.resistor (cathode2, n.ground, 4.7e3);                     // R28
        n.capacitor (plate2, hot2, 0.022e-6);                       // C16
        top2 = n.resistor (hot2, wiper2, 500.0e3);                  // VR6
        bottom2 = n.resistor (wiper2, n.ground, 500.0e3);
        n.capacitor (wiper2, plateV7a, v7a.capacitance (gridToPlate) + gridToCathode);

        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.port (wiper1, cathodeV1b, wiper1, n.ground);
        n.port (wiper2, cathodeV7a, wiper2, n.ground);
        n.output (wiper1);
        n.output (wiper2);
    }

    {
        auto& n = tone1.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node();
        n.resistor (high, plate, 100.0e3);                          // R7
        n.resistor (cathode, n.ground, 1.5e3);                      // R8
        n.capacitor (cathode, n.ground, 25.0e-6);                   // C5
        const auto wiper = drawTone (n, plate, knobs1.trebleTop, knobs1.trebleBottom, knobs1.bass, knobs1.middle), nextGrid = n.node();
        n.resistor (wiper, nextGrid, 680.0e3);                      // R9
        n.capacitor (wiper, nextGrid, 100.0e-12);                   // C9
        n.resistor (nextGrid, n.ground, 120.0e3);                   // R10
        n.capacitor (nextGrid, nextPlate, v3a.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = tone2.net;
        const auto grid = n.input(), high = n.input(), meeting = n.input();
        const auto cathode = n.node(), plate = n.node();
        n.resistor (high, plate, 100.0e3);                          // R29
        n.resistor (cathode, n.ground, 2.7e3);                      // R30
        const auto wiper = drawTone (n, plate, knobs2.trebleTop, knobs2.trebleBottom, knobs2.bass, knobs2.middle);
        n.resistor (wiper, meeting, 1.0e6);                         // R32

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (wiper);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = mixer.net;
        const auto grid = n.input(), high = n.input(), wet = n.input(), channel2 = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node(), toSprings = n.node(), driver = n.node();
        n.resistor (high, plate, 100.0e3);                          // R11
        n.resistor (cathode, n.ground, 2.7e3);                      // R12
        n.capacitor (plate, after, 0.047e-6);                       // C10
        n.resistor (after, nextGrid, 6.8e6);                        // R19
        n.resistor (nextGrid, wet, 470.0e3);                        // R20
        n.resistor (nextGrid, channel2, 1.0e6);                     // R32
        n.resistor (nextGrid, n.ground, 470.0e3);                   // R21
        n.capacitor (nextGrid, nextPlate, v3b.capacitance (gridToPlate) + gridToCathode);
        n.resistor (after, toSprings, 1.0e6);                       // what drives the springs is also a load: R13, C11, R15
        n.capacitor (toSprings, driver, 500.0e-12);
        n.resistor (driver, n.ground, 1.0e6);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (after);
    }

    {
        auto& n = lift.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R22
        n.resistor (cathode, n.ground, 4.7e3);                      // R23
        n.capacitor (plate, nextGrid, 0.01e-6);                     // C20
        n.resistor (nextGrid, tail, 270.0e3);                       // R33
        n.capacitor (nextGrid, nextPlate, v6.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // R39, R40, R35, R36, R34, R37, R38, C21, C22 and C23, R41 and R42, four of 1.5 kOhm. Four power tubes put 15.2 pF at each
    // grid, and 1.1 pF from there to the anode. The bias is not on the drawing, see the docs.
    circuit::LongTail<6>::Parts parts { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 22.0e3, 100.0e3, 0.1e-6, 0.022e-6, 220.0e3, 1.5e3 / 2.0, 33.0e-12, -40.4, fromSpeaker };
    parts.master = 1.0e6;                                           // VR10
    parts.afterMaster = 0.022e-6;                                   // C24, C25
    inverter.draw (parts);

    output.draw (transformer, builtWith, 1.5e3 / 2.0);
    forAllButReverb ([] (auto& section) { section.highVoltage = true; });
}

void Marechal4140Circuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    const auto turn = [&pot] (auto& section, const Tone& t, double treble, double middle, double bass)
    {
        pot (section, t.trebleTop, t.trebleBottom, 250.0e3, treble);
        section.setOhms (t.middle, 25.0e3 * middle);
        section.setOhms (t.bass, 1.0e6 * audioTaper (bass));
    };

    pot (first, top1, bottom1, 1.0e6, audioTaper (c.volume1));
    pot (first, top2, bottom2, 1.0e6, audioTaper (c.volume2));
    first.setOhms (boost, c.boost ? 1.0 : 100.0e3);
    first.setOhms (bright, c.bright ? 1.0 : open);
    turn (tone1, knobs1, c.treble1, c.middle1, c.bass1);
    turn (tone2, knobs2, c.treble2, c.middle2, c.bass2);
    reverb.setKnob (c.reverb);
    inverter.setMaster (audioTaper (c.master));
    jacks.turn (c.input);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Marechal4140Circuit::setControls (const Controls& c)
{
    change (c);
    forAllButReverb ([] (auto& section) { section.refresh(); });
}

Supply<5>::Volts Marechal4140Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent() + reverb.driverCurrent() + supply.volts[screens] * Pair (1.0 / bleeder),
             inverter.current() + mixer.portCurrent (1) + lift.portCurrent (1),
             first.portCurrent (1) + tone1.portCurrent (1) + reverb.recoveryCurrent(),
             first.portCurrent (3) + tone2.portCurrent (1) };
}

void Marechal4140Circuit::setTolerance (double signal, double power)
{
    forAllButReverb ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void Marechal4140Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jacks.prepare (rate);
    change (c);
    jacks.jump (first);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g1b = zero, g7a = zero, g3a = zero, g3b = zero, g6 = Pair (70.0);
    Tube t1b { Pair (1.3), Pair (200.0) }, t7a { Pair (2.0), Pair (220.0) }, t3a = t7a, t3b { Pair (2.5), Pair (240.0) }, t6 { Pair (72.0), Pair (260.0) };
    auto tail = g6, meeting = zero, send = zero;
    Supply<5>::Volts draws { Pair (0.13), Pair (0.02), Pair (4.0e-3), Pair (2.5e-3), Pair (2.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto grids = first.prepare (rate, { zero, v[early1], v[early2], v1b.cathode (g1b, t1b.cathode), v1b.plate (g1b, t1b.plate), v7a.cathode (g7a, t7a.cathode), v7a.plate (g7a, t7a.plate) });
        g1b = grids[0];
        g7a = grids[1];
        const auto after1 = tone1.prepare (rate, { g1b, v[early1], v3a.cathode (g3a, t3a.cathode), v3a.plate (g3a, t3a.plate) });
        const auto after2 = tone2.prepare (rate, { g7a, v[early2], meeting });
        g3a = after1[0];
        const auto afterMixer = mixer.prepare (rate, { g3a, v[late], zero, after2[0], v3b.cathode (g3b, t3b.cathode), v3b.plate (g3b, t3b.plate) });
        g3b = meeting = afterMixer[0];
        send = afterMixer[3];
        const auto afterLift = lift.prepare (rate, { g3b, v[late], v6.cathode (g6, t6.cathode), v6.plate (g6, t6.plate), tail });
        reverb.prepare (rate, send, v[screens], v[early1], c.reverb);

        g6 = inverter.findGrid (rate, { g6, v[late], zero, zero }, tail - afterLift[0]);
        const auto afterV6 = inverter.section.prepare (rate, { g6, v[late], zero, zero });
        output.prepare (rate, afterV6[inverter.upper], afterV6[inverter.lower], v[anodes], v[screens]);

        t1b = { after1[1], after1[2] };
        t7a = { after2[1], after2[2] };
        t3a = { afterMixer[1], afterMixer[2] };
        t3b = { afterLift[1], afterLift[2] };
        t6 = { afterV6[inverter.cathode], afterV6[inverter.plate] };
        tail = afterV6[inverter.tail];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& next, Pair grid, const Tube& t) { return Tube { next.cathode (grid, t.cathode), next.plate (grid, t.plate) }; };
    resting = { seen (v1b, g1b, t1b), seen (v7a, g7a, t7a), seen (v3a, g3a, t3a), seen (v3b, g3b, t3b), seen (v6, g6, t6), tail, meeting, zero, zero, {} };
    reset (c);
}

void Marechal4140Circuit::reset (const Controls& c)
{
    change (c);
    jacks.jump (first);
    forAllButReverb ([] (auto& section) { section.reset(); });
    reverb.reset();
    output.reset();
    supply.reset();
    now = resting;
}

Pair Marechal4140Circuit::process (Pair in)
{
    if (jacks.process (first))
        first.refresh();

    const auto& v = supply.volts;
    const auto grids = first.process ({ in, v[early1], v[early2], now.v1b.cathode, now.v1b.plate, now.v7a.cathode, now.v7a.plate });
    const auto after1 = tone1.process ({ grids[0], v[early1], now.v3a.cathode, now.v3a.plate });
    now.v1b = { v1b.cathode (grids[0], after1[1]), v1b.plate (grids[0], after1[2]) };
    const auto after2 = tone2.process ({ grids[1], v[early2], now.meeting });
    now.v7a = { v7a.cathode (grids[1], after2[1]), v7a.plate (grids[1], after2[2]) };

    const auto afterMixer = mixer.process ({ after1[0], v[late], now.wet, after2[0], now.v3b.cathode, now.v3b.plate });
    now.v3a = { v3a.cathode (after1[0], afterMixer[1]), v3a.plate (after1[0], afterMixer[2]) };
    now.meeting = afterMixer[0];
    now.wet = reverb.process (afterMixer[3], v[screens], v[early1]);

    const auto afterLift = lift.process ({ now.meeting, v[late], now.v6.cathode, now.v6.plate, now.tail });
    now.v3b = { v3b.cathode (now.meeting, afterLift[1]), v3b.plate (now.meeting, afterLift[2]) };

    const auto afterV6 = inverter.section.process ({ afterLift[0], v[late], now.feedback, Pair (0.0) });
    output.process (afterV6[inverter.upper], afterV6[inverter.lower], v[anodes], v[screens]);
    now.v6 = { v6.cathode (afterLift[0], afterV6[inverter.cathode]), v6.plate (afterLift[0], afterV6[inverter.plate]) };
    now.tail = afterV6[inverter.tail];
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), afterV6[inverter.upper], afterV6[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Marechal4140Circuit::Rest Marechal4140Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
