#include "BancoVCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 4.0;                             // ohms
constexpr double closed = 1.0, open = 1.0e9, none = 1.0e-15;
constexpr double lit = 100.0;                                       // a J175 that conducts

/** Of a switch that is off, so that its capacitor is charged when it goes on. No current flows there at rest, so the first finds the same rest sooner. */
constexpr double leakAtStart = 30.0e3, leakLater = 30.0e6;
constexpr double fullVolts = 447.5, halfVolts = 454.4;              // at the anodes, with four power tubes and with two

/** The tubes that are off still draw their current: of supply C and of supply E, in each channel. */
constexpr std::array<double, 3> idleLate { 3.24e-3, 3.28e-3, 0.0 }, idleEarly { 1.21e-3, 1.23e-3, 2.81e-3 };
constexpr double loopAmperes = 1.38e-3;                             // V6b, which is bypassed

constexpr NextGrid v1b { 0.0, 70.0 }, v5a { 0.0, 65.0 }, v6a { 0.0, 50.0 }, v7 { 0.5, 25.0 };
constexpr NextGrid whole { 0.0, 50.0 }, bare { 0.7, 25.0 }, partly { 0.3, 35.0 }, coldBare { 0.5, 30.0 }, coldWhole { 0.0, 45.0 };     // with all of a capacitor at the cathode, none, some

/** The first is exact. With little Presence there is so much feedback that it whistles after a loud note, and the second does not. */
constexpr StrongFeedback fromSpeaker { { -0.14 }, 0.3 }, withLittlePresence { { -0.6 }, 1.2 };


/** What the transistors of the equalizer can put out around their resting voltage, from a supply of 24 volts. */
constexpr double lowestIn = -15.6, lowestOut = -11.5, lowestOutFree = -15.0, highest = 8.2;
constexpr double baseRoom = 7.7;                                    // volts from the base of Q1 to that supply
constexpr DiodePair::Type baseDiode { 1.0e-14, 1.0 };

/** 2000 ohms, as for Mesa's other transformers for four 6L6GC. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.37e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

Pair clip (Pair volts, double low)      { return max (min (volts, Pair (highest)), Pair (low)); }

template <size_t count, typename Make>
auto eachOf (Make&& make)
{
    return [&]<size_t... i> (std::index_sequence<i...>) { return std::array { ((void) i, make())... }; } (std::make_index_sequence<count>());
}

struct Nodes { int cathode, plate; };

/** One tube between its grid and its plate. */
Nodes drawTube (Netlist& n, int grid, int high, double plateOhms, double cathodeOhms)
{
    const Nodes t { n.node(), n.node() };
    n.resistor (high, t.plate, plateOhms);
    n.resistor (t.cathode, n.ground, cathodeOhms);
    n.port (grid, t.cathode);
    n.port (t.plate, t.cathode);
    return t;
}

/** A capacitor from a cathode to ground with something in series that switches it. */
int drawBypass (Netlist& n, int cathode, double farads)
{
    const auto below = n.node();
    n.capacitor (cathode, below, farads);
    return n.resistor (below, n.ground, leakAtStart);
}

/** Ends a section in front of the grid of the next tube. Returns the capacitance, for tubes that change. */
int drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    const auto farads = n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    return farads;
}

/** The zeners behind a Master, and the way into Q1, whose base cannot go above its supply. */
void drawQ1 (Netlist& n, int bus)
{
    const auto base = n.node();
    n.port (bus, n.ground);
    n.capacitor (bus, base, 0.1e-6);                                // C45
    n.resistor (base, n.ground, 470.0e3 / 1.47);                    // R69, R72
    n.port (base, n.supply (baseRoom));
    n.output (base);
}
}

