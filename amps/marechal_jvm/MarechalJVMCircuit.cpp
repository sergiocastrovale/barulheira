#include "MarechalJVMCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 16.0;                            // ohms
constexpr double open = 1.0e9, closed = 1.0, none = 1.0e-15;

constexpr NextGrid v6aGrid { 0.0, 60.0 }, v7bGrid { 0.85, 6.0 }, v7aGrid { 0.35, 40.0 }, v5Grid { 0.5, 20.0 };
constexpr StrongFeedback fromSpeaker { { -1.0 }, 0.4 };

/** No data for the original D5118. These are measurements of a Hammond 1750U, sold as a replacement in 100 watt Marshalls, the
    same as in Marechal2203Circuit. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** A 4x12 with Celestion G12 Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** The grid that a section ends at. */
void nextGrid (Netlist& n, const NextGrid& next, int grid, int cathode, int plate)
{
    n.capacitor (grid, plate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (grid, cathode, grid, n.ground);
}

/** V8a and V9a: a follower that carries its own grid along, so that hardly any current flows there. Returns the node behind its capacitor. */
int follower (Netlist& n, int in, int high)
{
    const auto grid = n.node(), cathode = n.node(), tail = n.node(), out = n.node();
    n.capacitor (in, grid, 22.0e-9);
    n.resistor (grid, tail, 1.0e6);
    n.resistor (cathode, tail, 1.5e3);
    n.resistor (tail, n.ground, 100.0e3);
    n.capacitor (cathode, out, 330.0e-9);
    n.port (grid, cathode);
    n.port (high, cathode);
    return out;
}
}

MarechalJVMCircuit::MarechalJVMCircuit()
    : cleanFirst (Triode (TriodeType::ecc83()), v6aGrid.device (TriodeType::ecc83()), v7aGrid.device (TriodeType::ecc83())),
      first (Triode (TriodeType::ecc83()), v6aGrid.device (TriodeType::ecc83()), v7aGrid.device (TriodeType::ecc83())),
      extra (Triode (TriodeType::ecc83()), v7bGrid.device (TriodeType::ecc83())),
      cold (Triode (TriodeType::ecc83()), v7aGrid.device (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      loop (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      last (Triode (TriodeType::ecc83()), v5Grid.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 110.0, 0.0, 110.0e-6 },             // mains transformer D5145, C82 and C51
                  { 470.0, 0.0, 110.0e-6 },             // R106, C81 and C50
                  { 22.0e3, 0.0, 47.0e-6 },             // R52, C2
                  { 15.0e3, 0.0, 22.0e-6, 1 },          // R82, C49
                  { 10.0e3, 0.0, 22.0e-6 },             // R69, C47
                  { 10.0e3, 0.0, 10.0e-6 },             // R68, C46
                  { 10.0e3, 0.0, 10.0e-6 } } }, 460.0)  // R67, C40
{
    cleanParts = drawFirst (cleanFirst, true);
    parts = drawFirst (first, false);
    drawTubes();
    drawTone();
    drawPower();
}

