#include "BancoDuploCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms

/** The cathode of V2B follows its grid closely, because of the 39 kilohms below it. C6 shorts its plate far above the music. */
constexpr NextGrid v2a { 0.0, 100.0 }, v2b { 0.9, 0.0 }, v3a { 0.0, 40.0 }, v5 { 0.8, 18.0 };
constexpr StrongFeedback fromSpeaker { { -0.15 }, 0.6 };

/** Vactec VTL5C1: the light resistor of an optocoupler, lit and dark. */
constexpr double lit = 250.0, dark = 50.0e6;

/** 2000 ohms, as the part that TAD sells to replace Mesa's 562105. Everything else is that of a Hammond 1750U, scaled. The
    capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.36e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** The mains transformer of the drawing, 350 volts, with 40 ohms, which makes the 460 and 454 volts of the drawing with diodes.
    A half of a 5U4GB drops 44 volts at 225 mA, and there are two side by side. Two 1N4007 in a row drop about 1.7 volts. */
const Rectifier& tubes()
{
    static const Rectifier two (350.0, 40.0, 75.0);
    return two;
}

const Rectifier& diodes()
{
    static const Rectifier two (350.0, 40.0, 2.5);
    return two;
}

constexpr double besides (double a, double b)   { return a * b / (a + b); }
}

BancoDuploCircuit::BancoDuploCircuit()
    : first (Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), v3a.device (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v5.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 0.0, 0.0, 110.0e-6 },               // two of 220 uF in a row
                  { 360.0, 5.0, 30.0e-6 },              // choke, C64
                  { 2.7e3, 0.0, 30.0e-6 },              // R502, C63
                  { 15.0e3, 0.0, 30.0e-6 },             // R261, C62
                  { 22.0e3, 0.0, 30.0e-6, 2 } } }, tubes())     // R252, C61
{
    draw();
}

void BancoDuploCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node();
        n.resistor (high, plate, 220.0e3);                          // R221
        n.resistor (cathode, n.ground, 1.8e3);                      // R291
        n.capacitor (cathode, foot, 1.0e-6);                        // C31
        cathodes[0] = n.resistor (foot, n.ground, 47.0e3);          // R271, LDR3

        const auto after = n.node(), padded = n.node(), top = n.node(), wiper = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.02e-6);                        // C21
        n.resistor (after, n.ground, 2.2e6);                        // R321
        n.capacitor (after, padded, 2.0e-9);                        // C9
        n.resistor (after, padded, 680.0e3);                        // R110
        pad = n.resistor (padded, top, lit);                        // LDR4
        n.capacitor (after, top, 82.0e-12);                         // C10
        n.resistor (after, top, 2.2e6);                             // R322
        n.resistor (top, n.ground, dark + 250.0e3);                 // LDR2 or LDR1, and Gain of the other channel
        gainTop = n.resistor (top, wiper, 125.0e3);
        gainBottom = n.resistor (wiper, n.ground, 125.0e3);
        n.capacitor (top, wiper, 1.0e-9);
        n.resistor (wiper, nextGrid, 470.0e3);                      // R241
        n.capacitor (nextGrid, n.ground, 20.0e-12);                 // C12
        n.capacitor (nextGrid, nextPlate, v2a.capacitance (gridToPlate) + gridToCathode);

        n.port (in, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R201
        n.resistor (cathode, n.ground, 1.8e3);                      // R292
        n.capacitor (cathode, foot, 1.0e-6);                        // C32
        cathodes[1] = n.resistor (foot, n.ground, 47.0e3);          // R272, LDR3
        n.capacitor (plate, after, 0.02e-6);                        // C22
        n.resistor (after, nextGrid, 470.0e3);                      // R242
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R212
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
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R202
        n.capacitor (high, plate, 1.0e-9);                          // C6
        n.resistor (cathode, n.ground, 39.0e3);                     // R103
        n.capacitor (plate, after, 0.02e-6);                        // C27
        n.resistor (after, n.ground, 330.0e3);                      // R106
        n.resistor (after, nextGrid, 220.0e3);                      // R225
        n.capacitor (nextGrid, nextPlate, v3a.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = tone.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), follower = n.node();
        n.resistor (high, plate, 220.0e3);                          // R224
        n.resistor (cathode, n.ground, 1.8e3);                      // R293
        n.capacitor (cathode, foot, 1.0e-6);                        // C33
        cathodes[2] = n.resistor (foot, n.ground, 47.0e3);          // R277, LDR10
        n.resistor (follower, n.ground, 100.0e3);                   // R203

        const auto head = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), midNode = n.node(), midWiper = n.node();
        n.resistor (follower, head, lit);                           // LDR8, LDR9
        trebleCapacitor = n.capacitor (head, top, 500.0e-12);       // C4, C5
        n.resistor (head, slope, 47.0e3);                           // R273, R274
        n.capacitor (slope, bottom, 0.02e-6);                       // C23, C25
        n.capacitor (slope, midWiper, 0.02e-6);                     // C24, C26
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, midNode, 500.0e3);
        midTop = n.resistor (midNode, midWiper, 12.5e3);
        midBottom = n.resistor (midWiper, n.ground, 12.5e3);

        // R215 joins the tone controls of both channels. It counts while the peaks cut the follower off.
        const auto other = n.node();
        n.resistor (head, other, 1.0e6 + 47.0e3);
        n.capacitor (other, n.ground, 0.02e-6);

        const auto shunt = n.node(), around = n.node(), master = n.node(), nextGrid = n.node();
        n.capacitor (wiper, shunt, 3.0e-9);                         // C8, C7
        rolloff = n.resistor (shunt, n.ground, 32.0e3);             // R254 and the red Presence, or R253, R354 and LDR7
        n.resistor (wiper, around, 82.0e3);                         // R263
        n.capacitor (wiper, around, 82.0e-12);                      // the second C10
        bypass = n.resistor (around, master, dark);                 // LDR16
        masterTop = n.resistor (wiper, master, 500.0e3);
        masterBottom = n.resistor (master, n.ground, 500.0e3);
        n.capacitor (master, nextGrid, 0.02e-6);                    // C28
        n.resistor (nextGrid, tail, 1.0e6);                         // R214
        n.capacitor (nextGrid, nextPlate, v5.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // Four power tubes put 10 pF at each grid, and 0.6 pF from there to the anode.
    inverter.draw ({ 82.0e3, 90.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 0.0, 0.1e-6, 0.047e-6, 220.0e3, 1.5e3 / 2.0, 75.0e-12 + 17.0e-12, -51.0, fromSpeaker });
    auto& n = inverter.section.net;
    n.capacitor (inverter.high, inverter.plateA, 120.0e-12);        // C1
    n.capacitor (inverter.high, inverter.plateB, 120.0e-12);        // C2
    const auto fed = n.node(), wiper = n.node();
    n.capacitor (inverter.winding, fed, 0.1e-6);                    // C41
    feedback = n.resistor (fed, inverter.foot, 47.0e3);             // R275, R276, LDR19, LDR20
    n.capacitor (inverter.foot, wiper, 0.1e-6);                     // C52
    presence = n.resistor (wiper, n.ground, 12.5e3);

    first.highVoltage = second.highVoltage = third.highVoltage = tone.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, builtWith, 1.0e3 / 2.0);
}