BancoVCircuit::BancoVCircuit()
    : firstA (Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      firstB (eachOf<3> ([] { return typename decltype (firstB)::value_type (Triode (TriodeType::ecc83()), whole.device (TriodeType::ecc83())); })),
      tone (eachOf<3> ([] { return typename decltype (tone)::value_type (Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())); })),
      firstC (Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      rhythm (eachOf<4> ([] { return typename decltype (rhythm)::value_type (Triode (TriodeType::ecc83()), whole.device (TriodeType::ecc83()), TriodeGrid { &TriodeType::ecc83(), 1.0 }); })),
      split (Triode (TriodeType::ecc83()), v5a.device (TriodeType::ecc83())),
      drive (Triode (TriodeType::ecc83()), coldWhole.device (TriodeType::ecc83())),
      boost (Triode (TriodeType::ecc83()), whole.device (TriodeType::ecc83())),
      third (eachOf<2> ([] { return typename decltype (third)::value_type (Triode (TriodeType::ecc83()), v6a.device (TriodeType::ecc83())); })),
      masterB (eachOf<3> ([] { return typename decltype (masterB)::value_type (Triode (TriodeType::ecc83()), Zeners (31.4), Diode (baseDiode)); })),
      lastA (Triode (TriodeType::ecc83()), Zeners (31.4), Diode (baseDiode)),
      lastC (Triode (TriodeType::ecc83()), Zeners (31.4), Diode (baseDiode)),
      entry (eachOf<5> ([] { return typename decltype (entry)::value_type (v7.device (TriodeType::ecc83())); })),
      inverter (eachOf<5> ([] { return LongTail<12> (TriodeType::ecc83(), PentodeType::tube6L6GC(), 1.0); })),
      outer (PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }, PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }),
      output (PentodeType::tube6L6GC(), 2.0),
      springs ({ &TriodeType::ecc83(), 1.0, 1.0e-6, 10.0e6, 1.5e3, 750.0e-12, 100.0e3, 2.2e3, 1.0e-6, 3.0e-9, 56.0e3, 250.0e3, true, 1.0e12, 1.0e-6, 10.0e3 }),
      leadSprings ({ &TriodeType::ecc83(), 1.0e6, 1.0e-6, 206.25e3, 1.5e3, 750.0e-12, 100.0e3, 2.2e3, 1.0e-6, 10.0e-9, 3.3e3, 100.0e3, true, 1.0e12, 1.0e-6, 10.0e3 }),
      supplies (eachOf<5> ([] { return Supply<4> ({ { { 100.0, 0.0, 110.0e-6 },             // mains transformer, C83 and C84
                  { 60.0, 5.0, 30.0e-6 },               // choke, C86
                  { 5.6e3, 0.0, 33.0e-6 },              // R149, C87
                  { 1.0e3, 0.0, 33.0e-6 } } }, fullVolts); }))      // R131, C88
{
    drawFirst();
    drawMiddle();
    drawLead();
    drawLast();
    drawEqualizer();
    drawPower();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

/** V1a with what follows it in each channel, and V2a. */
void BancoVCircuit::drawFirst()
{
    const auto drawControls = [] (Netlist& n, int top, int wiper, int bottom, int middle, double treble)
    {
        return Stack { n.resistor (top, wiper, 0.5 * treble), n.resistor (wiper, bottom, 0.5 * treble), n.resistor (bottom, middle, 125.0e3), n.resistor (middle, n.ground, 5.0e3) };
    };

    {
        auto& n = firstA.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);     // R4, R2
        n.capacitor (cathode, n.ground, 0.47e-6);                   // C1
        fatA = drawBypass (n, cathode, 15.0e-6);                    // C2, J175A
        const auto shunt = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node(), gain = n.node(), nextGrid = n.node();
        n.resistor (plate, shunt, 82.0e3);                          // R6
        n.capacitor (shunt, n.ground, 0.15e-6);                     // C3
        n.capacitor (plate, top, 250.0e-12);                        // C4
        n.resistor (plate, slope, 100.0e3);                         // R7
        n.capacitor (slope, bottom, 0.1e-6);                        // C5
        n.capacitor (slope, middle, 0.047e-6);                      // C6
        stackA = drawControls (n, top, wiper, bottom, middle, 250.0e3);
        gainTopA = n.resistor (wiper, gain, 500.0e3);
        gainBottomA = n.resistor (gain, n.ground, 500.0e3);
        n.capacitor (wiper, gain, 120.0e-12);                       // C7
        seriesA = n.resistor (gain, nextGrid, 100.0e3);             // R216, RYM3A
        loadA = n.resistor (gain, n.ground, 475.0e3);               // R110
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1b);
        n.output (nextGrid);
    }

    for (auto& section : firstB)
    {
        auto& n = section.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), top = n.node(), bright = n.node(), nextGrid = n.node();
        plateB = n.resistor (high, plate, 100.0e3);                 // R4, and R4A over RYM4A
        cathodeB = n.resistor (cathode, n.ground, 1.5e3);           // R2, and R3 over RYM5A
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.capacitor (cathode, n.ground, 0.47e-6);
        fatB = drawBypass (n, cathode, 15.0e-6);
        n.capacitor (plate, after, 5.0e-9);                         // C7A
        n.resistor (after, n.ground, 1.0e6);                        // R9
        n.resistor (after, top, 220.0e3);                           // R8
        n.capacitor (after, bright, 500.0e-12);                     // C8A
        brightB = n.resistor (bright, top, open);                   // RYM4A
        gainTopB = n.resistor (top, nextGrid, 500.0e3);
        gainBottomB = n.resistor (nextGrid, n.ground, 500.0e3);
        n.resistor (nextGrid, n.ground, 220.0e3);                   // R10
        afterGainFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, whole);
        n.output (nextGrid);
    }

    for (auto& section : tone)
    {
        auto& n = section.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);     // R11, R19
        bypassB = drawBypass (n, cathode, 0.22e-6);                 // C13, R20, RYM4B
        bigBypassB = drawBypass (n, cathode, 15.0e-6);              // C12, RYM5B
        const auto start = n.node(), thick = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), between = n.node(),
                   lower = n.node(), middle = n.node();
        beforeB = n.resistor (plate, start, closed);                // R11A, RYM4C
        n.capacitor (plate, start, 500.0e-12);                      // C9A
        n.capacitor (start, top, 250.0e-12);                        // C9
        n.capacitor (start, thick, 500.0e-12);                      // C8
        thickB = n.resistor (thick, top, 10.0e6);                   // R13, RYM45
        scoopB = n.resistor (start, slope, 100.0e3);                // R12, and R212 in Mark I
        bassFarads = n.capacitor (slope, between, 0.1e-6);          // C10 or C11. R207 is on the one side of it or on the other
        overB = n.resistor (between, bottom, closed);
        underB = n.resistor (between, lower, closed);
        n.capacitor (slope, middle, 0.047e-6);                      // C11A
        stackB = { n.resistor (top, wiper, 125.0e3), n.resistor (wiper, bottom, 125.0e3), n.resistor (lower, middle, 125.0e3), n.resistor (middle, n.ground, 5.0e3) };

        const auto a = n.node(), b = n.node(), c = n.node(), nextGrid = n.node();
        n.resistor (wiper, a, 120.0e3);                             // R14
        dampB = n.resistor (a, b, 33.0e3);                          // R15, RYM6B
        n.capacitor (b, n.ground, 120.0e-12);                       // C97
        n.resistor (b, c, 330.0e3);                                 // R17
        n.resistor (c, n.ground, 470.0e3);                          // R18
        n.capacitor (c, n.ground, 47.0e-12);                        // C96
        upperTap = n.resistor (b, nextGrid, closed);                // RYM5B
        lowerTap = n.resistor (c, nextGrid, open);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1b);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = firstC.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 150.0e3, 1.5e3);     // R5, R2
        n.capacitor (cathode, n.ground, 0.47e-6);                   // C1. C2 is off in this channel
        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node(), nextGrid = n.node();
        n.capacitor (plate, top, 1.0e-9);                           // C14, C15
        n.resistor (plate, slope, 100.0e3);                         // R27
        n.capacitor (slope, bottom, 0.1e-6);                        // C16
        n.capacitor (slope, middle, 0.047e-6);                      // C17
        stackC = drawControls (n, top, wiper, bottom, middle, 200.0e3);
        n.resistor (wiper, nextGrid, 386.0e3);                      // R22, R23
        n.capacitor (top, nextGrid, 180.0e-12);                     // C18
        n.resistor (nextGrid, n.ground, 570.0e3);                   // R24, R25
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1b);
        n.output (nextGrid);
    }
}