MarechalJVMCircuit::FirstParts MarechalJVMCircuit::drawFirst (First& section, bool isClean)
{
    auto& n = section.net;
    const auto in = n.input(), high = n.input(), cathode6a = n.input(), plate6a = n.input(), nextCathode = n.input(), nextPlate = n.input();
    const auto grid = n.node(), cathode = n.node(), plate = n.node(), bus = n.node(), wiper = n.node();
    n.capacitor (in, grid, 47.0e-9);                                // C99
    n.resistor (grid, n.ground, 1.0e6);                             // R91
    n.resistor (high, plate, 150.0e3);                              // R71
    n.capacitor (plate, cathode, 220.0e-12);                        // C41
    n.resistor (cathode, n.ground, 1.5e3);                          // R70
    n.capacitor (cathode, n.ground, 1.0e-6);                        // C52
    n.port (grid, cathode);
    n.port (plate, cathode);
    n.capacitor (plate, bus, 100.0e-9);                             // C76
    n.resistor (bus, n.ground, 2.2e6);                              // R127

    FirstParts p {};

    if (isClean)
    {
        const auto upper = n.node(), slope = n.node(), lower = n.node(), foot = n.node(), top = n.node();
        n.capacitor (bus, upper, 220.0e-12);                        // C209
        n.resistor (bus, slope, 56.0e3);                            // R207
        cleanTrebleTop = n.resistor (upper, top, 100.0e3);          // VR209
        cleanTrebleBottom = n.resistor (top, lower, 100.0e3);
        n.capacitor (slope, lower, 100.0e-9);                       // C207
        cleanBass = n.resistor (lower, foot, 100.0e3);              // VR207
        n.capacitor (slope, foot, 47.0e-9);                         // C208
        cleanMiddle = n.resistor (foot, n.ground, 10.0e3);          // VR208
        n.capacitor (top, wiper, 220.0e-12);                        // C219
        p.gainTop = n.resistor (top, wiper, 500.0e3);               // VR210
    }
    else
    {
        const auto middleOf = n.node(), top = n.node();
        before = n.capacitor (bus, middleOf, 10.0e-9);              // C229, C204 or C224
        n.resistor (middleOf, top, 470.0e3);                        // R240, R203 or R234
        across = n.capacitor (middleOf, top, 470.0e-12);            // C230
        toWiper = n.capacitor (middleOf, wiper, none);              // C205 or C225
        topToWiper = n.capacitor (top, wiper, 1.0e-9);              // C231
        p.gainTop = n.resistor (top, wiper, 500.0e3);               // VR220, VR205 or VR215
    }

    p.gainBottom = n.resistor (wiper, n.ground, 500.0e3);
    n.resistor (wiper, n.ground, 4.7e6);                            // R117
    const auto grid6a = n.node(), next = n.node();
    n.resistor (wiper, grid6a, 220.0e3);                            // R93
    nextGrid (n, v6aGrid, grid6a, cathode6a, plate6a);
    p.relay = n.resistor (wiper, next, closed);                     // RL3b, RL4b
    p.leak = n.resistor (next, n.ground, 470.0e3);                  // R95, R98
    p.nextFarads = n.capacitor (next, nextPlate, v7aGrid.capacitance (gridToPlate) + gridToCathode);
    n.port (next, nextCathode, next, n.ground);
    n.output (grid6a);
    n.output (next);
    return p;
}

void MarechalJVMCircuit::drawTubes()
{
    {
        auto& n = extra.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), behind = n.node(), next = n.node();
        n.resistor (high, plate, 220.0e3);                          // R72
        n.resistor (cathode, n.ground, 2.7e3);                      // R116
        n.capacitor (cathode, n.ground, 680.0e-9);                  // C83
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.capacitor (plate, behind, 22.0e-9);                       // C43
        n.resistor (behind, next, 220.0e3);                         // R94
        n.resistor (next, n.ground, 470.0e3 * 10.0e6 / 10.47e6);    // R95, R128
        nextGrid (n, v7bGrid, next, nextCathode, nextPlate);
        n.output (next);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = cold.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), middleOf = n.node(), foot = n.node(), behind = n.node(), next = n.node();
        n.resistor (high, middleOf, 82.0e3);                        // R73
        n.resistor (middleOf, plate, 22.0e3);                       // R74
        n.capacitor (middleOf, foot, 1.0e-6);                       // C45
        moreGain = n.resistor (foot, n.ground, 1.0e6);              // R76, RL2b
        n.capacitor (high, plate, 1.0e-9);                          // C44
        n.resistor (cathode, n.ground, 10.0e3);                     // R96
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.capacitor (plate, behind, 22.0e-9);                       // C77
        n.resistor (behind, next, 100.0e3);                         // R129
        n.resistor (next, n.ground, 470.0e3 * 10.0e6 / 10.47e6);    // R98, R130
        nextGrid (n, v7aGrid, next, nextCathode, nextPlate);
        n.output (next);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = loop.net;
        const auto in = n.input(), highA = n.input(), highB = n.input();
        const auto sent = follower (n, in, highA);                  // C84, R77, V8a, R78, R79, C60
        const auto back = n.node(), sum = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), behind = n.node(), out = n.node();
        n.resistor (sent, n.ground, 19.7e3);                        // R2, R1
        n.resistor (sent, back, 22.0e3);                            // R5
        n.resistor (back, n.ground, 200.0e3);                       // VR1, whose foot RL1b puts to ground
        n.resistor (back, sum, 1.0e6);                              // R99
        n.resistor (sum, behind, 4.7e6);                            // R100
        n.capacitor (sum, grid, 22.0e-9);                           // C67
        n.resistor (grid, n.ground, 1.0e6);                         // R132
        n.capacitor (grid, plate, gridToPlate);
        n.capacitor (grid, cathode, gridToCathode);
        n.resistor (highB, plate, 150.0e3);                         // R80
        n.resistor (cathode, n.ground, 2.2e3);                      // R133
        n.capacitor (cathode, n.ground, 22.0e-6);                   // C85
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.capacitor (plate, behind, 47.0e-9);                       // C48
        n.resistor (behind, n.ground, 552.0e3);                     // R103, R104: on to the reverb
        n.resistor (behind, out, 100.0e3);                          // R101
        n.resistor (out, n.ground, 120.0e3);                        // R102, from the reverb
        n.output (out);
    }

    {
        auto& n = last.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto sent = follower (n, in, high);                   // C86, R135, V9a, R137, R134, C61
        const auto wiper = n.node(), behind = n.node(), grid5 = n.node();
        n.resistor (sent, n.ground, 200.0e3 * 430.0e3 / 630.0e3);   // the other Master, R119 and R120
        masterTop = n.resistor (sent, wiper, 100.0e3);              // VR302 or VR301
        masterBottom = n.resistor (wiper, n.ground, 100.0e3);
        n.resistor (wiper, n.ground, 4.7e6);                        // R55
        n.resistor (wiper, behind, 10.0e3);                         // R56
        n.capacitor (behind, grid5, 22.0e-9);                       // C17
        n.resistor (grid5, tail, 1.0e6);                            // R43
        nextGrid (n, v5Grid, grid5, nextCathode, nextPlate);
        n.output (grid5);
    }
}