/** The table of the drawing that tells which resistors are lit. */
void BancoDuploCircuit::aim (const Controls& c)
{
    wanted = c;
    const auto clean = c.clean && ! c.useRed, modern = c.useRed ? c.style != redToVintage : c.style == orangeToModern;

    parts.aim ({ clean ? 47.0e3 : besides (47.0e3, lit),
                 clean ? dark : lit,
                 c.useRed ? 680.0e-12 : 500.0e-12,
                 22.0e3 + (c.useRed ? 25.0e3 * c.red.presence : besides (10.0e3, modern ? dark : lit)),
                 clean ? lit : dark,
                 besides (47.0e3, 47.0e3 + (clean ? lit : dark)) + (modern ? dark : lit) });
    red.aim ({ c.useRed ? 1.0 : 0.0 });
    supply.setRectifier (c.silicon ? diodes() : tubes());
}

void BancoDuploCircuit::turn()
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    const auto knob = [&] (double Channel::* k) { return wanted.orange.*k + red[0] * (wanted.red.*k - wanted.orange.*k); };

    first.setOhms (cathodes[0], parts[cathodeOhms]);
    first.setOhms (pad, parts[padOhms]);
    pot (first, gainTop, gainBottom, 250.0e3, audioTaper (knob (&Channel::gain)));
    second.setOhms (cathodes[1], parts[cathodeOhms]);

    tone.setOhms (cathodes[2], parts[cathodeOhms]);
    tone.setFarads (trebleCapacitor, parts[trebleFarads]);
    pot (tone, trebleTop, trebleBottom, 250.0e3, knob (&Channel::treble));
    tone.setOhms (bassOhms, 1.0e6 * audioTaper (knob (&Channel::bass)));
    pot (tone, midTop, midBottom, 25.0e3, knob (&Channel::mid));
    tone.setOhms (rolloff, parts[rolloffOhms]);
    tone.setOhms (bypass, parts[bypassOhms]);
    pot (tone, masterTop, masterBottom, 1.0e6, audioTaper (knob (&Channel::master)));

    inverter.section.setOhms (feedback, parts[feedbackOhms]);
    inverter.section.setOhms (presence, 25.0e3 * (1.0 - wanted.orange.presence));       // the red channel leaves it there

    if (wanted.speaker != nullptr && std::exchange (speaker, wanted.speaker) != wanted.speaker)
        output.connect (*wanted.speaker);
}

