#include "BomSilvaCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, open = 1.0e9, noFarads = 1.0e-13;

/** The capacitor at the plate of V2 leaves that tube less gain where the prediction counts. V4b has a large resistor at its cathode. */
constexpr NextGrid v2 { 0.0, 25.0 }, v3 { 0.0, 50.0 }, v4a { 0.0, 55.0 }, v4b { 0.85, 12.0 }, v6 { 0.5, 10.0 };
constexpr StrongFeedback fromSpeaker { { -0.4 }, 0.5 };

/** No data for the original transformer. Hammond 1750N, sold for 50 watt Marshalls with the same two tubes. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 3200.0, 18.3, 13.41e-3, 84.9, 0.770, 16.0, 1.5e-9 };

/** A cabinet with two Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 115.0, 85.0, 6.0 };

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

BomSilvaCircuit::BomSilvaCircuit()
    : first (Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83()), v4a.device (TriodeType::ecc83())),
      cleanTube (Triode (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v4b.device (TriodeType::ecc83())),
      loop (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v6.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 1.0),
      output (PentodeType::el34(), 1.0),
      supply ({ { { 120.0, 0.0, 50.0e-6 },              // no drawing shows the supply, so all of it is an estimate
                  { 100.0, 5.0, 50.0e-6 },
                  { 10.0e3, 0.0, 33.0e-6 },
                  { 10.0e3, 0.0, 33.0e-6 },
                  { 10.0e3, 0.0, 33.0e-6 } } }, 490.0)
{
    draw();
}

void BomSilvaCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), leadCathode = n.input(), leadPlate = n.input(), cleanCathode = n.input(), cleanPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), after = n.node();
        n.resistor (in, grid, 68.0e3);                              // R7
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 220.0e3);                          // R5
        n.resistor (cathode, n.ground, 1.8e3);                      // R6
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C3
        n.capacitor (plate, after, 47.0e-9);                        // C4
        n.resistor (after, n.ground, 4.7e6);                        // R8

        const auto stack = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), foot = n.node(), cleanGrid = n.node();
        part[cleanContact] = n.resistor (after, stack, closed);     // OC2
        n.capacitor (stack, top, 220.0e-12);
        n.resistor (stack, slope, 100.0e3);
        n.capacitor (slope, bottom, 100.0e-9);
        n.capacitor (slope, foot, 47.0e-9);
        n.resistor (foot, n.ground, 6.8e3);                         // R10
        trebleTop = n.resistor (top, wiper, 110.0e3);
        trebleBottom = n.resistor (wiper, bottom, 110.0e3);
        bassOhms = n.resistor (bottom, foot, 110.0e3);
        volumeTop = n.resistor (wiper, cleanGrid, 500.0e3);
        volumeBottom = n.resistor (cleanGrid, n.ground, 500.0e3);
        part[brightFarads] = n.capacitor (wiper, cleanGrid, noFarads);
        n.capacitor (cleanGrid, cleanPlate, v4a.capacitance (gridToPlate) + gridToCathode);

        const auto leadIn = n.node(), coupled = n.node(), gainIn = n.node(), gain = n.node(), leadGrid = n.node();
        part[leadContact] = n.resistor (after, leadIn, open);       // OC1
        n.capacitor (leadIn, coupled, 2.2e-9);                      // C8
        n.resistor (coupled, gainIn, 470.0e3);                      // R101
        n.capacitor (coupled, gainIn, 470.0e-12);                   // C102
        gainTop = n.resistor (gainIn, gain, 500.0e3);
        gainBottom = n.resistor (gain, n.ground, 500.0e3);
        part[leadBrightFarads] = n.capacitor (gainIn, gain, noFarads);
        part[shiftOhms] = n.resistor (gain, n.ground, open);        // R16
        n.resistor (gain, leadGrid, 100.0e3);                       // R17
        n.capacitor (leadGrid, leadPlate, v2.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (leadGrid, leadCathode, leadGrid, n.ground);
        n.port (cleanGrid, cleanCathode, cleanGrid, n.ground);
        n.output (leadGrid);
        n.output (cleanGrid);
    }

    {
        auto& n = cleanTube.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 10.0e-6);                   // C18
        n.capacitor (plate, after, 47.0e-9);                        // C17
        n.resistor (after, n.ground, 1.8e6);                        // what follows, as a load. The real parts are in the section of V3.
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (after);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R15
        n.capacitor (high, plate, 1.0e-9);
        n.resistor (cathode, n.ground, 2.2e3);                      // R11
        n.capacitor (cathode, n.ground, 1.0e-6);
        n.capacitor (plate, after, 2.2e-9);                         // C10
        n.resistor (after, nextGrid, 470.0e3);                      // R21
        n.resistor (nextGrid, n.ground, 470.0e3);                   // R23
        n.capacitor (nextGrid, nextPlate, v3.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), fromClean = n.input(), nextCathode = n.input(), nextPlate = n.input(), nextFoot = n.input();
        const auto cathode = n.node(), plate = n.node(), follower = n.node();
        n.resistor (cathode, n.ground, 820.0);                      // R22
        n.capacitor (cathode, n.ground, 0.68e-6);
        n.resistor (high, plate, 100.0e3);                          // R25
        n.resistor (follower, n.ground, 100.0e3);                   // R24

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), foot = n.node(), volume = n.node();
        n.capacitor (follower, top, 500.0e-12);
        n.resistor (follower, slope, 33.0e3);                       // R86
        n.capacitor (slope, bottom, 22.0e-9);
        n.capacitor (slope, foot, 22.0e-9);
        leadTrebleTop = n.resistor (top, wiper, 110.0e3);
        leadTrebleBottom = n.resistor (wiper, bottom, 110.0e3);
        leadBassOhms = n.resistor (bottom, foot, 500.0e3);
        leadMiddleOhms = n.resistor (foot, n.ground, 12.5e3);
        leadVolumeTop = n.resistor (wiper, volume, 500.0e3);
        leadVolumeBottom = n.resistor (volume, n.ground, 500.0e3);

        const auto joined = n.node(), nextGrid = n.node();
        n.resistor (volume, joined, 1.0e6);                         // R13 of this channel
        n.resistor (fromClean, joined, 1.0e6);                      // R13 of the other
        n.capacitor (joined, nextGrid, 22.0e-9);                    // C13
        n.resistor (nextGrid, nextFoot, 1.0e6);                     // R31
        n.capacitor (nextGrid, nextPlate, v4b.capacitance (gridToPlate));

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = loop.net;
        const auto grid = n.input(), high = n.input(), highOfLast = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), send = n.node(), top = n.node(), wiper = n.node();
        n.resistor (high, plate, 100.0e3);                          // R27
        n.resistor (cathode, foot, 470.0);                          // R32
        n.resistor (foot, n.ground, 22.0e3);                        // R30
        n.capacitor (cathode, send, 1.0e-6);
        n.resistor (send, top, 4.7e3);                              // R105, with nothing in the loop
        n.resistor (top, n.ground, 15.0e3);
        masterTop = n.resistor (top, wiper, 500.0e3);
        masterBottom = n.resistor (wiper, n.ground, 500.0e3);

        const auto lastCathode = n.node(), lastPlate = n.node(), nextGrid = n.node();
        n.capacitor (wiper, lastPlate, gridToPlate);
        n.resistor (lastCathode, n.ground, 10.0e3);                 // R106
        n.resistor (highOfLast, lastPlate, 100.0e3);                // R47
        n.capacitor (lastPlate, nextGrid, 22.0e-9);                 // C26
        n.resistor (nextGrid, tail, 1.0e6);
        n.capacitor (nextGrid, nextPlate, v6.capacitance (gridToPlate) + gridToCathode);
        n.capacitor (lastCathode, wiper, gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (wiper, lastCathode);
        n.port (lastPlate, lastCathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (foot);
    }

    // One power tube puts 15.2 pF at each grid, and 1.1 pF from there to the anode. The bias is an estimate, see the docs.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 100.0e3, 0.1e-6, 47.0e-9, 220.0e3, 4.7e3, 47.0e-12 + 8.5e-12, -43.5, fromSpeaker, 1.0e6 });
    auto& i = inverter.section.net;
    const auto wiper = i.node();
    i.capacitor (inverter.foot, wiper, 0.1e-6);                     // C22
    presenceOhms = i.resistor (wiper, i.ground, 12.5e3);

    output.draw (transformer, builtWith, 1.0e3);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void BomSilvaCircuit::turn (const Controls& c)
{
    pot (first, trebleTop, trebleBottom, 220.0e3, audioTaper (c.treble));
    first.setOhms (bassOhms, 220.0e3 * audioTaper (c.bass));
    pot (first, volumeTop, volumeBottom, 1.0e6, audioTaper (c.volume));
    pot (first, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));
    pot (third, leadTrebleTop, leadTrebleBottom, 220.0e3, audioTaper (c.leadTreble));
    third.setOhms (leadBassOhms, 1.0e6 * audioTaper (c.leadBass));
    third.setOhms (leadMiddleOhms, 25.0e3 * c.leadMiddle);
    pot (third, leadVolumeTop, leadVolumeBottom, 1.0e6, audioTaper (c.leadVolume));
    pot (loop, masterTop, masterBottom, 1.0e6, audioTaper (c.master));
    inverter.section.setOhms (presenceOhms, 25.0e3 * (1.0 - c.presence));

    glides.aim ({ c.lead ? open : closed, c.lead ? closed : open,
                  c.bright ? 120.0e-12 : noFarads, c.leadBright ? 120.0e-12 : noFarads,
                  c.shift ? 100.0e3 : open });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void BomSilvaCircuit::setSwitches()
{
    for (const auto i : { cleanContact, leadContact, shiftOhms })
        first.setOhms (part[i], glides[i]);
    for (const auto i : { brightFarads, leadBrightFarads })
        first.setFarads (part[i], glides[i]);
}

void BomSilvaCircuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void BomSilvaCircuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

Supply<5>::Volts BomSilvaCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(),
             inverter.current() + loop.portCurrent (3),
             third.portCurrent (1) + third.portCurrent (3) + loop.portCurrent (1),
             first.portCurrent (1) + cleanTube.portCurrent (1) + second.portCurrent (1) };
}

void BomSilvaCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void BomSilvaCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    glides.prepare (rate);
    turn (c);
    glides.jump();
    setSwitches();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2 = zero, g3 = zero, g4a = zero, g4b = Pair (28.0), g6 = Pair (25.0);
    memory = { { Pair (1.6), Pair (180.0) }, { Pair (1.0), Pair (180.0) }, { Pair (1.4), Pair (180.0) }, { Pair (29.0), Pair (170.0) }, { Pair (26.0), Pair (250.0) },
               g4b, g6, zero, {} };
    Supply<5>::Volts draws { Pair (0.065), Pair (0.01), Pair (3.4e-3), Pair (4.0e-3), Pair (2.8e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto after1 = first.prepare (rate, { zero, v[early], v2.cathode (g2, memory.v2.cathode), v2.plate (g2, memory.v2.plate),
                                                   v4a.cathode (g4a, memory.v4a.cathode), v4a.plate (g4a, memory.v4a.plate) });
        g2 = after1[0];
        g4a = after1[1];
        const auto after4a = cleanTube.prepare (rate, { g4a, v[early] });
        const auto after2 = second.prepare (rate, { g2, v[early], v3.cathode (g3, memory.v3.cathode), v3.plate (g3, memory.v3.plate) });
        g3 = after2[0];
        const auto after3 = third.prepare (rate, { g3, v[middle], after4a[0], v4b.cathode (g4b, memory.v4b.cathode), v4b.plate (g4b, memory.v4b.plate), memory.foot });

        // The grid of V4b hangs on its own cathode resistor, and that follows it. Two tries show where they meet.
        const auto throughLoop = [&] (Pair grid)
        {
            return loop.prepare (rate, { grid, v[middle], v[late], v6.cathode (g6, memory.v6.cathode), v6.plate (g6, memory.v6.plate), memory.tail });
        };

        const auto one = Pair (1.0), here = throughLoop (g4b)[3], drop = memory.foot - after3[0];
        g4b = g4b + (here - drop - g4b) / (one - (throughLoop (g4b + one)[3] - here));
        const auto after5 = throughLoop (g4b);

        g6 = inverter.findGrid (rate, { g6, v[late], zero, zero }, memory.tail - after5[0]);
        const auto after6 = inverter.section.prepare (rate, { g6, v[late], zero, zero });
        output.prepare (rate, after6[inverter.upper], after6[inverter.lower], v[anodes], v[screens]);

        memory = { { after2[1], after2[2] }, { after3[1], after3[2] }, { after4a[1], after4a[2] }, { after5[1], after5[2] },
                   { after6[inverter.cathode], after6[inverter.plate] }, after5[3], after6[inverter.tail], zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = memory;
    resting.v2 = seen (v2, g2, memory.v2);
    resting.v3 = seen (v3, g3, memory.v3);
    resting.v4a = seen (v4a, g4a, memory.v4a);
    resting.v4b = seen (v4b, g4b, memory.v4b);
    resting.v6 = seen (v6, g6, memory.v6);
    reset (c);
}

void BomSilvaCircuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair BomSilvaCircuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto& v = supply.volts;
    const auto after1 = first.process ({ in, v[early], memory.v2.cathode, memory.v2.plate, memory.v4a.cathode, memory.v4a.plate });
    const auto after4a = cleanTube.process ({ after1[1], v[early] });
    const auto after2 = second.process ({ after1[0], v[early], memory.v3.cathode, memory.v3.plate });
    const auto after3 = third.process ({ after2[0], v[middle], after4a[0], memory.v4b.cathode, memory.v4b.plate, memory.foot });
    const auto after5 = loop.process ({ after3[0], v[middle], v[late], memory.v6.cathode, memory.v6.plate, memory.tail });
    const auto after6 = inverter.section.process ({ after5[0], v[late], memory.feedback, Pair (0.0) });
    output.process (after6[inverter.upper], after6[inverter.lower], v[anodes], v[screens]);

    memory.v2 = { v2.cathode (after1[0], after2[1]), v2.plate (after1[0], after2[2]) };
    memory.v3 = { v3.cathode (after2[0], after3[1]), v3.plate (after2[0], after3[2]) };
    memory.v4a = { v4a.cathode (after1[1], after4a[1]), v4a.plate (after1[1], after4a[2]) };
    memory.v4b = { v4b.cathode (after3[0], after5[1]), v4b.plate (after3[0], after5[2]) };
    memory.v6 = { v6.cathode (after5[0], after6[inverter.cathode]), v6.plate (after5[0], after6[inverter.plate]) };
    memory.foot = after5[3];
    memory.tail = after6[inverter.tail];
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after6[inverter.upper], after6[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BomSilvaCircuit::Rest BomSilvaCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 2.0;
    return r;
}
}