/** V8b drives the Volume of Clean and the tone controls of Crunch together, or those of OD1 and OD2 together. */
void MarechalJVMCircuit::drawTone()
{
    auto& n = tone.net;
    const auto grid = n.input(), high = n.input(), highB = n.input();
    const auto cathode = n.node(), plate = n.node(), cathodeB = n.node(), a = n.node(), bus = n.node();
    n.resistor (high, plate, 220.0e3);                              // R75
    n.resistor (cathode, n.ground, 820.0);                          // R97
    n.resistor (cathodeB, n.ground, 47.0e3);                        // R118
    n.capacitor (cathodeB, a, 330.0e-9);                            // C78
    n.resistor (a, n.ground, 470.0e3 * 2.35e6 / 2.82e6);            // R131, R219, R226
    n.port (grid, cathode);
    n.port (plate, cathode);
    n.port (plate, cathodeB);
    n.port (highB, cathodeB);

    {
        const auto x = n.node(), y = n.node(), wiper = n.node(), out = n.node();
        toClean = n.resistor (a, x, 10.0e3);                        // R224, RL204b
        n.capacitor (x, y, 4.7e-9);                                 // C216
        cleanTop = n.resistor (y, wiper, 720.0e3);                  // R223, VR206
        cleanBottom = n.resistor (wiper, n.ground, 500.0e3);
        straight = n.resistor (x, out, 47.0e3);                     // R225, RL205b
        fromWiper = n.resistor (wiper, out, open);
        muteClean = n.resistor (out, n.ground, open);               // RL206b
        n.resistor (out, bus, 330.0e3);                             // R221
    }

    for (const auto isOwn : { true, false })
    {
        Stack s {};
        const auto start = isOwn ? a : n.node(), upper = n.node(), wiper = n.node(), lower = n.node(), slope = n.node(), foot = n.node(), foot2 = n.node();
        n.capacitor (start, upper, 470.0e-12);                      // C217, C203 or C211
        s.slope = n.resistor (start, slope, 33.0e3);                // R239, R202 or R220
        s.trebleTop = n.resistor (upper, wiper, 100.0e3);
        s.trebleBottom = n.resistor (wiper, lower, 100.0e3);
        n.capacitor (slope, lower, 22.0e-9);                        // C228, C201 or C222
        s.bass = n.resistor (lower, foot, 500.0e3);
        n.capacitor (slope, foot2, 22.0e-9);                        // C227, C202 or C223
        s.middleTop = n.resistor (foot, foot2, 10.0e3);
        s.middleBottom = n.resistor (foot2, n.ground, 10.0e3);

        if (isOwn)
        {
            const auto volume = n.node();
            s.volumeTop = n.resistor (wiper, volume, 539.0e3);      // R238, R201 or R233, and VR216, VR201 or VR211
            s.volumeBottom = n.resistor (volume, n.ground, 500.0e3);
            muteOwn = n.resistor (volume, n.ground, open);          // RL207b, RL201b or RL202b
            n.resistor (volume, bus, 330.0e3);                      // R222, R217 or R218
            own = s;
        }
        else
        {
            s.feed = n.resistor (a, start, closed);                 // RL204b
            s.volumeTop = n.resistor (wiper, n.ground, 539.0e3);    // the wiper of its Volume is at ground
            other = s;
        }
    }

    n.resistor (bus, n.ground, 330.0e3 / 2.0);                      // those of the two channels that are off
    n.output (bus);
    n.output (cathode);
    n.output (plate);
}