/** V1b in channels 1 and 2, up to the grid of V3a. */
void BancoVCircuit::drawMiddle()
{
    for (auto& section : rhythm)
    {
        auto& n = section.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), wet = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);         // R27, R26
        n.capacitor (cathode, n.ground, 0.47e-6);                       // C19A
        bigBypass = drawBypass (n, cathode, 15.0e-6);                   // C19, RYM4B
        const auto after = n.node(), driver = n.node(), a = n.node(), b = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);                           // C20
        n.resistor (after, n.ground, 100.0e3);                          // R35

        // The way to V4a. Its grid cuts off loud signals at about the 2.6 volts of its cathode, and so shifts this whole stage.
        n.resistor (after, driver, 475.0e3);                            // R28
        n.capacitor (after, driver, 250.0e-12);                         // C21
        n.resistor (driver, n.ground, 143.5e3);                         // R59 and 3.3 megohms

        n.resistor (after, a, 475.0e3);                                 // R30
        n.capacitor (after, a, 500.0e-12);                              // C22
        n.resistor (a, n.ground, 3.3e6);                                // R34
        n.capacitor (a, n.ground, 180.0e-12);                           // C118
        pastOhms = n.resistor (after, b, 2.2e6);                        // R32 or R31, RYM1
        n.capacitor (after, b, 20.0e-12);                               // C23
        padOhms = n.resistor (b, n.ground, 680.0e3);                    // R33
        fromTweed = n.resistor (a, nextGrid, open);                     // RYM3B
        fromOthers = n.resistor (b, nextGrid, closed);
        wetOhms = n.resistor (wet, nextGrid, 725.0e3);                  // R42 and Reverb
        rhythmFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, whole);
        n.port (driver, n.supply (2.6));
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (driver);
    }
}

/** V1b, V5a and V4b of channel 3. */
void BancoVCircuit::drawLead()
{
    {
        auto& n = split.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), joined = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);
        n.capacitor (cathode, n.ground, 15.47e-6);                  // C19, C19A
        const auto after = n.node(), top = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, n.ground, 100.0e3);
        n.resistor (after, joined, 3.3e6);                          // R36, past the two tubes
        n.capacitor (after, joined, 20.0e-12);                      // C24
        n.resistor (after, top, 680.0e3);                           // R51
        gainTopC = n.resistor (top, nextGrid, 500.0e3);
        gainBottomC = n.resistor (nextGrid, n.ground, 500.0e3);
        n.resistor (nextGrid, n.ground, 475.0e3);                   // R52
        n.capacitor (nextGrid, nextCathode, 120.0e-12);             // C35
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v5a);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (after);
    }

    {
        auto& n = drive.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 82.0e3, 1.5e3);      // R54, R53
        n.capacitor (cathode, n.ground, 2.2e-6);                    // C36
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.02e-6);                        // C37
        n.resistor (after, nextGrid, 270.0e3);                      // R55
        n.resistor (nextGrid, n.ground, 68.0e3);                    // R56
        n.capacitor (nextGrid, n.ground, 1.0e-9);                   // C38
        dampFarads = n.capacitor (nextGrid, nextCathode, 120.0e-12);    // C39
        driveFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, coldWhole);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = boost.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), before = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 270.0e3, 3.3e3);     // R40, R57
        brightC = drawBypass (n, cathode, 0.22e-6);                 // C40, J175J
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C28
        n.resistor (after, nextGrid, 220.0e3);                      // R39
        n.capacitor (after, nextGrid, 250.0e-12);                   // C27
        n.resistor (before, nextGrid, 3.3e6);                       // R36
        n.capacitor (before, nextGrid, 20.0e-12);                   // C24
        n.resistor (nextGrid, n.ground, 680.0e3 / 7.8);             // R37, R38
        n.capacitor (nextGrid, n.ground, 547.0e-12);                // C25, C26
        boostFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, whole);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }
}