void BancoDuploCircuit::refresh()
{
    first.refresh();
    second.refresh();
    tone.refresh();
    inverter.section.refresh();
}

void BancoDuploCircuit::setControls (const Controls& c)
{
    const auto before = speaker;
    aim (c);
    turn();
    refresh();
    if (speaker != before)
        output.section.refresh();
}

Supply<5>::Volts BancoDuploCircuit::getDraws() const
{
    return { output.anodeCurrent() + supply.volts[anodes] * Pair (1.0 / 300.0e3),           // two resistors across the first capacitors
             output.screenCurrent(),
             tone.portCurrent (1) + tone.portCurrent (3) + inverter.current() + supply.volts[late] * Pair (1.0 / 136.0e3),     // V4, which waits for the effects loop
             second.portCurrent (1) + third.portCurrent (1),
             first.portCurrent (1) };
}

void BancoDuploCircuit::setTolerance (double signal, double power)
{
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    second.tolerance = third.tolerance = tone.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

void BancoDuploCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    parts.prepare (rate);
    red.prepare (rate);
    aim (c);
    parts.jump();
    red.jump();
    turn();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2a = zero, g2b = zero, g3 = zero, g5 = Pair (30.0);
    memory = { { Pair (2.0), Pair (280.0) }, { Pair (6.0), Pair (384.0) }, { Pair (1.6), Pair (213.0) }, { Pair (48.0), Pair (280.0) }, g5, zero };
    Supply<5>::Volts draws { Pair (0.10), Pair (6.0e-3), Pair (9.5e-3), Pair (1.5e-3), Pair (0.9e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2a = first.prepare (rate, { zero, v[early], v2a.cathode (g2a, memory.v2a.cathode), v2a.plate (g2a, memory.v2a.plate) })[0];
        const auto after2a = second.prepare (rate, { g2a, v[middle], v2b.cathode (g2b, memory.v2b.cathode), v2b.plate (g2b, memory.v2b.plate) });
        g2b = after2a[0];
        const auto after2b = third.prepare (rate, { g2b, v[middle], v3a.cathode (g3, memory.v3a.cathode), v3a.plate (g3, memory.v3a.plate) });
        g3 = after2b[0];
        const auto after3 = tone.prepare (rate, { g3, v[late], v5.cathode (g5, memory.v5.cathode), v5.plate (g5, memory.v5.plate), memory.tail });
        g5 = inverter.findGrid (rate, { g5, v[late], zero, zero }, memory.tail - after3[0]);
        const auto after5 = inverter.section.prepare (rate, { g5, v[late], zero, zero });
        output.prepare (rate, after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);
        memory = { { after2a[1], after2a[2] }, { after2b[1], after2b[2] }, { after3[1], after3[2] }, { after5[inverter.cathode], after5[inverter.plate] }, after5[inverter.tail], zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v2a, g2a, memory.v2a), seen (v2b, g2b, memory.v2b), seen (v3a, g3, memory.v3a), seen (v5, g5, memory.v5), memory.tail, zero };
    reset (c);
}

void BancoDuploCircuit::reset (const Controls& c)
{
    aim (c);
    parts.jump();
    red.jump();
    turn();
    refresh();
    output.section.refresh();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    memory = resting;
}

Pair BancoDuploCircuit::process (Pair in)
{
    if (const auto moved = parts.process(), turned = red.process(); moved || turned)
    {
        turn();
        refresh();
    }

    const auto& v = supply.volts;
    const auto g2a = first.process ({ in, v[early], memory.v2a.cathode, memory.v2a.plate })[0];
    const auto after2a = second.process ({ g2a, v[middle], memory.v2b.cathode, memory.v2b.plate });
    const auto after2b = third.process ({ after2a[0], v[middle], memory.v3a.cathode, memory.v3a.plate });
    const auto after3 = tone.process ({ after2b[0], v[late], memory.v5.cathode, memory.v5.plate, memory.tail });
    const auto after5 = inverter.section.process ({ after3[0], v[late], memory.feedback, Pair (0.0) });
    output.process (after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

    memory.v2a = { v2a.cathode (g2a, after2a[1]), v2a.plate (g2a, after2a[2]) };
    memory.v2b = { v2b.cathode (after2a[0], after2b[1]), v2b.plate (after2a[0], after2b[2]) };
    memory.v3a = { v3a.cathode (after2b[0], after3[1]), v3a.plate (after2b[0], after3[2]) };
    memory.v5 = { v5.cathode (after3[0], after5[inverter.cathode]), v5.plate (after3[0], after5[inverter.plate]) };
    memory.tail = after5[inverter.tail];
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after5[inverter.upper], after5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BancoDuploCircuit::Rest BancoDuploCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
