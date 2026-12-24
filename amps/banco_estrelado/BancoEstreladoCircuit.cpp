#include "BancoEstreladoCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 4.0;                             // ohms
constexpr double closed = 1.0, tenMegohm = 10.0e6;
constexpr double fullVolts = 456.0, halfVolts = 461.2;              // at the anodes, with four power tubes and with two
constexpr double loopAmperes = 1.56e-3 + 1.0e-3;                    // V3a and V3b, which are bypassed but still draw their current

constexpr NextGrid v1 { 0.0, 50.0 }, v2b { 0.0, 55.0 }, v2a { 0.0, 50.0 }, v5 { 0.5, 25.0 };
constexpr Feedback fromSpeaker { -0.7 };

/** Mesa's 562105. A replacement is sold with 2000 ohms. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.37e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** The part of a tube that all four have in common: 100 kilohms at the plate, 1.5 kilohms at the cathode. */
struct Nodes { int cathode, plate; };

Nodes drawTube (Netlist& n, int high, double cathodeFarads)
{
    const Nodes t { n.node(), n.node() };
    n.resistor (high, t.plate, 100.0e3);
    n.resistor (t.cathode, n.ground, 1.5e3);
    n.capacitor (t.cathode, n.ground, cathodeFarads);
    return t;
}

/** Ends a section in front of the grid of the next tube. */
void drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
}
}

BancoEstreladoCircuit::BancoEstreladoCircuit()
    : drive (Triode (TriodeType::ecc83()), v1.device (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83()), TriodeGrid { &TriodeType::ecc83(), 1.0 }),
      third (Triode (TriodeType::ecc83()), Zeners (15.7), v5.device (TriodeType::ecc83())),
      reverb ({ &TriodeType::ecc83(), 470.0e3, 1.0e-6, 150.0e3, 1.5e3, 750.0e-12, 100.0e3, 2.2e3, 1.0e-6, 3.0e-9, 56.0e3, 250.0e3, true, 1.0e12, 1.0e-6, 22.0e3 }),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 110.0e-6 },             // mains transformer, two 220 uF in series
                  { 60.0, 5.0, 30.0e-6 },               // choke
                  { 5.6e3, 0.0, 30.0e-6 },
                  { 10.3e3, 0.0, 30.0e-6 },             // 5.6 and 4.7 kilohms
                  { 6.8e3, 0.0, 30.0e-6 } } }, fullVolts)
{
    draw();
}