/** From V3a to Q1. */
void BancoVCircuit::drawLast()
{
    for (auto& section : third)
    {
        auto& n = section.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), wet = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);     // R43, R44
        hundred = drawBypass (n, cathode, 100.0e-6);                // C31, J175C
        two = drawBypass (n, cathode, 2.2e-6);                      // C32, J175B
        const auto after = n.node(), side = n.node(), drop = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C33
        n.resistor (after, side, 47.0e3);                           // R45 or R68
        sideOhms = n.resistor (side, n.ground, 47.0e3);             // R46, and the way to V4a
        bold = n.resistor (side, drop, 150.0e3);                    // R47, or R67 and R98
        dropOhms = n.resistor (drop, n.ground, 4.7e3);              // R49
        leadWetOhms = n.resistor (wet, drop, 100.0e3);              // Reverb
        stopper = n.resistor (drop, nextGrid, 3.3e3);               // R210, RYM8
        masterOhms = n.resistor (nextGrid, n.ground, 47.0e3);       // R48, or R129 with Master
        thirdFarads = n.capacitor (nextGrid, nextCathode, 120.0e-12);   // C44
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v6a);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (side);
    }

    for (auto& section : masterB)
    {
        auto& n = section.net;
        const auto grid = n.input(), high = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);
        hundredB = drawBypass (n, cathode, 100.0e-6);
        twoB = drawBypass (n, cathode, 2.2e-6);
        const auto after = n.node(), top = n.node(), dull = n.node(), bus = n.node();
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, top, 220.0e3);                           // R65
        n.capacitor (top, dull, 1.0e-9);                            // C105
        dullB = n.resistor (dull, n.ground, open);                  // R185, R186
        masterTopB = n.resistor (top, bus, 500.0e3);
        masterBottomB = n.resistor (bus, n.ground, 500.0e3);
        drawQ1 (n, bus);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = lastA.net;
        const auto grid = n.input(), high = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 120.0e3, 1.0e3);     // R138, R137
        n.capacitor (cathode, n.ground, 15.0e-6);                   // C89
        const auto after = n.node(), bus = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C108
        n.resistor (after, bus, 22.0e3);                            // R140
        lowA = n.resistor (bus, n.ground, 8.2e3);                   // R189, and R199 in Tweed
        n.capacitor (bus, n.ground, 250.0e-12);                     // C112
        drawQ1 (n, bus);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = lastC.net;
        const auto grid = n.input(), high = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 120.0e3, 1.0e3);     // R63, R62
        bypassC = n.capacitor (cathode, n.ground, 15.0e-6);         // C42, or C104 and C106, RYM7
        const auto bus = n.node();
        n.capacitor (plate, bus, 0.047e-6);                         // C43
        masterC = n.resistor (bus, n.ground, 50.0e3);
        drawQ1 (n, bus);
        n.output (cathode);
        n.output (plate);
    }
}

/** Q1 passes the signal on, Q2 to Q4 are an amplifier. The sliders, or fixed resistors instead of them, put resonant circuits at its
    input or into its feedback. */
void BancoVCircuit::drawEqualizer()
{
    {
        auto& n = equalizer.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), result = n.node(), shared = n.node();
        n.resistor (in, plus, 3.3e3);                               // R73
        n.resistor (result, minus, 3.3e3);                          // R75
        n.idealOpAmp (plus, minus, result);
        bridge = n.resistor (minus, plus, open);

        struct Band { double henries, farads; };
        constexpr std::array<Band, 5> bands { { { 1.0, 3.3e-6 }, { 0.39, 0.47e-6 }, { 0.22, 0.22e-6 }, { 0.068, 0.15e-6 }, { 0.033, 0.033e-6 } } };
        for (size_t i = 0; i < bands.size(); ++i)
        {
            const auto wiper = n.node(), a = n.node(), b = n.node();
            up[i] = n.resistor (minus, wiper, 25.0e3);
            down[i] = n.resistor (wiper, plus, 25.0e3);
            series[i] = n.resistor (wiper, a, 1.0e3);
            n.inductor (a, b, bands[i].henries);
            n.capacitor (b, shared, bands[i].farads);
        }

        common = n.resistor (shared, n.ground, 1.0e6);
        n.output (result);
    }

    for (auto& section : entry)
    {
        auto& n = section.net;
        const auto in = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto after = n.node(), before = n.node(), nextGrid = n.node();
        couplingFarads = n.capacitor (in, after, 10.0e-6);          // C49 or C99, RYM7
        couplingLoad = n.resistor (after, n.ground, 10.0e3);        // R77 or R209
        n.resistor (after, before, 22.0e3);                         // R209 on the page of the loop
        n.capacitor (before, nextGrid, 0.1e-6);                     // C56
        n.resistor (nextGrid, tail, 100.0e3);                       // R99
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v7);
        n.output (nextGrid);
    }
}

void BancoVCircuit::drawPower()
{
    // One power tube with 2.2 kilohms at each side puts 10 pF there, and 0.6 pF from there to the anode. The other one is behind 150 kilohms.
    for (auto& tubes : inverter)
    {
        tubes.draw ({ 82.0e3, 91.0e3, 470.0, 22.0e3, 150.0e3, open, 0.0, 0.1e-6, 0.1e-6, 220.0e3, 2.2e3, 8.5e-12, -51.0, fromSpeaker, 100.0e3 });
        auto& n = tubes.section.net;
        const auto low = n.node(), a = n.node(), b = n.node(), c = n.node(), d = n.node();
        n.resistor (tubes.foot, low, 3.3e3);                     // R103
        n.capacitor (tubes.foot, low, 0.047e-6);                 // C57
        n.resistor (low, n.ground, 1.5e3);                          // R104
        feedFarads = n.capacitor (tubes.winding, a, 0.1e-6);     // C60
        presence = n.resistor (a, b, 125.0e3);
        n.capacitor (b, c, 1.0e-9);                                 // C63
        notExtreme = n.resistor (b, c, closed);                     // RYM9F
        n.resistor (c, d, 3.3e3);                                   // R106
        n.capacitor (c, d, 500.0e-12);                              // C111
        n.resistor (d, tubes.foot, 56.0e3);                      // R103
        n.capacitor (d, tubes.foot, 5.0e-9);                     // C59
        acrossPlates = n.capacitor (tubes.plateA, tubes.plateB, 250.0e-12);       // C110 or C115, RYC3G
        fromUpper = n.capacitor (tubes.plateA, n.ground, 46.0e-12);                  // C115 and C100 in a row
        fromLower = n.capacitor (tubes.plateB, n.ground, none);                      // C100
        n.resistor (tubes.upperSide, n.ground, 2.35e6);          // R171, R170
        n.resistor (tubes.lowerSide, n.ground, 2.35e6);          // R167, R168
    }

    {
        auto& n = outer.net;
        for (int side = 0; side < 2; ++side)
        {
            const auto in = n.input(), grid = n.node();
            n.resistor (in, grid, 150.0e3);
            n.resistor (grid, n.ground, 2.2e6);
            n.capacitor (grid, n.ground, 17.0e-12);
            n.port (grid, n.ground);
            n.output (grid);
        }
    }

    output.draw (transformer, builtWith, 1.0e3 * 470.0 / 1470.0);
}

