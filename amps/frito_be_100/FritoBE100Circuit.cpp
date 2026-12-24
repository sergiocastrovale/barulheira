#include "FritoBE100Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 16.0;                            // ohms: the feedback comes from the speaker's jack
constexpr double closed = 1.0, open = 1.0e9, noFarads = 1.0e-13;
constexpr double loopAmperes = 2.3e-3;                              // of the two transistors of the effects loop, which is not modelled
constexpr double bleederAmperes = 2.35e-3;                          // R69, R55

constexpr NextGrid v1b { 0.0, 55.0 }, v2a { 0.0, 60.0 }, v2b { 0.0, 50.0 }, v3b { 0.97, 0.0 }, v4 { 0.5, 5.0 };
constexpr StrongFeedback fromSpeaker { { -0.55 }, 0.5 };

/** No data for the original transformer. The same as for Marechal 800-2203, which has the same four tubes. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

FritoBE100Circuit::FritoBE100Circuit()
    : first (Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      cleanTube (Triode (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v3b.device (TriodeType::ecc83())),
      fourth (Triode (TriodeType::ecc83()), Zeners (8.0), v4.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 1.6),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 100.0, 0.0, 50.0e-6 },              // mains transformer, C37, C45
                  { 40.0, 5.0, 25.0e-6 },               // choke, C47, C46
                  { 14.7e3, 0.0, 100.0e-6 },            // R53, R52, C30
                  { 10.0e3, 0.0, 22.0e-6 },             // R43, C29
                  { 10.0e3, 0.0, 22.0e-6 } } }, 470.0)  // R34, C28
{
    draw();
}

void FritoBE100Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), leadCathode = n.input(), leadPlate = n.input(), cleanCathode = n.input(), cleanPlate = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), tap = n.node();
        n.resistor (in, grid, 33.0e3);                              // R2
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (cathode, n.ground, 2.7e3);                      // R4
        n.capacitor (cathode, n.ground, 0.68e-6);                   // C5
        n.resistor (high, tap, 220.0e3);                            // R9
        n.resistor (tap, plate, 100.0e3);                           // R3
        n.capacitor (tap, plate, 500.0e-12);                        // C8

        const auto coupled = n.node(), divided = n.node(), leadIn = n.node(), leadGrid = n.node();
        n.capacitor (plate, coupled, 2.2e-9);                       // C3
        n.resistor (coupled, divided, 1.0e6);                       // R5
        n.resistor (divided, n.ground, 68.0e3);                     // R6
        part[fromGuitar] = n.resistor (in, leadIn, closed);         // relay 1
        part[fromFirst] = n.resistor (divided, leadIn, open);
        n.resistor (leadIn, n.ground, 10.0e6);                      // R11
        n.resistor (leadIn, leadGrid, 33.0e3);                      // R7
        n.capacitor (leadGrid, leadPlate, v2a.capacitance (gridToPlate) + gridToCathode);

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), foot = n.node(), cleanGrid = n.node();
        n.capacitor (tap, top, 50.0e-12);                           // C10
        n.resistor (tap, slope, 100.0e3);                           // R25
        n.capacitor (slope, bottom, 22.0e-9);                       // C7
        n.capacitor (slope, foot, 22.0e-9);                         // C2
        n.resistor (foot, n.ground, 10.0e3);                        // R42
        cleanTrebleTop = n.resistor (top, wiper, 500.0e3);          // VR2
        cleanTrebleBottom = n.resistor (wiper, bottom, 500.0e3);
        cleanBassOhms = n.resistor (bottom, foot, 125.0e3);         // VR1
        cleanVolumeTop = n.resistor (wiper, cleanGrid, 500.0e3);    // VR5
        cleanVolumeBottom = n.resistor (cleanGrid, n.ground, 500.0e3);
        part[brightFarads] = n.capacitor (wiper, cleanGrid, noFarads);      // C11 or C12
        n.capacitor (cleanGrid, cleanPlate, v1b.capacitance (gridToPlate) + gridToCathode);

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
        n.resistor (high, plate, 100.0e3);                          // R12
        n.resistor (cathode, n.ground, 820.0);                      // R14
        n.capacitor (cathode, n.ground, 10.0e-6);                   // C21
        n.capacitor (plate, after, 22.0e-9);                        // C9
        n.resistor (after, n.ground, 940.0e3);                      // R15 and R22, as a load. The real ones are in the section of V3.
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (after);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), tap = n.node(), after = n.node();
        n.resistor (cathode, n.ground, 2.7e3);                      // R10
        n.capacitor (cathode, n.ground, 0.68e-6);                   // C20
        n.resistor (high, tap, 220.0e3);                            // R18
        n.resistor (tap, plate, 100.0e3);                           // R17
        n.capacitor (tap, plate, 500.0e-12);                        // C13
        part[fatFarads] = n.capacitor (plate, after, 2.2e-9);       // C14, and C15 with Fat

        const auto brightSide = n.node(), joined = n.node(), nextGrid = n.node();
        n.resistor (after, brightSide, 560.0e3);                    // R20
        n.capacitor (after, brightSide, 680.0e-12);                 // C16
        part[c45Contact] = n.resistor (brightSide, joined, open);   // C45
        part[plainContact] = n.resistor (after, joined, 68.0e3);    // R19, in series with the other contact
        part[c45Foot] = n.resistor (joined, n.ground, 68.0e3);      // R16 or R26
        n.resistor (joined, nextGrid, 33.0e3);                      // R23
        n.capacitor (nextGrid, nextPlate, v2b.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextHigh = n.input(), followerCathode = n.input();
        const auto cathode = n.node(), plate = n.node(), top = n.node(), wiper = n.node();
        n.resistor (high, plate, 100.0e3);                          // R21
        n.resistor (cathode, n.ground, 2.7e3);                      // R24
        n.capacitor (cathode, n.ground, 0.68e-6);                   // C17
        n.capacitor (plate, top, 2.2e-9);                           // C19
        part[leadMute] = n.resistor (top, n.ground, open);          // relay 2, on the clean channel
        gainTop = n.resistor (top, wiper, 500.0e3);                 // VR4
        gainBottom = n.resistor (wiper, n.ground, 500.0e3);

        const auto nextGrid = n.node(), nextCathode = n.node(), nextPlate = n.node();
        n.resistor (wiper, nextGrid, 470.0e3);                      // R30
        n.capacitor (wiper, nextGrid, 500.0e-12);                   // C26
        n.resistor (nextGrid, n.ground, 470.0e3);                   // R28
        n.capacitor (nextGrid, nextPlate, gridToPlate);
        n.resistor (nextCathode, n.ground, 820.0);                  // R29
        part[voiceFarads] = n.capacitor (nextCathode, n.ground, 0.68e-6);   // C24, and C40 with Voice at Full
        n.resistor (nextHigh, nextPlate, 100.0e3);                  // R27
        n.capacitor (nextHigh, nextPlate, 500.0e-12);               // C27

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode);
        n.port (nextPlate, nextCathode);
        n.port (nextPlate, followerCathode, nextPlate, n.ground);
        n.output (nextPlate);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = fourth.net;
        const auto grid = n.input(), high = n.input(), fromClean = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto follower = n.node();
        n.resistor (follower, n.ground, 100.0e3);                   // R31
        part[darkFarads] = n.capacitor (follower, n.ground, noFarads);      // C42

        const auto before = n.node(), coupled = n.node(), clipped = n.node();
        n.resistor (follower, before, 10.0e3);                      // R33
        n.capacitor (before, coupled, 100.0e-9);                    // C25
        part[clipper] = n.resistor (coupled, clipped, open);        // Sat
        n.resistor (clipped, n.ground, 1.0e6);                      // R38

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middleTopNode = n.node(), middleWiper = n.node();
        n.capacitor (follower, top, 500.0e-12);                     // C4
        n.resistor (follower, slope, 33.0e3);                       // R8
        n.capacitor (slope, bottom, 22.0e-9);                       // C1
        n.capacitor (slope, middleWiper, 22.0e-9);                  // C6
        trebleTop = n.resistor (top, wiper, 125.0e3);               // VR8
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, middleTopNode, 500.0e3);     // VR3
        middleTop = n.resistor (middleTopNode, middleWiper, 12.5e3);        // VR7
        middleBottom = n.resistor (middleWiper, n.ground, 12.5e3);

        const auto masterIn = n.node(), master = n.node(), joined = n.node(), cleanIn = n.node(), nextGrid = n.node();
        n.resistor (wiper, masterIn, 220.0e3);                      // R59
        n.resistor (masterIn, n.ground, 1.0e6);                     // R32
        masterTop = n.resistor (masterIn, master, 500.0e3);         // VR6
        masterBottom = n.resistor (master, n.ground, 500.0e3);
        n.resistor (fromClean, cleanIn, 470.0e3);                   // R15
        n.resistor (cleanIn, n.ground, 470.0e3);                    // R22
        part[leadOut] = n.resistor (master, joined, closed);        // relay 2
        part[cleanOut] = n.resistor (cleanIn, joined, open);
        n.capacitor (joined, nextGrid, 22.0e-9);                    // C31
        n.resistor (nextGrid, tail, 1.0e6);                         // R37
        n.capacitor (nextGrid, nextPlate, v4.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, follower);
        n.port (high, follower);
        n.port (clipped, n.ground);                                 // Z1, Z2
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (follower);
    }

    // The first tube of each side has no grid resistor, the second has 1.5 kilohms. Together they load the inverter like 1.6 without.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, open, 0.0, 0.1e-6, 22.0e-9, 220.0e3, 10.0, 100.0e-12 + 33.0e-12, -42.1, fromSpeaker, 1.0e6 });
    auto& i = inverter.section.net;
    const auto wiper = i.node(), between = i.node();
    presenceTop = i.resistor (inverter.foot, wiper, 2.5e3);         // VR9
    presenceBottom = i.resistor (wiper, i.ground, 2.5e3);
    i.capacitor (wiper, i.ground, 0.1e-6);                          // C33
    i.resistor (inverter.foot, between, 47.0e3);                    // R50
    i.resistor (between, inverter.winding, 220.0e3);                // R51
    i.capacitor (between, inverter.winding, 4.7e-9);                // C36

    output.draw (transformer, builtWith, 1.0e3 / 2.0);              // R46, R47, R64, R65
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void FritoBE100Circuit::turn (const Controls& c)
{
    pot (first, cleanTrebleTop, cleanTrebleBottom, 1.0e6, audioTaper (c.cleanTreble));
    first.setOhms (cleanBassOhms, 250.0e3 * audioTaper (c.cleanBass));
    pot (first, cleanVolumeTop, cleanVolumeBottom, 1.0e6, audioTaper (c.cleanVolume));
    pot (third, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));
    pot (fourth, trebleTop, trebleBottom, 250.0e3, c.treble);
    pot (fourth, middleTop, middleBottom, 25.0e3, c.middle);
    fourth.setOhms (bassOhms, 1.0e6 * audioTaper (c.bass));
    pot (fourth, masterTop, masterBottom, 1.0e6, audioTaper (c.master));
    pot (inverter.section, presenceTop, presenceBottom, 5.0e3, c.presence);

    const auto contact = [] (bool on) { return on ? closed : open; };
    glides.aim ({
        contact (c.channel != hbe), contact (c.channel == hbe),
        c.bright == bright220 ? 220.0e-12 : c.bright == bright100 ? 100.0e-12 : noFarads,
        c.fat ? 24.2e-9 : 2.2e-9,
        contact (c.c45), c.c45 ? open : 68.0e3, c.c45 ? 220.0e3 : 68.0e3,
        contact (c.channel == clean),
        c.voice == full ? 470.68e-6 : 0.68e-6, c.voice == dark ? 500.0e-12 : noFarads,
        contact (c.saturation),
        contact (c.channel != clean), contact (c.channel == clean) });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FritoBE100Circuit::setSwitches()
{
    for (const auto i : { fromGuitar, fromFirst })
        first.setOhms (part[i], glides[i]);
    for (const auto i : { c45Contact, plainContact, c45Foot })
        second.setOhms (part[i], glides[i]);
    for (const auto i : { clipper, leadOut, cleanOut })
        fourth.setOhms (part[i], glides[i]);

    first.setFarads (part[brightFarads], glides[brightFarads]);
    second.setFarads (part[fatFarads], glides[fatFarads]);
    third.setOhms (part[leadMute], glides[leadMute]);
    third.setFarads (part[voiceFarads], glides[voiceFarads]);
    fourth.setFarads (part[darkFarads], glides[darkFarads]);
}

void FritoBE100Circuit::jumpToSwitches()
{
    glides.jump();
    setSwitches();
}

void FritoBE100Circuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void FritoBE100Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

Supply<5>::Volts FritoBE100Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent() + Pair (bleederAmperes),
             inverter.current() + Pair (loopAmperes),
             third.portCurrent (3) + fourth.portCurrent (1),
             first.portCurrent (1) + cleanTube.portCurrent (1) + second.portCurrent (1) + third.portCurrent (1) };
}

void FritoBE100Circuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void FritoBE100Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    glides.prepare (rate);
    turn (c);
    jumpToSwitches();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g1b = zero, g2a = zero, g2b = zero, g3b = Pair (150.0), g4 = Pair (30.0);
    memory = { { Pair (1.0), Pair (130.0) }, { Pair (1.2), Pair (100.0) }, { Pair (1.6), Pair (150.0) }, Pair (150.0), { Pair (31.0), Pair (200.0) }, g4, zero, {} };
    Supply<5>::Volts draws { Pair (0.12), Pair (0.018), Pair (4.0e-3), Pair (3.0e-3), Pair (2.5e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto after1a = first.prepare (rate, { zero, v[early], v2a.cathode (g2a, memory.v2a.cathode), v2a.plate (g2a, memory.v2a.plate),
                                                    v1b.cathode (g1b, memory.v1b.cathode), v1b.plate (g1b, memory.v1b.plate) });
        g2a = after1a[0];
        g1b = after1a[1];
        const auto after1b = cleanTube.prepare (rate, { g1b, v[early] });
        const auto after2a = second.prepare (rate, { g2a, v[early], v2b.cathode (g2b, memory.v2b.cathode), v2b.plate (g2b, memory.v2b.plate) });
        g2b = after2a[0];
        const auto after2b = third.prepare (rate, { g2b, v[early], v[middle], v3b.cathode (g3b, memory.v3b) });
        g3b = after2b[0];
        const auto after3 = fourth.prepare (rate, { g3b, v[middle], after1b[0], v4.cathode (g4, memory.v4.cathode), v4.plate (g4, memory.v4.plate), memory.tail });

        g4 = inverter.findGrid (rate, { g4, v[late], zero, zero }, memory.tail - after3[0]);
        const auto after4 = inverter.section.prepare (rate, { g4, v[late], zero, zero });
        output.prepare (rate, after4[inverter.upper], after4[inverter.lower], v[anodes], v[screens]);

        memory = { { after1b[1], after1b[2] }, { after2a[1], after2a[2] }, { after2b[1], after2b[2] }, after3[1],
                   { after4[inverter.cathode], after4[inverter.plate] }, after4[inverter.tail], zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = memory;
    resting.v1b = seen (v1b, g1b, memory.v1b);
    resting.v2a = seen (v2a, g2a, memory.v2a);
    resting.v2b = seen (v2b, g2b, memory.v2b);
    resting.v3b = v3b.cathode (g3b, memory.v3b);
    resting.v4 = seen (v4, g4, memory.v4);
    reset (c);
}

void FritoBE100Circuit::reset (const Controls& c)
{
    turn (c);
    jumpToSwitches();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair FritoBE100Circuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto& v = supply.volts;
    const auto after1a = first.process ({ in, v[early], memory.v2a.cathode, memory.v2a.plate, memory.v1b.cathode, memory.v1b.plate });
    const auto after1b = cleanTube.process ({ after1a[1], v[early] });
    const auto after2a = second.process ({ after1a[0], v[early], memory.v2b.cathode, memory.v2b.plate });
    const auto after2b = third.process ({ after2a[0], v[early], v[middle], memory.v3b });
    const auto after3 = fourth.process ({ after2b[0], v[middle], after1b[0], memory.v4.cathode, memory.v4.plate, memory.tail });
    const auto after4 = inverter.section.process ({ after3[0], v[late], memory.feedback, Pair (0.0) });
    output.process (after4[inverter.upper], after4[inverter.lower], v[anodes], v[screens]);

    memory.v1b = { v1b.cathode (after1a[1], after1b[1]), v1b.plate (after1a[1], after1b[2]) };
    memory.v2a = { v2a.cathode (after1a[0], after2a[1]), v2a.plate (after1a[0], after2a[2]) };
    memory.v2b = { v2b.cathode (after2a[0], after2b[1]), v2b.plate (after2a[0], after2b[2]) };
    memory.v3b = v3b.cathode (after2b[0], after3[1]);
    memory.v4 = { v4.cathode (after3[0], after4[inverter.cathode]), v4.plate (after3[0], after4[inverter.plate]) };
    memory.tail = after4[inverter.tail];
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after4[inverter.upper], after4[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

FritoBE100Circuit::Rest FritoBE100Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