void BancoEstreladoCircuit::draw()
{
    {
        auto& n = drive.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 15.0e-6);
        const auto after = n.node(), wiper = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 5.0e-9);
        n.resistor (after, n.ground, 1.0e6);
        n.resistor (after, wiper, 220.0e3);
        driveTop = n.resistor (wiper, nextGrid, 500.0e3);           // the signal enters at the wiper
        driveBottom = n.resistor (wiper, n.ground, 500.0e3);
        n.resistor (nextGrid, n.ground, 220.0e3);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1);
        n.output (nextGrid);
    }

    {
        auto& n = tone.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 15.0e-6);
        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), mid = n.node(), thick = n.node(), thicker = n.node();
        n.capacitor (plate, top, 250.0e-12);
        n.capacitor (plate, thick, 250.0e-12);
        n.capacitor (plate, thicker, 500.0e-12);
        thickOhms = n.resistor (thick, wiper, tenMegohm);
        thickerOhms = n.resistor (thicker, wiper, tenMegohm);
        n.resistor (plate, slope, 100.0e3);
        n.capacitor (slope, bottom, 0.1e-6);
        n.capacitor (slope, mid, 0.047e-6);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, mid, 125.0e3);
        middleOhms = n.resistor (mid, n.ground, 5.0e3);

        const auto bright = n.node(), out = n.node(), nextGrid = n.node();
        gainTop = n.resistor (wiper, out, 500.0e3);
        gainBottom = n.resistor (out, n.ground, 500.0e3);
        n.capacitor (wiper, bright, 120.0e-12);
        n.resistor (bright, out, 82.0e3);
        n.resistor (out, nextGrid, 100.0e3);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2b);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), wet = n.input();
        const auto [cathode, plate] = drawTube (n, high, 15.0e-6);
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, nextGrid, 2.2e6);
        n.capacitor (after, nextGrid, 20.0e-12);
        pad = n.resistor (nextGrid, n.ground, 680.0e3);
        wetOhms = n.resistor (wet, nextGrid, 500.0e3);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2a);

        // The way to V4b, as a load. Its grid cuts off loud signals at about the 3 volts of its cathode, and so shifts this whole stage.
        const auto driver = n.node(), driverCathode = n.supply (3.0);
        n.resistor (after, driver, 470.0e3);
        n.resistor (driver, n.ground, 150.0e3);
        n.port (driver, driverCathode);

        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (after);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto [cathode, plate] = drawTube (n, high, 100.0e-6);
        const auto after = n.node(), top = n.node(), wiper = n.node(), dull = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, top, 220.0e3);
        masterTop = n.resistor (top, wiper, 500.0e3);
        masterBottom = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (wiper, dull, 1.0e-9);
        presence = n.resistor (dull, n.ground, 500.0e3);
        n.capacitor (dull, n.ground, 120.0e-12);
        n.capacitor (wiper, nextGrid, 3.0e-9);
        n.resistor (nextGrid, tail, 330.0e3);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (wiper, n.ground);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v5);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // Four power tubes put 10 pF at each grid, and 0.6 pF from there to the anode.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 15.0e3, 1.0e6, 100.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 2.2e3 / 2.0, 17.0e-12, -51.0, fromSpeaker, 330.0e3 });
    inverter.section.net.capacitor (inverter.lowerSide, Netlist::ground, 120.0e-12);         // across the 100 kilohms, behind a large capacitor

    output.draw (transformer, builtWith, 470.0 / 2.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

BancoEstreladoCircuit::Switches BancoEstreladoCircuit::getSwitches (const Controls& c)
{
    return { c.second ? 1 : 0, c.second ? c.thick : 0, c.second && c.driveOn, c.half[c.second ? 1 : 0] };
}

/** Sets everything for the channel that is on now. */
void BancoEstreladoCircuit::turn()
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    const auto& k = wanted.channels[(size_t) now.channel];
    pot (tone, trebleTop, trebleBottom, 250.0e3, audioTaper (k.treble));
    pot (tone, gainTop, gainBottom, 1.0e6, audioTaper (k.gain));
    tone.setOhms (bassOhms, 250.0e3 * audioTaper (k.bass));
    tone.setOhms (middleOhms, 10.0e3 * k.middle);
    tone.setOhms (thickOhms, now.thick == 1 ? closed : tenMegohm);
    tone.setOhms (thickerOhms, now.thick == 2 ? closed : tenMegohm);
    pot (drive, driveTop, driveBottom, 1.0e6, audioTaper (wanted.drive));

    second.setOhms (pad, now.channel == 0 ? 680.0e3 : 1010.0e3);
    second.setOhms (wetOhms, 470.0e3 + reverb.sourceOhms (k.reverb));
    pot (third, masterTop, masterBottom, 1.0e6, audioTaper (k.master));
    third.setOhms (presence, 1.0e6 * audioTaper (k.presence));

    // At 50 watts two of the power tubes lose the way to ground at their cathodes.
    const auto tubes = now.half ? 1.0 : 2.0;
    std::get<0> (output.section.devices).count = std::get<1> (output.section.devices).count = tubes;
    std::get<2> (inverter.section.devices).count = std::get<3> (inverter.section.devices).count = tubes;
    inverter.setStoppers (2.2e3 / tubes);
    output.setScreenOhms (470.0 / tubes);

    if (wanted.speaker != nullptr && std::exchange (speaker, wanted.speaker) != wanted.speaker)
        output.connect (*wanted.speaker);
}

void BancoEstreladoCircuit::refresh()
{
    drive.refresh();
    tone.refresh();
    second.refresh();
    third.refresh();
    inverter.section.refresh();
    output.section.refresh();
    reverb.setKnob (wanted.channels[(size_t) now.channel].reverb);
}

void BancoEstreladoCircuit::setControls (const Controls& c)
{
    wanted = c;
    turn();
    refresh();
}

Supply<5>::Volts BancoEstreladoCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent() + reverb.driverCurrent(), inverter.current(),
             second.portCurrent (1) + third.portCurrent (1) + reverb.recoveryCurrent() + Pair (loopAmperes), drive.portCurrent (1) + tone.portCurrent (1) };
}