BancoVCircuit::Path BancoVCircuit::pathOf (const Controls& c)
{
    const auto& k = c.channels[(size_t) c.channel];
    return { 3 * c.channel + k.mode, k.voice, k.half, k.equalizer, k.preset, c.triode && c.channel == 2 };
}

/** The knobs of all channels, and everything that the relays of the channel that is on do. */
void BancoVCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    const auto set = [&] (auto& section, const Stack& s, double treble, const Channel& k)
    {
        pot (section, s.trebleTop, s.trebleBottom, treble, audioTaper (k.treble));
        section.setOhms (s.bass, 250.0e3 * audioTaper (k.bass));
        section.setOhms (s.middle, 10.0e3 * audioTaper (k.middle));
    };

    const auto tubeAt = [] (auto& section, int farads, const NextGrid& next)
    {
        std::get<1> (section.devices) = next.device (TriodeType::ecc83());
        section.setFarads (farads, next.capacitance (gridToPlate) + gridToCathode);
    };

    const auto on = [] (bool state) { return state ? closed : open; };
    const auto leak = isFindingRest ? leakAtStart : leakLater;
    const auto fet = [leak] (bool state) { return state ? lit : leak; };
    const auto mode = path.mode, channel = path.channel();
    const auto& [a, b, l] = c.channels;                             // l: channel 3, the lead
    const auto isBig = mode == fat || mode == tweed || mode == markOne;         // which modes have which capacitor is not on the drawings
    v3a = mode == twoC ? bare : whole;

    if (channel == 0)
    {
        set (firstA, stackA, 250.0e3, a);
        pot (firstA, gainTopA, gainBottomA, 1.0e6, audioTaper (a.gain));
        firstA.setOhms (fatA, fet (isBig));
        firstA.setOhms (seriesA, mode == tweed ? closed : 100.0e3);
        firstA.setOhms (loadA, mode == tweed ? open : 475.0e3);
        lastA.setOhms (lowA, mode == tweed ? 8.2e3 / 1.82 : 8.2e3);
    }
    else if (channel == 1)
    {
        const auto which = path.rest() - 1;
        auto& first = firstB[which];
        auto& second = tone[which];
        auto& last = masterB[which];
        v2a = mode == crunch ? partly : whole;
        first.setOhms (plateB, mode == edge ? 147.0e3 : 100.0e3);
        first.setOhms (cathodeB, mode == crunch ? 3.0e3 : 1.5e3);
        first.setOhms (fatB, fet (isBig));
        first.setOhms (brightB, on (mode == edge));
        pot (first, gainTopB, gainBottomB, 1.0e6, audioTaper (b.gain));
        tubeAt (first, afterGainFarads, v2a);

        set (second, stackB, 250.0e3, b);
        second.setOhms (bypassB, mode == edge ? closed : 1.5e3);
        second.setOhms (bigBypassB, mode == markOne ? closed : leak);
        second.setOhms (beforeB, mode == edge ? 475.0e3 : closed);
        second.setOhms (thickB, mode != markOne || path.voice ? closed : 10.0e6);
        second.setOhms (scoopB, mode == markOne ? 250.0e3 : 100.0e3);
        second.setFarads (bassFarads, mode == edge ? 0.047e-6 : 0.1e-6);
        second.setOhms (overB, mode == markOne ? 15.0e3 : closed);
        second.setOhms (underB, mode == edge ? 15.0e3 : closed);
        second.setOhms (dampB, mode == markOne ? closed : 33.0e3);
        second.setOhms (upperTap, on (mode != crunch));
        second.setOhms (lowerTap, on (mode == crunch));

        last.setOhms (hundredB, fet (isBig));
        last.setOhms (twoB, fet (! isBig));
        last.setOhms (dullB, mode == edge ? 330.0e3 : mode == markOne ? 150.0e3 * 330.0 / 480.0 : open);
        pot (last, masterTopB, masterBottomB, 1.0e6, audioTaper (b.master));
    }
    else
    {
        set (firstC, stackC, 200.0e3, l);
        pot (split, gainTopC, gainBottomC, 1.0e6, audioTaper (l.gain));
        v4b = path.voice ? coldWhole : coldBare;
        tubeAt (drive, driveFarads, v4b);
        drive.setFarads (dampFarads, 120.0e-12 * (1.0 - v4b.follow));
        boost.setOhms (brightC, fet (path.voice));
        tubeAt (boost, boostFarads, v3a);
        lastC.setFarads (bypassC, mode == twoC ? 4.4e-6 : 15.0e-6);
        lastC.setOhms (masterC, 100.0e3 * audioTaper (l.master));
    }

    if (channel < 2)
    {
        auto& section = rhythm[path.rest()];
        section.setOhms (bigBypass, mode != edge ? closed : leak);
        section.setOhms (pastOhms, mode == clean ? 3.3e6 : 2.2e6);
        section.setOhms (padOhms, mode == clean ? open : 680.0e3);
        section.setOhms (fromTweed, on (mode == tweed));
        section.setOhms (fromOthers, on (mode != tweed));
        section.setOhms (wetOhms, 475.0e3 + springs.sourceOhms (c.channels[(size_t) channel].reverb));
        tubeAt (section, rhythmFarads, v3a);
    }

    if (channel != 1)
    {
        const auto isLead = channel == 2;
        auto& section = third[isLead ? 1 : 0];
        section.setOhms (hundred, fet (isBig));
        section.setOhms (two, fet (! isBig && mode != twoC));
        section.setOhms (sideOhms, isLead ? 47.0e3 * 1206.0 / 1253.0 : open);
        section.setOhms (bold, ! isLead && path.voice ? 75.0e3 : 150.0e3);
        section.setOhms (dropOhms, isLead ? 4.7e3 : open);
        section.setOhms (leadWetOhms, isLead ? leadSprings.sourceOhms (l.reverb) : open);
        section.setOhms (stopper, isLead && mode != markFour ? 3.3e3 : closed);
        const auto rheostat = juce::jmax (1.0, 100.0e3 * audioTaper (a.master));
        section.setOhms (masterOhms, isLead ? 47.0e3 : rheostat * 47.0e3 / (rheostat + 47.0e3));
        section.setFarads (thirdFarads, isLead ? 120.0e-12 : none);
    }

    // The equalizer
    const auto& k = c.channels[(size_t) channel];
    constexpr std::array<double, 5> sliderSeries { 470.0, 470.0, 1.0e3, 1.0e3, 1.0e3 };
    constexpr std::array<std::pair<double, double>, 5> fixed { { { 41.0e3, 1.0e3 }, { open, open }, { 1.2e3, 56.0e3 }, { 38.727e3, 1.0e3 }, { 32.431e3, 6.8e3 } } };
    for (size_t i = 0; i < up.size(); ++i)
    {
        if (path.preset)
        {
            equalizer.setOhms (down[i], fixed[i].first);            // R89 to R96
            equalizer.setOhms (up[i], fixed[i].second);             // R83 to R86
        }
        else
            pot (equalizer, up[i], down[i], 50.0e3, sTaper (c.sliders[i], 0.2));

        equalizer.setOhms (series[i], path.preset ? closed : sliderSeries[i]);
    }

    equalizer.setOhms (bridge, path.preset ? 37.173e3 : open);
    equalizer.setOhms (common, ! path.equalizer ? 1.0e6 : path.preset ? 3.0 * lit + 10.0e3 * (1.0 - k.depth) : 2.0 * lit);
    auto& toV7 = entry[path.rest()];
    toV7.setFarads (couplingFarads, mode == twoC ? 0.22e-6 : 10.0e-6);
    toV7.setOhms (couplingLoad, mode == twoC ? 100.0e3 : 10.0e3);
    lowest = mode == twoC ? lowestOutFree : lowestOut;

    // The power amp. At 45 watts the inner pair of tubes loses the way to ground at its cathodes.
    auto& power = inverter[path.rest()].section;
    power.setOhms (presence, 250.0e3 * audioTaper (k.presence) + (channel == 1 ? 2.7e3 : 1.0));
    const auto strong = juce::jlimit (0.0, 1.0, (0.5 - k.presence) / 0.3);
    const auto between = [&] (double weak, double damped) { return weak + (damped - weak) * strong; };
    prediction = { { between (fromSpeaker.gain, withLittlePresence.gain) }, between (fromSpeaker.memory, withLittlePresence.memory) };
    power.setFollow (0, prediction.gain);
    power.setFollow (1, -prediction.gain);
    power.setOhms (notExtreme, on (mode != extreme));
    power.setFarads (feedFarads, mode == markFour ? 0.1015e-6 : 0.1e-6);
    power.setFarads (acrossPlates, channel == 2 ? 75.0e-12 : 250.0e-12);
    power.setFarads (fromUpper, channel == 2 ? none : 46.0e-12);
    power.setFarads (fromLower, channel == 2 ? 120.0e-12 : none);
    const auto inner = path.half ? 0.0 : 1.0;
    std::get<2> (power.devices).count = std::get<3> (power.devices).count = inner;
    std::get<0> (output.section.devices).count = std::get<1> (output.section.devices).count = inner;
    std::get<0> (output.section.devices).triode = std::get<1> (output.section.devices).triode = path.triode;
    output.setScreenOhms (path.half ? 1.0e3 : path.triode ? 470.0 : 1.0e3 * 470.0 / 1470.0);

    supplies[path.rest()].setOhms (late, channel == 2 ? 5.6e3 * 4.7 / 10.3 : 5.6e3);       // R149 and R215, RYC3G
    supplies[path.rest()].setOhms (early, channel == 1 ? 10.3e3 : 1.0e3);                  // R132 and R130, or R131, RYC2A

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void BancoVCircuit::setControls (const Controls& c)
{
    wanted = c;                                     // another channel, mode or switch waits until the sound is gone
    auto seenNow = c;
    seenNow.channel = path.channel();
    change (seenNow);
    forAll ([] (auto& section) { section.refresh(); });
    springs.setKnob (c.channels[path.channel() == 1 ? 1 : 0].reverb);
    leadSprings.setKnob (c.channels[2].reverb);
}

