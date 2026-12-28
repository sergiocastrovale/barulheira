#include "MarechalJubileuCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 4.0;                             // ohms
constexpr double open = 1.0e9, closed = 1.0;

constexpr NextGrid v2a { 0.55, 18.0 }, v2b { 0.4, 30.0 }, v3 { 0.25, 10.0 };
constexpr StrongFeedback fromSpeaker { { -0.2 }, 0.2 };

/** No data for the original one. These are measurements of a Hammond 1750U, sold as a replacement in 100 watt Marshalls, the
    same as in Marechal2203Circuit. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** A 4x12 with Celestion G12 Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** 1N4007, with the values that Diodes Incorporated publishes for SPICE. */
constexpr DiodePair::Type d4007 { 76.9e-12, 1.45 };

/** A red LED and some 1N4007 in a row act like one diode that needs the volts of all. */
DiodePair::Type ledAnd (int diodes)
{
    const auto n = DiodePair::redLed.n + diodes * d4007.n;
    return { std::exp ((DiodePair::redLed.n * std::log (DiodePair::redLed.is) + diodes * d4007.n * std::log (d4007.is)) / n), n };
}
}

MarechalJubileuCircuit::MarechalJubileuCircuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Diode (ledAnd (2)), Diode (ledAnd (1)), DiodePair (d4007, 1, 1), v2a.device (TriodeType::ecc83())),
      meeting (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 110.0, 0.0, 100.0e-6 },             // mains transformer T4145, C36
                  { 115.0, 5.0, 50.0e-6 },              // choke, C41
                  { 10.0e3, 0.0, 50.0e-6 },             // R51, C41
                  { 10.0e3, 0.0, 50.0e-6 },             // R50, C40
                  { 10.0e3, 0.0, 50.0e-6 } } }, 470.0)  // R49, C40
{
    draw();
}

void MarechalJubileuCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), around = n.input();
        const auto jack = n.node(), grid1 = n.node(), cathode1 = n.node(), plate1 = n.node(), hot = n.node(), wiper = n.node();
        n.capacitor (in, jack, 0.047e-6);                           // C2
        n.resistor (jack, n.ground, 1.0e6);                         // R2
        n.resistor (jack, grid1, 68.0e3);                           // R25
        n.capacitor (grid1, plate1, gridToPlate);
        n.resistor (high, plate1, 100.0e3);                         // R26
        n.capacitor (plate1, cathode1, 47.0e-12);                   // C33
        n.resistor (cathode1, n.ground, 2.7e3);                     // R1
        n.capacitor (cathode1, n.ground, 0.68e-6);                  // C1
        n.capacitor (plate1, hot, 0.022e-6);                        // C3
        gainTop = n.resistor (hot, wiper, 500.0e3);                 // VR1
        gainBottom = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (hot, wiper, 0.001e-6);                         // C5

        const auto grid2 = n.node(), cathode2 = n.node(), plate2 = n.node(), after = n.node(), rhythm = n.node();
        n.resistor (wiper, grid2, 100.0e3);                         // R27
        n.resistor (grid2, rhythm, 220.0e3);                        // R6
        n.capacitor (grid2, plate2, gridToPlate);
        n.resistor (high, plate2, 100.0e3);                         // R28
        n.capacitor (high, plate2, 470.0e-12);                      // C19
        n.resistor (cathode2, n.ground, 1.5e3);                     // R3
        n.capacitor (cathode2, n.ground, 10.0e-6);                  // C4
        n.capacitor (plate2, after, 0.022e-6);                      // C20
        n.resistor (after, rhythm, 220.0e3);                        // R7

        // The relay grounds one of the two ways to V2a.
        const auto cut = n.node(), leadWiper = n.node(), edge = n.node(), nextGrid = n.node();
        toLead = n.resistor (rhythm, n.ground, open);
        toRhythm = n.resistor (cut, n.ground, open);
        n.resistor (after, cut, 47.0e3);                            // R29
        n.capacitor (cut, n.ground, 0.001e-6);                      // C21
        leadTop = n.resistor (cut, leadWiper, 110.0e3);             // VR2
        leadBottom = n.resistor (leadWiper, n.ground, 110.0e3);
        n.resistor (leadWiper, nextGrid, 47.0e3);                   // R11
        n.resistor (rhythm, nextGrid, 110.0e3);                     // R8, R10
        n.resistor (nextGrid, edge, 47.0e3);                        // R9
        n.capacitor (edge, n.ground, 2.2e-9);                       // C6
        clip = n.resistor (rhythm, edge, open);

        n.resistor (nextGrid, around, 1.0e6 / (1.0 + v2a.gain));    // R12
        n.capacitor (nextGrid, nextPlate, v2a.capacitance (gridToPlate) + gridToCathode);

        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.port (cut, n.ground);                                     // LED3, D1, D2
        n.port (n.ground, cut);                                     // D3, LED2
        n.port (edge, n.ground);                                    // D4, D5
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = meeting.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), send = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R35
        n.resistor (cathode, n.ground, 1.5e3);                      // R32
        n.capacitor (plate, after, 0.1e-6);                         // C24
        n.resistor (after, grid, 1.0e6);                            // R12
        n.resistor (after, send, 100.0e3);                          // R34
        n.resistor (send, n.ground, 10.0e3);                        // R33
        n.capacitor (send, nextGrid, 0.1e-6);                       // C25
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R36
        n.capacitor (nextGrid, nextPlate, v2b.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (after);
    }

    {
        auto& n = tone.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), full = n.node(), foot = n.node(), body = n.node(), top = n.node(), slope = n.node();
        const auto trebleWiper = n.node(), bottom = n.node(), between = n.node(), scoop = n.node(), middleEnd = n.node(), masterWiper = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 220.0e3);                          // R38
        n.resistor (cathode, n.ground, 470.0);                      // R37
        n.capacitor (plate, full, 0.1e-6);                          // C27
        bassTop = n.resistor (full, body, 500.0e3);                 // VR6 back
        bassBottom = n.resistor (body, foot, 500.0e3);
        n.resistor (foot, n.ground, 100.0e3);                       // R16
        n.capacitor (plate, body, 4.7e-9);                          // C26
        n.capacitor (body, top, 220.0e-12);                         // C8
        n.resistor (body, slope, 100.0e3);                          // R13
        n.capacitor (slope, between, 0.1e-6);                       // C9
        n.resistor (between, bottom, 10.0e3);                       // R14
        n.capacitor (slope, scoop, 0.01e-6);                        // C10
        n.capacitor (top, middleEnd, 470.0e-12);                    // C11
        middleTop = n.resistor (middleEnd, scoop, 50.0e3);          // VR5
        middleBottom = n.resistor (scoop, n.ground, 50.0e3);
        n.capacitor (bottom, n.ground, 2.2e-9);                     // C7
        trebleTop = n.resistor (top, trebleWiper, 110.0e3);         // VR4
        trebleBottom = n.resistor (trebleWiper, bottom, 110.0e3);
        bassFoot = n.resistor (bottom, n.ground, 600.0e3);          // R15, VR6 front
        masterTop = n.resistor (trebleWiper, masterWiper, 500.0e3); // VR3
        masterBottom = n.resistor (masterWiper, n.ground, 500.0e3);
        n.capacitor (masterWiper, nextGrid, 0.022e-6);              // C28
        n.resistor (nextGrid, tail, 1.0e6);                         // R39
        n.capacitor (nextGrid, nextPlate, v3.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // R45, R46, R40, R17, R41, R20 and R19, R44, C29, C30 and C31, R21 and R22, four of 5.6 kOhm, C15. Four power tubes put 15.2 pF
    // at each grid, and 1.1 pF from there to the anode. The bias is a trimmer, see the docs.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.71e3, 100.0e3, 0.1e-6, 0.022e-6, 220.0e3, 5.6e3 / 2.0, 80.0e-12, -40.4, fromSpeaker });
    {
        auto& n = inverter.section.net;
        const auto behind = n.node();
        n.capacitor (inverter.foot, behind, 0.1e-6);                // C14
        presence = n.resistor (behind, n.ground, 11.0e3);           // VR7, R19
    }

    output.draw (transformer, builtWith, 1.0e3 / 2.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void MarechalJubileuCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, gainTop, gainBottom, 1.0e6, audioTaper (c.gain));
    pot (first, leadTop, leadBottom, 220.0e3, c.leadMaster);
    first.setOhms (toLead, c.lead ? closed : open);
    first.setOhms (toRhythm, c.lead ? open : closed);
    first.setOhms (clip, c.clip ? closed : open);
    pot (tone, trebleTop, trebleBottom, 220.0e3, c.treble);
    pot (tone, middleTop, middleBottom, 100.0e3, audioTaper (c.middle));
    pot (tone, bassTop, bassBottom, 1.0e6, audioTaper (c.bass));
    tone.setOhms (bassFoot, 100.0e3 + 1.0e6 * audioTaper (c.bass));
    pot (tone, masterTop, masterBottom, 1.0e6, audioTaper (c.master));
    inverter.section.setOhms (presence, 10.0 + 22.0e3 * (1.0 - c.presence));

    low = c.low;
    output.setTap (low ? 1.0 : 0.0);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void MarechalJubileuCircuit::setControls (const Controls& c)
{
    change (c);
    forAll ([] (auto& section) { section.refresh(); });
}

Supply<5>::Volts MarechalJubileuCircuit::getDraws() const
{
    const auto zero = Pair (0.0), screenAmps = output.screenCurrent();
    return { output.anodeCurrent() + (low ? screenAmps : zero), low ? zero : screenAmps, inverter.current(),
             meeting.portCurrent (1) + tone.portCurrent (1), first.portCurrent (1) + first.portCurrent (3) };
}

void MarechalJubileuCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void MarechalJubileuCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2a = zero, g2b = zero, g3 = Pair (55.0);
    Tube t2a { Pair (1.5), Pair (220.0) }, t2b { Pair (0.7), Pair (150.0) }, t3 { Pair (57.0), Pair (260.0) };
    auto tail = g3, behind2a = zero;
    Supply<5>::Volts draws { Pair (0.13), Pair (0.02), Pair (4.0e-3), Pair (2.0e-3), Pair (2.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2a = first.prepare (rate, { zero, v[early], v2a.cathode (g2a, t2a.cathode), v2a.plate (g2a, t2a.plate), v2a.plate (g2a, behind2a) })[0];
        const auto afterV2a = meeting.prepare (rate, { g2a, v[second], v2b.cathode (g2b, t2b.cathode), v2b.plate (g2b, t2b.plate) });
        g2b = afterV2a[0];
        const auto afterV2b = tone.prepare (rate, { g2b, v[second], v3.cathode (g3, t3.cathode), v3.plate (g3, t3.plate), tail });

        g3 = inverter.findGrid (rate, { g3, v[late], zero, zero }, tail - afterV2b[0]);
        const auto afterV3 = inverter.section.prepare (rate, { g3, v[late], zero, zero });
        output.prepare (rate, afterV3[inverter.upper], afterV3[inverter.lower], v[anodes], screenSupply());

        t2a = { afterV2a[1], afterV2a[2] };
        behind2a = afterV2a[3];
        t2b = { afterV2b[1], afterV2b[2] };
        t3 = { afterV3[inverter.cathode], afterV3[inverter.plate] };
        tail = afterV3[inverter.tail];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& next, Pair grid, const Tube& t) { return Tube { next.cathode (grid, t.cathode), next.plate (grid, t.plate) }; };
    resting = { seen (v2a, g2a, t2a), seen (v2b, g2b, t2b), seen (v3, g3, t3), v2a.plate (g2a, behind2a), tail, zero, {} };
    reset (c);
}

void MarechalJubileuCircuit::reset (const Controls& c)
{
    change (c);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair MarechalJubileuCircuit::process (Pair in)
{
    const auto& v = supply.volts;
    const auto g2a = first.process ({ in, v[early], now.v2a.cathode, now.v2a.plate, now.around })[0];

    const auto afterV2a = meeting.process ({ g2a, v[second], now.v2b.cathode, now.v2b.plate });
    now.v2a = { v2a.cathode (g2a, afterV2a[1]), v2a.plate (g2a, afterV2a[2]) };
    now.around = v2a.plate (g2a, afterV2a[3]);

    const auto afterV2b = tone.process ({ afterV2a[0], v[second], now.v3.cathode, now.v3.plate, now.tail });
    now.v2b = { v2b.cathode (afterV2a[0], afterV2b[1]), v2b.plate (afterV2a[0], afterV2b[2]) };

    const auto afterV3 = inverter.section.process ({ afterV2b[0], v[late], now.feedback, Pair (0.0) });
    output.process (afterV3[inverter.upper], afterV3[inverter.lower], v[anodes], screenSupply());
    now.v3 = { v3.cathode (afterV2b[0], afterV3[inverter.cathode]), v3.plate (afterV2b[0], afterV3[inverter.plate]) };
    now.tail = afterV3[inverter.tail];
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), afterV3[inverter.upper], afterV3[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

MarechalJubileuCircuit::Rest MarechalJubileuCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