void MarechalJVMCircuit::drawPower()
{
    // C13 lies between the plates, C7 and C8 from each side to ground. Two power tubes a side put 30.4 pF there, and 2.2 pF to the anodes.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 82.0e3, 100.0e-9, 47.0e-9, 220.0e3, 5.6e3 / 2.0,
                     47.0e-12 + 0.5 * 120.0e-12 + 17.0e-12, -39.5, fromSpeaker, 1.0e6 });
    auto& n = inverter.section.net;
    const auto behind = n.node(), presenceTop = n.node(), resonanceTop = n.node(), coil = n.node(), far = n.node();
    n.capacitor (inverter.winding, inverter.foot, 120.0e-12);       // C24
    n.capacitor (inverter.foot, behind, 100.0e-9);                  // C310
    n.resistor (behind, presenceTop, 1.5e3);                        // R321
    presence = n.resistor (presenceTop, n.ground, 5.0e3);           // VR306
    resonance = n.resistor (inverter.foot, resonanceTop, 5.27e3);   // R320, VR305
    n.capacitor (resonanceTop, coil, 10.0e-6);                      // C10

    // The transistor TR1 with R9, C11, R11 and R12 acts like a coil: 150 ohms, and some 30 of its own, times 500 kilohms times 10 nF.
    n.inductor (coil, far, 0.9);
    n.resistor (far, n.ground, 180.0);

    output.draw (transformer, builtWith, 1.0e3 / 2.0);              // R34, R35, R40, R41
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void MarechalJVMCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    const auto& k = c.channels[(size_t) path.channel];
    const auto isClean = path.channel == clean;

    // Gain, and what the relays put behind it
    const auto nextIsCold = path.usesCold();
    const auto nextFarads = (nextIsCold ? v7bGrid : v7aGrid).capacitance (gridToPlate) + gridToCathode;
    const auto connect = [&] (First& section, const FirstParts& p)
    {
        pot (section, p.gainTop, p.gainBottom, 1.0e6, audioTaper (k.gain));
        section.setOhms (p.relay, path.usesExtra() ? open : closed);
        section.setOhms (p.leak, nextIsCold ? 470.0e3 : 470.0e3 / 2.0);
        section.setFarads (p.nextFarads, nextFarads);
        std::get<2> (section.devices) = (nextIsCold ? v7bGrid : v7aGrid).device (TriodeType::ecc83());
    };

    if (isClean)
    {
        connect (cleanFirst, cleanParts);
        pot (cleanFirst, cleanTrebleTop, cleanTrebleBottom, 200.0e3, k.treble);
        cleanFirst.setOhms (cleanBass, 200.0e3 * audioTaper (k.bass));
        cleanFirst.setOhms (cleanMiddle, 20.0e3 * k.middle);
    }
    else
    {
        connect (first, parts);
        const auto isCrunch = path.channel == crunch, isFirst = path.channel == od1;
        first.setFarads (before, isCrunch ? 10.0e-9 : isFirst ? 3.3e-9 : 1.0e-9);
        first.setFarads (across, isCrunch ? 470.0e-12 : none);
        first.setFarads (toWiper, isCrunch ? none : isFirst ? 1.0e-9 : 1.5e-9);
        first.setFarads (topToWiper, isCrunch ? 1.0e-9 : none);
    }

    cold.setOhms (moreGain, path.hasMoreGain() ? 1.0e6 : closed);

    // Tone controls and Volume
    const auto set = [&] (const Stack& s, int channel)
    {
        const auto& t = c.channels[(size_t) channel];
        tone.setOhms (s.slope, channel == od2 ? 47.0e3 : 33.0e3);
        pot (tone, s.trebleTop, s.trebleBottom, 200.0e3, t.treble);
        tone.setOhms (s.bass, 1.0e6 * audioTaper (t.bass));
        pot (tone, s.middleTop, s.middleBottom, 20.0e3, t.middle);
        tone.setOhms (s.volumeTop, 39.0e3 + 1.0e6 * (1.0 - t.volume));
    };

    const auto shown = path.isHigh() ? path.channel : (int) crunch;
    const auto throughVolume = isClean && path.mode != green;
    set (own, shown);
    set (other, path.channel == od1 ? od2 : od1);
    tone.setOhms (own.volumeBottom, 1.0e6 * c.channels[(size_t) shown].volume);
    tone.setOhms (other.feed, path.isHigh() ? closed : open);
    tone.setOhms (toClean, path.isHigh() ? open : 10.0e3);
    tone.setOhms (cleanTop, 220.0e3 + 1.0e6 * (1.0 - c.channels[clean].volume));
    tone.setOhms (cleanBottom, 1.0e6 * c.channels[clean].volume);
    tone.setOhms (straight, isClean && ! throughVolume ? 47.0e3 : open);
    tone.setOhms (fromWiper, throughVolume ? closed : open);
    tone.setOhms (muteClean, isClean ? open : closed);
    tone.setOhms (muteOwn, isClean ? closed : open);

    pot (last, masterTop, masterBottom, 200.0e3, c.masters[c.second ? 1 : 0]);
    inverter.section.setOhms (presence, 10.0e3 * audioTaper (1.0 - c.presence));
    inverter.section.setOhms (resonance, 270.0 + 10.0e3 * audioTaper (1.0 - c.resonance));

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void MarechalJVMCircuit::setControls (const Controls& c)
{
    wanted = c;                                     // another channel or mode waits until the sound is gone
    change (c);
    forAll ([] (auto& section) { section.refresh(); });
}