/** The relays switch. What was in the parts before them does not matter any more, because nothing is heard for a moment. */
void BancoVCircuit::changePath()
{
    const auto isNew = pathOf (wanted).mode != path.mode;
    path = pathOf (wanted);
    change (wanted);
    forAll ([] (auto& section) { section.refresh(); });

    if (isNew)
        startAnew (wanted);
}

/** The channel that is on starts from its rest. The power tubes and the speaker go on. */
void BancoVCircuit::startAnew (const Controls& c)
{
    const auto channel = path.channel();
    const auto rest = path.rest();
    const auto anew = [] (auto&... section) { (section.reset(), ...); };
    if (channel == 0)
        anew (firstA, rhythm[0], third[0], lastA, springs);
    else if (channel == 1)
        anew (firstB[rest - 1], tone[rest - 1], rhythm[rest], masterB[rest - 1], springs);
    else
        anew (firstC, split, drive, boost, third[1], lastC, leadSprings);

    anew (entry[rest], inverter[rest].section, supplies[rest]);
    springs.setKnob (c.channels[channel == 1 ? 1 : 0].reverb);
    leadSprings.setKnob (c.channels[2].reverb);
    const auto speakerNow = now.speaker;
    const auto feedbackNow = now.feedback;
    now = resting[rest];
    now.speaker = speakerNow;
    now.feedback = feedbackNow;
}