void BancoEstreladoCircuit::setTolerance (double signal, double power)
{
    drive.tolerance = tone.tolerance = 0.25 * signal;               // their signals are the smallest
    second.tolerance = third.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

void BancoEstreladoCircuit::prepare (double rate, const Controls& c)
{
    wanted = c;
    now = getSwitches (c);
    supply.prepare (rate);
    turn();
    muteStep = 1.0 / (0.005 * rate);
    mutePause = (int) (0.03 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    const auto knob = c.channels[(size_t) now.channel].reverb;
    auto g1 = zero, g2b = zero, g2a = zero, g5 = Pair (45.0);
    const Tube usual { Pair (1.5), Pair (210.0) };
    memory = { usual, usual, usual, { Pair (47.0), Pair (258.0) }, g5, zero, zero };
    Supply<5>::Volts draws { Pair (0.12), Pair (0.012), Pair (3.0e-3), Pair (3.3e-3), Pair (2.0e-3) };
    supply.setIdle (now.half ? halfVolts : fullVolts);
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g1 = drive.prepare (rate, { zero, v[early], v1.cathode (g1, memory.v1.cathode), v1.plate (g1, memory.v1.plate) })[0];
        const auto after1 = tone.prepare (rate, { now.drive ? g1 : zero, v[early], v2b.cathode (g2b, memory.v2b.cathode), v2b.plate (g2b, memory.v2b.plate) });
        g2b = after1[0];
        const auto after2b = second.prepare (rate, { g2b, v[middle], v2a.cathode (g2a, memory.v2a.cathode), v2a.plate (g2a, memory.v2a.plate), zero });
        g2a = after2b[0];
        const auto after2a = third.prepare (rate, { g2a, v[middle], v5.cathode (g5, memory.v5.cathode), v5.plate (g5, memory.v5.plate), memory.tail });
        g5 = inverter.findGrid (rate, { g5, v[late], zero, zero }, memory.tail - after2a[0]);
        const auto after5 = inverter.section.prepare (rate, { g5, v[late], zero, zero });
        output.prepare (rate, after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);
        if (round % 3 == 0)                                         // slow, and its tubes need little of the supply
            reverb.prepare (rate, after2b[3], v[screens], v[middle], knob);

        memory = { { after1[1], after1[2] }, { after2b[1], after2b[2] }, { after2a[1], after2a[2] }, { after5[inverter.cathode], after5[inverter.plate] }, after5[inverter.tail], zero, zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v1, g1, memory.v1), seen (v2b, g2b, memory.v2b), seen (v2a, g2a, memory.v2a), seen (v5, g5, memory.v5), memory.tail, zero, zero };
    reset (c);
}

void BancoEstreladoCircuit::reset (const Controls& c)
{
    wanted = c;
    now = getSwitches (c);
    turn();
    refresh();
    mute = 1.0;
    mutedFor = 0;
    drive.reset();
    tone.reset();
    second.reset();
    third.reset();
    inverter.section.reset();
    output.reset();
    reverb.reset();
    supply.reset();
    memory = resting;
}

Pair BancoEstreladoCircuit::process (Pair in)
{
    if (const auto next = getSwitches (wanted); next != now)
    {
        mute = juce::jmax (0.0, mute - muteStep);
        if (mute <= 0.0)
        {
            if (next.drive != now.drive)                            // without a signal this tube rests, also for the supply
            {
                drive.reset();
                memory.v1 = resting.v1;
            }

            now = next;
            mutedFor = mutePause;
            turn();
            refresh();
        }
    }
    else if (mutedFor > 0)
        --mutedFor;
    else
        mute = juce::jmin (1.0, mute + muteStep);

    const auto& v = supply.volts;
    const auto g1 = now.drive ? drive.process ({ in, v[early], memory.v1.cathode, memory.v1.plate })[0] : in;
    const auto after1 = tone.process ({ g1, v[early], memory.v2b.cathode, memory.v2b.plate });
    const auto after2b = second.process ({ after1[0], v[middle], memory.v2a.cathode, memory.v2a.plate, memory.wet });
    const auto after2a = third.process ({ after2b[0] * Pair (mute), v[middle], memory.v5.cathode, memory.v5.plate, memory.tail });
    const auto after5 = inverter.section.process ({ after2a[0], v[late], memory.feedback, Pair (0.0) });
    output.process (after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

    memory.v1 = { v1.cathode (g1, after1[1]), v1.plate (g1, after1[2]) };
    memory.v2b = { v2b.cathode (after1[0], after2b[1]), v2b.plate (after1[0], after2b[2]) };
    memory.v2a = { v2a.cathode (after2b[0], after2a[1]), v2a.plate (after2b[0], after2a[2]) };
    memory.v5 = { v5.cathode (after2a[0], after5[inverter.cathode]), v5.plate (after2a[0], after5[inverter.plate]) };
    memory.tail = after5[inverter.tail];
    memory.wet = reverb.process (after2b[3], v[screens], v[middle]);
    memory.feedback = fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), after5[inverter.upper], after5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BancoEstreladoCircuit::Rest BancoEstreladoCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / (now.half ? 2.0 : 4.0);
    return r;
}
}