/** The relays switch. What was in the parts before them does not matter any more, because nothing is heard for a moment. */
void MarechalJVMCircuit::changePath()
{
    path = { wanted.channel, wanted.modes[(size_t) wanted.channel] };
    change (wanted);
    for (auto* section : { &cleanFirst, &first })
        section->reset();

    extra.reset();
    cold.reset();
    tone.reset();
    now.v6a = resting.v6a;
    now.v7b = resting.v7b;
    now.v7a = resting.v7a;
}

Supply<7>::Volts MarechalJVMCircuit::getDraws() const
{
    // The resistors beside the big capacitors, R81 and R83 for the heaters, and TR1 with R13 draw some current too.
    const auto& v = supply.volts;
    return { output.anodeCurrent() + v[anodes] * Pair (1.0 / 440.0e3), output.screenCurrent() + v[screens] * Pair (1.0 / 245.0e3),
             inverter.current() + v[late] * Pair (1.0 / 350.0e3), loop.portCurrent (3) + last.portCurrent (1), tone.portCurrent (3) + loop.portCurrent (1),
             cold.portCurrent (1) + tone.portCurrent (1), (path.channel == clean ? cleanFirst : first).portCurrent (1) + extra.portCurrent (1) };
}

void MarechalJVMCircuit::setTolerance (double signal, double power)
{
    forAll ([signal] (auto& section) { section.tolerance = signal; });
    cleanFirst.tolerance = first.tolerance = 0.25 * signal;         // their signals are the smallest
    output.section.tolerance = power;
}

void MarechalJVMCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    levelStep = 1.0 / (0.005 * rate);
    wanted = c;
    path = { c.channel, c.modes[(size_t) c.channel] };
    change (c);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g6a = zero, gb = zero, g7a = zero, bus = zero, q = zero, g5 = Pair (55.0);
    Tube t6a { Pair (1.5), Pair (200.0) }, t7b { Pair (2.5), Pair (260.0) }, t7a { Pair (1.0), Pair (150.0) }, t5 { Pair (57.0), Pair (260.0) };
    auto tail = g5;
    Supply<7>::Volts draws { Pair (0.13), Pair (0.02), Pair (4.0e-3), Pair (2.0e-3), Pair (4.0e-3), Pair (1.0e-3), Pair (2.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);
    const auto seen = [] (const NextGrid& next, Pair grid, const Tube& t) { return Tube { next.cathode (grid, t.cathode), next.plate (grid, t.plate) }; };

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto s6a = seen (v6aGrid, g6a, t6a), sb = seen (v7bGrid, gb, t7b), sa = seen (v7aGrid, g7a, t7a), s5 = seen (v5Grid, g5, t5);
        const auto direct = path.usesCold() ? sb : sa;
        const auto afterClean = cleanFirst.prepare (rate, { zero, v[early], s6a.cathode, s6a.plate, direct.cathode, direct.plate });
        const auto afterFirst = first.prepare (rate, { zero, v[early], s6a.cathode, s6a.plate, direct.cathode, direct.plate });
        const auto& after6b = path.channel == clean ? afterClean : afterFirst;
        g6a = after6b[0];

        const auto after6a = extra.prepare (rate, { g6a, v[early], sb.cathode, sb.plate });
        gb = path.usesExtra() ? after6a[0] : after6b[1];
        const auto after7b = cold.prepare (rate, { gb, v[fourth], sa.cathode, sa.plate });
        g7a = path.usesCold() ? after7b[0] : after6b[1];
        const auto after7a = tone.prepare (rate, { g7a, v[fourth], v[third] });
        bus = after7a[0];
        q = loop.prepare (rate, { bus, v[third], v[second] })[0];
        const auto after9 = last.prepare (rate, { q, v[second], s5.cathode, s5.plate, tail });

        g5 = inverter.findGrid (rate, { g5, v[late], zero, zero }, tail - after9[0]);
        const auto after5 = inverter.section.prepare (rate, { g5, v[late], zero, zero });
        output.prepare (rate, after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

        t6a = { after6a[1], after6a[2] };
        t7b = { after7b[1], after7b[2] };
        t7a = { after7a[1], after7a[2] };
        t5 = { after5[inverter.cathode], after5[inverter.plate] };
        tail = after5[inverter.tail];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    resting = { seen (v6aGrid, g6a, t6a), seen (v7bGrid, gb, t7b), seen (v7aGrid, g7a, t7a), seen (v5Grid, g5, t5), tail, zero, {} };
    setTolerance (2.0e-3, 5.0e-2);
    reset (c);
}

void MarechalJVMCircuit::reset (const Controls& c)
{
    wanted = c;
    path = { c.channel, c.modes[(size_t) c.channel] };
    level = 1.0;
    change (c);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair MarechalJVMCircuit::process (Pair in)
{
    if (const Path next { wanted.channel, wanted.modes[(size_t) wanted.channel] }; ! (next == path))
    {
        level -= levelStep;
        if (level <= 0.0)
        {
            changePath();
            level = -3.0;                           // the grids behind the relays need a moment to find their new rest
        }
    }
    else if (level < 1.0)
        level = juce::jmin (1.0, level + levelStep);

    // A tube that the relays leave out is not solved. For the part before it, it counts as if it did what NextGrid expects.
    const auto& v = supply.volts;
    const auto direct = path.usesCold() ? now.v7b : now.v7a;
    const auto after6b = (path.channel == clean ? cleanFirst : first).process ({ in, v[early], now.v6a.cathode, now.v6a.plate, direct.cathode, direct.plate });
    auto grid = after6b[1];

    if (path.usesExtra())
    {
        const auto after6a = extra.process ({ after6b[0], v[early], now.v7b.cathode, now.v7b.plate });
        now.v6a = { v6aGrid.cathode (after6b[0], after6a[1]), v6aGrid.plate (after6b[0], after6a[2]) };
        grid = after6a[0];
    }

    if (path.usesCold())
    {
        const auto after7b = cold.process ({ grid, v[fourth], now.v7a.cathode, now.v7a.plate });
        now.v7b = { v7bGrid.cathode (grid, after7b[1]), v7bGrid.plate (grid, after7b[2]) };
        grid = after7b[0];
    }

    const auto after7a = tone.process ({ grid, v[fourth], v[third] });
    now.v7a = { v7aGrid.cathode (grid, after7a[1]), v7aGrid.plate (grid, after7a[2]) };

    const auto afterLoop = loop.process ({ after7a[0] * Pair (juce::jmax (0.0, level)), v[third], v[second] });
    const auto g5 = last.process ({ afterLoop[0], v[second], now.v5.cathode, now.v5.plate, now.tail })[0];
    const auto after5 = inverter.section.process ({ g5, v[late], now.feedback, Pair (0.0) });
    output.process (after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

    now.v5 = { v5Grid.cathode (g5, after5[inverter.cathode]), v5Grid.plate (g5, after5[inverter.plate]) };
    now.tail = after5[inverter.tail];
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after5[inverter.upper], after5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

MarechalJVMCircuit::Rest MarechalJVMCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