Supply<4>::Volts BancoVCircuit::getDraws() const
{
    const auto channel = path.channel();
    auto c = inverter[path.rest()].current() + Pair (idleLate[(size_t) channel]), e = Pair (idleEarly[(size_t) channel]);
    const auto& reverb = channel == 2 ? leadSprings : springs;

    if (channel == 0)
    {
        c = c + third[channel == 2 ? 1 : 0].portCurrent (1);
        e = e + firstA.portCurrent (1) + rhythm[path.rest()].portCurrent (1) + lastA.portCurrent (1);
    }
    else if (channel == 1)
    {
        c = c + masterB[path.rest() - 1].portCurrent (1);
        e = e + firstB[path.rest() - 1].portCurrent (1) + tone[path.rest() - 1].portCurrent (1) + rhythm[path.rest()].portCurrent (1);
    }
    else
    {
        c = c + drive.portCurrent (1) + boost.portCurrent (1) + third[channel == 2 ? 1 : 0].portCurrent (1) + lastC.portCurrent (1);
        e = e + firstC.portCurrent (1) + split.portCurrent (1);
    }

    return { output.anodeCurrent() + supplies[path.rest()].volts[anodes] * Pair (1.0 / 440.0e3), output.screenCurrent() + reverb.driverCurrent() + Pair (loopAmperes),
             c + reverb.recoveryCurrent(), e };
}

void BancoVCircuit::setTolerance (double signal, double power)
{
    const auto set = [] (double volts, auto&... section) { ((section.tolerance = volts), ...); };
    forAll ([&] (auto& section) { section.tolerance = signal; });
    set (0.25 * signal, firstA, firstB[0], firstB[1], firstB[2], firstC);        // their signals are the smallest
    output.section.tolerance = power;
}

void BancoVCircuit::prepare (double rate, const Controls& c)
{
    levelStep = 1.0 / (0.005 * rate);
    setTolerance (1.0e-9, 1.0e-9);
    equalizer.prepare (rate, { Pair (0.0) });

    isFindingRest = true;

    // The one that is on comes last, because the power tubes and the reverb belong to all.
    const auto isOn = pathOf (c).rest();
    for (const size_t more : { 1, 2, 3, 4, 0 })
    {
        const auto rest = (isOn + more) % resting.size();
        auto one = c;
        one.channel = rest == 0 ? 0 : rest == 4 ? 2 : 1;
        if (one.channel == 1)
            one.channels[1].mode = (int) rest - 1;

        path = pathOf (one);
        change (one);
        findRest (rate, one);
    }

    isFindingRest = false;
    setTolerance (2.0e-3, 5.0e-2);
    reset (c);
}

/** Every part of the amp rests at a voltage that depends on the others. A few rounds find them all. */
void BancoVCircuit::findRest (double rate, const Controls& c)
{
    const auto channel = (size_t) path.channel();
    const auto rest = path.rest();
    const auto zero = Pair (0.0);
    const Tube usual { Pair (1.7), Pair (250.0), zero };
    Tube t1b = usual, t2a = usual, t3a = usual, t5a = usual, t4b = usual, last = usual, t7 { Pair (74.0), Pair (270.0), Pair (72.0) };
    auto tail = Pair (72.0);
    Supply<4>::Volts draws { Pair (0.16), Pair (0.012), Pair (9.0e-3), Pair (5.0e-3) };
    auto& supply = supplies[rest];
    auto& tubes = inverter[rest];
    supply.prepare (rate);
    supply.setIdle (path.half ? halfVolts : fullVolts);
    supply.settle (draws);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto s1b = seen (v1b, t1b), s3a = seen (v3a, t3a);
        const auto isTimeForReverb = round % 6 == 0;                // slow, and its tubes need little of the supply

        if (channel == 0)
            t1b.grid = firstA.prepare (rate, { zero, v[early], s1b.cathode, s1b.plate })[0];
        else if (channel == 1)
        {
            const auto s2a = seen (v2a, t2a);
            t2a.grid = firstB[rest - 1].prepare (rate, { zero, v[early], s2a.cathode, s2a.plate })[0];
            const auto after2a = tone[rest - 1].prepare (rate, { t2a.grid, v[early], s1b.cathode, s1b.plate });
            t2a = { after2a[1], after2a[2], t2a.grid };
            t1b.grid = after2a[0];
        }
        else
            t1b.grid = firstC.prepare (rate, { zero, v[early], s1b.cathode, s1b.plate })[0];

        if (channel < 2)
        {
            const auto after1b = rhythm[rest].prepare (rate, { t1b.grid, v[early], s3a.cathode, s3a.plate, zero });
            t1b = { after1b[1], after1b[2], t1b.grid };
            t3a.grid = after1b[0];
            if (isTimeForReverb)
                springs.prepare (rate, after1b[3], v[screens], v[late], c.channels[channel].reverb);
        }
        else
        {
            const auto s5a = seen (v5a, t5a), s4b = seen (v4b, t4b);
            const auto after1b = split.prepare (rate, { t1b.grid, v[early], s5a.cathode, s5a.plate, t3a.grid });
            const auto after5a = drive.prepare (rate, { after1b[0], v[late], s4b.cathode, s4b.plate });
            const auto after4b = boost.prepare (rate, { after5a[0], v[late], s3a.cathode, s3a.plate, after1b[3] });
            t1b = { after1b[1], after1b[2], t1b.grid };
            t5a = { after5a[1], after5a[2], after1b[0] };
            t4b = { after4b[1], after4b[2], after5a[0] };
            t3a.grid = after4b[0];
        }

        if (channel == 1)
        {
            const auto after3a = masterB[rest - 1].prepare (rate, { t3a.grid, v[late] });
            t3a = { after3a[1], after3a[2], t3a.grid };
        }
        else
        {
            const auto sLast = seen (v6a, last);
            const auto after3a = third[channel / 2].prepare (rate, { t3a.grid, v[late], sLast.cathode, sLast.plate, zero });
            const auto after = channel == 0 ? lastA.prepare (rate, { after3a[0], v[early] }) : lastC.prepare (rate, { after3a[0], v[late] });
            t3a = { after3a[1], after3a[2], t3a.grid };
            last = { after[1], after[2], after3a[0] };
            if (channel == 2 && isTimeForReverb)
                leadSprings.prepare (rate, after3a[3], v[screens], v[late], c.channels[2].reverb);
        }

        const auto s7 = seen (v7, t7);
        const auto before7 = entry[rest].prepare (rate, { zero, s7.cathode, s7.plate, tail })[0];
        t7.grid = tubes.findGrid (rate, { t7.grid, v[late], zero, zero }, tail - before7);
        const auto after7 = tubes.section.prepare (rate, { t7.grid, v[late], zero, zero });
        const auto grids = outer.prepare (rate, { after7[tubes.upper], after7[tubes.lower] });
        std::get<0> (output.section.devices).outer.grid = grids[0];
        std::get<1> (output.section.devices).outer.grid = grids[1];
        output.prepare (rate, after7[tubes.upper], after7[tubes.lower], v[anodes], v[screens]);
        t7 = { after7[tubes.cathode], after7[tubes.plate], t7.grid };
        tail = after7[tubes.tail];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    resting[rest] = { t1b, t2a, t3a, t5a, t4b, last, t7, tail, channel == 2 ? t3a.grid : zero, zero, zero, {} };
}

void BancoVCircuit::reset (const Controls& c)
{
    wanted = c;
    path = pathOf (c);
    level = 1.0;
    change (c);
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    startAnew (c);
    now = resting[path.rest()];
}

Pair BancoVCircuit::process (Pair in)
{
    if (! (pathOf (wanted) == path))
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

    const auto channel = path.channel();
    auto& supply = supplies[path.rest()];
    auto& tubes = inverter[path.rest()];
    const auto& v = supply.volts;
    const auto s1b = seen (v1b, now.v1b), s3a = seen (v3a, now.v3a);
    Pair base;

    // Up to the grid of V1b
    if (channel == 0)
        now.v1b.grid = firstA.process ({ in, v[early], s1b.cathode, s1b.plate })[0];
    else if (channel == 1)
    {
        const auto s2a = seen (v2a, now.v2a);
        const auto g2a = firstB[path.rest() - 1].process ({ in, v[early], s2a.cathode, s2a.plate })[0];
        const auto after2a = tone[path.rest() - 1].process ({ g2a, v[early], s1b.cathode, s1b.plate });
        now.v2a = { after2a[1], after2a[2], g2a };
        now.v1b.grid = after2a[0];
    }
    else
        now.v1b.grid = firstC.process ({ in, v[early], s1b.cathode, s1b.plate })[0];

    // Up to the grid of V3a
    if (channel < 2)
    {
        const auto after1b = rhythm[path.rest()].process ({ now.v1b.grid, v[early], s3a.cathode, s3a.plate, now.wet });
        now.v1b = { after1b[1], after1b[2], now.v1b.grid };
        now.v3a.grid = after1b[0];
        now.wet = springs.process (after1b[3], v[screens], v[late]);
    }
    else
    {
        const auto s5a = seen (v5a, now.v5a), s4b = seen (v4b, now.v4b);
        const auto after1b = split.process ({ now.v1b.grid, v[early], s5a.cathode, s5a.plate, now.joined });
        const auto after5a = drive.process ({ after1b[0], v[late], s4b.cathode, s4b.plate });
        const auto after4b = boost.process ({ after5a[0], v[late], s3a.cathode, s3a.plate, after1b[3] });
        now.v1b = { after1b[1], after1b[2], now.v1b.grid };
        now.v5a = { after5a[1], after5a[2], after1b[0] };
        now.v4b = { after4b[1], after4b[2], after5a[0] };
        now.v3a.grid = now.joined = after4b[0];
    }

    // Up to the base of Q1
    if (channel == 1)
    {
        const auto after3a = masterB[path.rest() - 1].process ({ now.v3a.grid, v[late] });
        now.v3a = { after3a[1], after3a[2], now.v3a.grid };
        base = after3a[0];
    }
    else
    {
        const auto sLast = seen (v6a, now.last);
        const auto after3a = third[channel == 2 ? 1 : 0].process ({ now.v3a.grid, v[late], sLast.cathode, sLast.plate, now.wet });
        const auto after = channel == 0 ? lastA.process ({ after3a[0], v[early] }) : lastC.process ({ after3a[0], v[late] });
        now.v3a = { after3a[1], after3a[2], now.v3a.grid };
        now.last = { after[1], after[2], after3a[0] };
        base = after[0];
        if (channel == 2)
            now.wet = leadSprings.process (after3a[3], v[screens], v[late]);
    }

    const auto mixed = equalizer.process ({ clip (base, lowestIn) * Pair (juce::jmax (0.0, level)) })[0];
    const auto s7 = seen (v7, now.v7);
    now.v7.grid = entry[path.rest()].process ({ clip (mixed, lowest), s7.cathode, s7.plate, now.tail })[0];
    const auto after7 = tubes.section.process ({ now.v7.grid, v[late], now.feedback, Pair (0.0) });
    const auto grids = outer.process ({ after7[tubes.upper], after7[tubes.lower] });
    std::get<0> (output.section.devices).outer.grid = grids[0];
    std::get<1> (output.section.devices).outer.grid = grids[1];
    output.process (after7[tubes.upper], after7[tubes.lower], v[anodes], v[screens]);

    now.v7 = { after7[tubes.cathode], after7[tubes.plate], now.v7.grid };
    now.tail = after7[tubes.tail];
    now.feedback = prediction.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after7[tubes.upper], after7[tubes.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BancoVCircuit::Rest BancoVCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supplies[path.rest()].volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / (path.half ? 2.0 : 4.0);
    return r;
}
}
