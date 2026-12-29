#include "BancoIVCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, open = 1.0e9;
constexpr double lit = 250.0, dark = 50.0e6;                        // the light resistor of an optocoupler

/** Of a switch that is off, so that its capacitor is charged when it goes on. No current flows there at rest, so the first finds the same rest sooner. */
constexpr double leakAtStart = 30.0e3, leakLater = 30.0e6;
constexpr double fullVolts = 447.5;                                 // at the anodes, as in Mesa's Mark V
constexpr double idleLate = 1.93e-3;                                // amperes of V3 in the rhythm modes, where it is not heard

constexpr NextGrid v1b { 0.0, 70.0 }, v3a { 0.0, 65.0 }, v2b { 0.0, 50.0 }, v5 { 0.5, 25.0 };
constexpr NextGrid whole { 0.0, 50.0 }, bare { 0.7, 25.0 }, coldBare { 0.5, 30.0 }, coldWhole { 0.0, 45.0 };       // with a capacitor at the cathode, and without

/** The first is exact. With little Presence there is so much feedback that it whistles after a loud note, and the second does not. */
constexpr StrongFeedback fromSpeaker { { -0.2 }, 0.3 }, withLittlePresence { { -0.85 }, 1.2 };

/** Ohms in front of the screens of one side. The outer tube has 2.7 kilohms behind the 470 ohms of the inner one, and here both share a screen. */
constexpr double bothScreens = 470.0 + 2.7e3 / 4.0;

/** What the transistors of the equalizer can put out around their resting voltage, between ground and a supply of -30 volts. */
constexpr double lowestIn = -10.3, highestIn = 18.0, lowestOut = -10.9, highestOut = 17.0;
constexpr double baseRoom = -10.5;                                  // volts from the base of Q1 to that supply
constexpr DiodePair::Type baseDiode { 1.0e-14, 1.0 };

/** 2000 ohms, as for Mesa's other transformers for four 6L6GC. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.37e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

Pair clip (Pair volts, double low, double high)     { return max (min (volts, Pair (high)), Pair (low)); }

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
int drawBypass (Netlist& n, int cathode, double farads, double ohms)
{
    const auto below = n.node();
    n.capacitor (cathode, below, farads);
    return n.resistor (below, n.ground, ohms);
}

/** Ends a section in front of the grid of the next tube. Returns the capacitance, for tubes that change. */
int drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    const auto farads = n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    return farads;
}
}

BancoIVCircuit::BancoIVCircuit()
    : first (Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      rhythm (Triode (TriodeType::ecc83()), whole.device (TriodeType::ecc83())),
      split (Triode (TriodeType::ecc83()), v3a.device (TriodeType::ecc83())),
      drive (Triode (TriodeType::ecc83()), coldWhole.device (TriodeType::ecc83())),
      boost (Triode (TriodeType::ecc83()), whole.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      last (Triode (TriodeType::ecc83()), Diode (baseDiode)),
      entry (v5.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 1.0),
      outer (PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }, PentodeGrids { &PentodeType::tube6L6GC(), 1.0 }),
      output (PentodeType::tube6L6GC(), 2.0),
      springs ({ &TriodeType::ecc81(), 470.0e3, 1.0e-6, 220.0e3, 820.0, 2.0e-9, 150.0e3, 330.0, 15.0e-6, 5.0e-9, 1.0, 100.0e3, true, 1.0e12, 0.47e-6, 22.0e3,
                 SpringTank::large, &TriodeType::ecc81() }),
      supply ({ { { 100.0, 0.0, 110.0e-6 },             // mains transformer
                  { 230.0, 5.0, 30.0e-6 },              // choke
                  { 4.7e3, 0.0, 30.0e-6 },
                  { 3.3e3, 0.0, 30.0e-6 } } }, fullVolts)
{
    drawFirst();
    drawLead();
    drawLast();
    drawPower();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

/** V1a and V1b. */
void BancoIVCircuit::drawFirst()
{
    {
        auto& n = first.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 150.0e3, 1.5e3);     // R201, R251
        n.capacitor (cathode, n.ground, 0.47e-6);                   // C321
        shiftA = drawBypass (n, cathode, 2.2e-6, 22.0e3);           // C331, R222, LDR7
        const auto nextGrid = n.node();

        // Both sets hang on the plate all the time. Returns the top, the wiper and the bottom of Treble.
        const auto drawControls = [&] (Stack& s, int& fatSwitch)
        {
            const auto shifted = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node();
            n.capacitor (plate, shifted, 750.0e-12);                // C31 or C32
            n.capacitor (plate, top, 250.0e-12);                    // C11 or C12
            fatSwitch = n.resistor (shifted, top, 10.0e6);          // R361 or R362, LDR1 or LDR3
            n.resistor (plate, slope, 100.0e3);                     // R211 or R212
            n.capacitor (slope, bottom, 0.1e-6);                    // C242 or C241
            n.capacitor (slope, middle, 0.047e-6);                  // C232 or C231
            s = { n.resistor (top, wiper, 125.0e3), n.resistor (wiper, bottom, 125.0e3), n.resistor (bottom, middle, 125.0e3), n.resistor (middle, n.ground, 5.0e3) };
            return std::array { top, wiper, bottom };
        };

        const auto lead = drawControls (leadStack, leadFat);
        const auto leadGain = n.node();
        leadGainTop = n.resistor (lead[1], leadGain, 500.0e3);
        leadGainBottom = n.resistor (leadGain, n.ground, 500.0e3);
        toV1b[leadMode] = n.resistor (leadGain, nextGrid, dark);    // LDR4

        const auto both = drawControls (stack, fat);
        const auto gain1 = n.node(), before = n.node();
        gain1Top = n.resistor (both[1], gain1, 500.0e3);
        gain1Bottom = n.resistor (gain1, n.ground, 500.0e3);
        n.resistor (gain1, n.ground, 470.0e3);                      // R264
        bright = n.resistor (both[1], before, open);
        n.capacitor (before, gain1, 120.0e-12);
        toV1b[rhythmOne] = n.resistor (gain1, nextGrid, dark);      // LDR5

        // The second mode has its own Treble at the same parts.
        const auto top2 = n.node(), wiper2 = n.node(), bottom2 = n.node(), gain2 = n.node();
        isTwo = n.resistor (both[0], top2, dark);                   // LDR2
        treble2Top = n.resistor (top2, wiper2, 125.0e3);
        treble2Bottom = n.resistor (wiper2, bottom2, 125.0e3);
        n.resistor (bottom2, both[2], 68.0e3);
        gain2Top = n.resistor (wiper2, gain2, 500.0e3);
        gain2Bottom = n.resistor (gain2, n.ground, 500.0e3);
        toV1b[rhythmTwo] = n.resistor (gain2, nextGrid, dark);      // LDR9

        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1b);
        n.output (nextGrid);
    }

    {
        auto& n = rhythm.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);     // R213, R252
        n.capacitor (cathode, n.ground, 15.0e-6);                   // C343
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C233
        n.resistor (after, n.ground, 100.0e3);                      // R214
        past = n.resistor (after, nextGrid, 3.3e6);                 // R102, RY2
        n.capacitor (after, nextGrid, 20.0e-12);                    // C2
        n.capacitor (nextGrid, n.ground, 47.0e-12);                 // C1
        pad = n.resistor (nextGrid, n.ground, 680.0e3);             // R362, RY2, and LDR10
        rhythmFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, whole);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }
}

/** V1b, V3a and V3b of the lead mode. */
void BancoIVCircuit::drawLead()
{
    {
        auto& n = split.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), joined = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);
        n.capacitor (cathode, n.ground, 15.0e-6);
        const auto after = n.node(), top = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, n.ground, 100.0e3);
        n.resistor (after, joined, 3.3e6);                          // R102, past the two tubes
        n.capacitor (after, joined, 20.0e-12);
        n.resistor (after, top, 680.0e3 + lit);                     // LDR8, R361
        driveTop = n.resistor (top, nextGrid, 500.0e3);
        driveBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        n.resistor (nextGrid, n.ground, 470.0e3);                   // R261
        n.capacitor (nextGrid, nextCathode, 120.0e-12);             // C3
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v3a);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (after);
    }

    {
        auto& n = drive.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 82.0e3, 1.5e3);      // R282, R255
        n.capacitor (cathode, n.ground, 2.2e-6);                    // C333
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.02e-6);                        // C222
        n.resistor (after, nextGrid, 270.0e3);                      // R275
        n.resistor (nextGrid, n.ground, 68.0e3);                    // R105
        n.capacitor (nextGrid, n.ground, 1.0e-9);                   // C4
        driveFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, coldWhole);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = boost.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), before = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 270.0e3, 3.3e3);     // R276, R234
        n.capacitor (high, plate, 500.0e-12);                       // C23
        leadBright = drawBypass (n, cathode, 0.22e-6, 22.0e3);      // C311, R225
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C236
        n.resistor (after, nextGrid, 220.0e3);                      // R323. LDR10 behind it is lit
        n.capacitor (after, nextGrid, 250.0e-12);                   // C14
        n.resistor (before, nextGrid, 3.3e6);                       // R102
        n.capacitor (before, nextGrid, 20.0e-12);                   // C2
        n.resistor (nextGrid, n.ground, 680.0e3 / 7.8);             // R216, R362
        n.capacitor (nextGrid, n.ground, 547.0e-12);                // C21, C1
        boostFarads = drawNextGrid (n, nextGrid, nextCathode, nextPlate, whole);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }
}

/** From V2a to V5. */
void BancoIVCircuit::drawLast()
{
    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), wet = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 100.0e3, 1.5e3);     // R215, R253
        shiftB = drawBypass (n, cathode, 15.0e-6, 22.0e3);          // C344, R223, RY2
        midGain = drawBypass (n, cathode, 2.2e-6, leakAtStart);     // C332, RY1
        const auto after = n.node(), side = n.node(), drop = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C234
        n.resistor (after, side, 47.0e3);                           // R372
        n.resistor (side, n.ground, 690.0e3);                       // the way to V4a
        master = n.resistor (side, n.ground, open);                 // Masters of the second and the lead mode
        n.resistor (side, drop, 150.0e3);                           // R203
        master1 = n.resistor (drop, n.ground, 50.0e3);              // Master of the first mode, or R241
        n.resistor (drop, nextGrid, 3.3e3);                         // R233
        n.resistor (nextGrid, n.ground, 47.0e3);                    // R371
        wetOhms = n.resistor (wet, nextGrid, 100.0e3);              // Reverb
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2b);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (side);
    }

    {
        // V2b, and the way into Q1, whose base cannot go below its supply
        auto& n = last.net;
        const auto grid = n.input(), high = n.input();
        const auto [cathode, plate] = drawTube (n, grid, high, 120.0e3, 1.0e3);     // R103, R311
        n.capacitor (cathode, n.ground, 15.0e-6);                   // C345
        const auto after = n.node(), bus = n.node(), base = n.node();
        n.capacitor (plate, after, 0.047e-6);                       // C235
        n.resistor (after, bus, 22.0e3);                            // R224
        level = n.resistor (bus, n.ground, 125.0e3);
        n.capacitor (bus, base, 0.01e-6);                           // C51
        n.resistor (base, n.ground, 470.0e3 / 1.47);                // R263, R392
        n.port (n.supply (baseRoom), base);
        n.output (base);
        n.output (cathode);
        n.output (plate);
    }

    {
        // Q1 passes the signal on, Q2 to Q4 are an amplifier. The sliders put resonant circuits at its input or into its feedback.
        auto& n = equalizer.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), result = n.node(), shared = n.node();
        n.resistor (in, plus, 3.3e3);                               // R235
        n.resistor (result, minus, 3.3e3);                          // R238
        n.idealOpAmp (plus, minus, result);

        struct Band { double ohms, henries, farads; };
        constexpr std::array<Band, 5> bands { { { 470.0, 1.0, 3.3e-6 }, { 470.0, 0.39, 0.47e-6 }, { 470.0, 0.22, 0.22e-6 }, { 1.0e3, 0.068, 0.15e-6 }, { 1.0e3, 0.033, 0.033e-6 } } };
        for (size_t i = 0; i < bands.size(); ++i)
        {
            const auto wiper = n.node(), a = n.node(), b = n.node();
            up[i] = n.resistor (minus, wiper, 25.0e3);
            down[i] = n.resistor (wiper, plus, 25.0e3);
            n.resistor (wiper, a, bands[i].ohms);
            n.inductor (a, b, bands[i].henries);
            n.capacitor (b, shared, bands[i].farads);
        }

        common = n.resistor (shared, n.ground, 47.0e3);             // R373, LDR16
        n.output (result);
    }

    {
        auto& n = entry.net;
        const auto in = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto after = n.node(), a = n.node(), b = n.node(), c = n.node(), before = n.node(), nextGrid = n.node();
        n.capacitor (in, after, 0.1e-6);                            // C411
        n.resistor (after, a, 10.0e3);                              // R100, and the filter of the recording output
        n.inductor (a, b, 0.22);                                    // L1
        n.resistor (b, n.ground, 1.0e3 / 1.1);                      // R242 and Rec Level
        n.capacitor (b, n.ground, 0.02e-6);                         // C221
        n.resistor (a, c, 1.0e3);                                   // R313
        n.capacitor (c, n.ground, 5.0e-9);                          // C212
        n.resistor (after, before, 22.0e3);                         // R227
        n.capacitor (before, nextGrid, 0.1e-6);                     // C52
        n.resistor (nextGrid, tail, 100.0e3);                       // R217
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v5);
        n.output (nextGrid);
    }
}

void BancoIVCircuit::drawPower()
{
    // One power tube with 2.2 kilohms at each side puts 10 pF there, and 0.6 pF from there to the anode. The other one is behind 220 kilohms.
    {
        inverter.draw ({ 82.0e3, 91.0e3, 470.0, 22.0e3, 150.0e3, open, 0.0, 0.1e-6, 0.1e-6, 220.0e3, 2.2e3, 8.5e-12, -51.0, fromSpeaker, 100.0e3 });
        auto& n = inverter.section.net;
        const auto low = n.node(), a = n.node(), b = n.node(), c = n.node(), d = n.node();
        n.resistor (inverter.foot, low, 3.3e3);                     // R231
        n.capacitor (inverter.foot, low, 0.047e-6);                 // C251
        n.resistor (low, n.ground, 1.5e3);                          // R254
        n.capacitor (inverter.winding, a, 0.1e-6);
        presence = n.resistor (a, b, 125.0e3);
        shiftFarads = n.capacitor (b, c, 1.0e-9);
        shiftOhms = n.resistor (b, c, closed);
        n.resistor (c, d, 3.3e3);                                   // R232
        n.capacitor (c, d, 500.0e-12);                              // C22
        n.resistor (d, inverter.foot, 56.0e3);                      // R104
        n.capacitor (d, inverter.foot, 5.0e-9);                     // C211
        n.capacitor (inverter.plateA, inverter.plateB, 250.0e-12);  // C13
        n.resistor (inverter.upperSide, n.ground, 2.42e6);
        n.resistor (inverter.lowerSide, n.ground, 2.42e6);
    }

    {
        auto& n = outer.net;
        for (int side = 0; side < 2; ++side)
        {
            const auto in = n.input(), grid = n.node();
            n.resistor (in, grid, 220.0e3);
            n.resistor (grid, n.ground, 2.2e6);
            n.capacitor (grid, n.ground, 17.0e-12);
            n.port (grid, n.ground);
            n.output (grid);
        }
    }

    output.draw (transformer, builtWith, bothScreens);
}

BancoIVCircuit::Path BancoIVCircuit::pathOf (const Controls& c)
{
    const auto isLead = c.mode == leadMode, isTwo = c.mode == rhythmTwo;
    return { c.mode, isLead ? c.leadFat : isTwo ? c.fat : c.bright, isLead ? c.leadShift : ! isTwo || c.shift, isLead && c.leadBright, c.midGain && (isLead || isTwo),
             c.equalizer, c.triode, c.half };
}

/** The knobs of all modes, and everything that the relays and optocouplers of the mode that is on do. */
void BancoIVCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    const auto tubeAt = [] (auto& section, int farads, const NextGrid& next)
    {
        std::get<1> (section.devices) = next.device (TriodeType::ecc83());
        section.setFarads (farads, next.capacitance (gridToPlate) + gridToCathode);
    };

    const auto mode = path.mode;
    const auto led = [] (bool state) { return state ? lit : dark; };
    const auto& [one, two, lead] = c.channels;

    pot (first, stack.trebleTop, stack.trebleBottom, 250.0e3, audioTaper (one.treble));
    pot (first, treble2Top, treble2Bottom, 250.0e3, audioTaper (two.treble));
    pot (first, leadStack.trebleTop, leadStack.trebleBottom, 250.0e3, audioTaper (lead.treble));
    pot (first, gain1Top, gain1Bottom, 1.0e6, audioTaper (one.gain));
    pot (first, gain2Top, gain2Bottom, 1.0e6, audioTaper (two.gain));
    pot (first, leadGainTop, leadGainBottom, 1.0e6, audioTaper (lead.gain));
    first.setOhms (stack.bass, 250.0e3 * audioTaper (c.bass));
    first.setOhms (stack.middle, 10.0e3 * audioTaper (c.middle) + (mode == leadMode ? dark : mode == rhythmTwo ? lit : closed));       // LDR6, RY1
    first.setOhms (leadStack.bass, 250.0e3 * audioTaper (c.leadBass));
    first.setOhms (leadStack.middle, 10.0e3 * audioTaper (c.leadMiddle));
    first.setOhms (shiftA, mode == rhythmTwo ? lit * 22.0e3 / (lit + 22.0e3) : 22.0e3);
    first.setOhms (bright, mode == rhythmOne && path.voice ? closed : open);
    first.setOhms (fat, mode == rhythmTwo && path.voice ? lit : 10.0e6);
    first.setOhms (leadFat, mode == leadMode && path.voice ? lit : 10.0e6);
    first.setOhms (isTwo, led (mode == rhythmTwo));
    for (size_t i = 0; i < toV1b.size(); ++i)
        first.setOhms (toV1b[i], led (mode == (int) i));

    pot (split, driveTop, driveBottom, 1.0e6, audioTaper (c.leadDrive));
    v3b = path.bright ? coldWhole : coldBare;
    tubeAt (drive, driveFarads, v3b);
    boost.setOhms (leadBright, path.bright ? closed : 22.0e3);

    v2a = mode == rhythmTwo || path.midGain ? whole : bare;
    rhythm.setOhms (past, mode == rhythmTwo ? closed : 3.3e6);
    rhythm.setOhms (pad, mode == rhythmTwo ? dark : 680.0e3 * dark / (680.0e3 + dark));
    tubeAt (rhythm, rhythmFarads, v2a);
    tubeAt (boost, boostFarads, v2a);
    third.setOhms (shiftB, mode == rhythmTwo ? closed : 22.0e3);
    third.setOhms (midGain, path.midGain ? closed : isFindingRest ? leakAtStart : leakLater);
    const auto masterOhms = 100.0e3 * audioTaper (c.channels[(size_t) mode].master) + lit;
    third.setOhms (master, mode == rhythmOne ? open : masterOhms);
    third.setOhms (master1, mode == rhythmOne ? masterOhms : 4.7e3);
    third.setOhms (wetOhms, springs.sourceOhms (c.reverb));
    last.setOhms (level, 250.0e3 * audioTaper (c.level));

    for (size_t i = 0; i < up.size(); ++i)
        pot (equalizer, up[i], down[i], 50.0e3, sTaper (c.sliders[i], 0.2));

    equalizer.setOhms (common, path.equalizer ? lit * 47.0e3 / (lit + 47.0e3) : 47.0e3);

    // The power amp. In class A the inner pair of tubes loses the way to ground at its cathodes.
    auto& power = inverter.section;
    const auto turned = c.channels[(size_t) mode].presence;
    power.setOhms (presence, 250.0e3 * audioTaper (turned) + lit);
    power.setFarads (shiftFarads, mode == rhythmTwo ? 680.0e-12 : 1.0e-9);
    power.setOhms (shiftOhms, path.shift ? closed : open);
    const auto strong = path.shift ? juce::jlimit (0.0, 1.0, (0.5 - turned) / 0.3) : 0.0;
    const auto between = [&] (double weak, double damped) { return weak + (damped - weak) * strong; };
    prediction = { { between (fromSpeaker.gain, withLittlePresence.gain) }, between (fromSpeaker.memory, withLittlePresence.memory) };
    power.setFollow (0, prediction.gain);
    power.setFollow (1, -prediction.gain);
    const auto inner = path.half ? 0.0 : 1.0;
    std::get<2> (power.devices).count = std::get<3> (power.devices).count = inner;
    std::get<0> (output.section.devices).count = std::get<1> (output.section.devices).count = inner;
    std::get<0> (output.section.devices).triode = std::get<1> (output.section.devices).triode = path.triode;
    output.setScreenOhms (path.half ? 3170.0 : path.triode ? 470.0 : bothScreens);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void BancoIVCircuit::setControls (const Controls& c)
{
    wanted = c;                                     // another mode or switch waits until the sound is gone
    change (c);
    forAll ([] (auto& section) { section.refresh(); });
    springs.setKnob (c.reverb);
}

/** The relays switch. What was in the parts before them does not matter any more, because nothing is heard for a moment. */
void BancoIVCircuit::changePath()
{
    const auto before = path.mode;
    path = pathOf (wanted);
    change (wanted);
    forAll ([] (auto& section) { section.refresh(); });

    // The tubes that were not heard stood still.
    if (path.mode == leadMode && before != leadMode)
    {
        split.reset();
        drive.reset();
        boost.reset();
        now.v3a = resting.v3a;
        now.v3b = resting.v3b;
    }
    else if (path.mode != leadMode && before == leadMode)
        rhythm.reset();
}

Supply<4>::Volts BancoIVCircuit::getDraws() const
{
    const auto isLead = path.mode == leadMode;
    const auto v3 = isLead ? drive.portCurrent (1) + boost.portCurrent (1) : Pair (idleLate);
    return { output.anodeCurrent(), output.screenCurrent() + springs.driverCurrent(),
             v3 + third.portCurrent (1) + last.portCurrent (1) + inverter.current() + springs.recoveryCurrent(),
             first.portCurrent (1) + (isLead ? split.portCurrent (1) : rhythm.portCurrent (1)) };
}

void BancoIVCircuit::setTolerance (double signal, double power)
{
    forAll ([&] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

/** Every part of the amp rests at a voltage that depends on the others. A few rounds find them all. */
void BancoIVCircuit::prepare (double rate, const Controls& c)
{
    loudnessStep = 1.0 / (0.005 * rate);
    setTolerance (1.0e-9, 1.0e-9);
    isFindingRest = true;
    path = pathOf (c);
    change (c);

    const auto zero = Pair (0.0);
    equalizer.prepare (rate, { zero });
    const Tube usual { Pair (1.8), Pair (250.0), zero };
    Tube t1b = usual, t3a = usual, t3b = usual, t2a = usual, t2b = usual, t5 { Pair (74.0), Pair (270.0), Pair (72.0) };
    auto tail = Pair (72.0);
    Supply<4>::Volts draws { Pair (0.16), Pair (0.012), Pair (9.0e-3), Pair (2.3e-3) };
    supply.prepare (rate);
    supply.settle (draws);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto s1b = seen (v1b, t1b), s3a = seen (v3a, t3a), s3b = seen (v3b, t3b), s2a = seen (v2a, t2a), s2b = seen (v2b, t2b), s5 = seen (v5, t5);
        t1b.grid = first.prepare (rate, { zero, v[early], s1b.cathode, s1b.plate })[0];
        const auto straight = rhythm.prepare (rate, { t1b.grid, v[early], s2a.cathode, s2a.plate });
        const auto after1b = split.prepare (rate, { t1b.grid, v[early], s3a.cathode, s3a.plate, t2a.grid });
        const auto after3a = drive.prepare (rate, { after1b[0], v[late], s3b.cathode, s3b.plate });
        const auto after3b = boost.prepare (rate, { after3a[0], v[late], s2a.cathode, s2a.plate, after1b[3] });
        t1b = { after1b[1], after1b[2], t1b.grid };
        t3a = { after3a[1], after3a[2], after1b[0] };
        t3b = { after3b[1], after3b[2], after3a[0] };
        t2a.grid = path.mode == leadMode ? after3b[0] : straight[0];
        const auto after2a = third.prepare (rate, { t2a.grid, v[late], s2b.cathode, s2b.plate, zero });
        const auto after2b = last.prepare (rate, { after2a[0], v[late] });
        t2a = { after2a[1], after2a[2], t2a.grid };
        t2b = { after2b[1], after2b[2], after2a[0] };
        if (round % 6 == 0)                         // slow, and its tubes need little of the supply
            springs.prepare (rate, after2a[3], v[screens], v[late], c.reverb);

        const auto before5 = entry.prepare (rate, { zero, s5.cathode, s5.plate, tail })[0];
        t5.grid = inverter.findGrid (rate, { t5.grid, v[late], zero, zero }, tail - before5);
        const auto after5 = inverter.section.prepare (rate, { t5.grid, v[late], zero, zero });
        const auto grids = outer.prepare (rate, { after5[inverter.upper], after5[inverter.lower] });
        std::get<0> (output.section.devices).outer.grid = grids[0];
        std::get<1> (output.section.devices).outer.grid = grids[1];
        output.prepare (rate, after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);
        t5 = { after5[inverter.cathode], after5[inverter.plate], t5.grid };
        tail = after5[inverter.tail];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    resting = { t1b, t3a, t3b, t2a, t2b, t5, tail, zero, zero, {} };
    isFindingRest = false;
    setTolerance (2.0e-3, 5.0e-2);
    reset (c);
}

void BancoIVCircuit::reset (const Controls& c)
{
    wanted = c;
    path = pathOf (c);
    loudness = 1.0;
    change (c);
    forAll ([] (auto& section) { section.reset(); });
    springs.reset();
    springs.setKnob (c.reverb);
    output.reset();
    supply.reset();
    now = resting;
}

Pair BancoIVCircuit::process (Pair in)
{
    if (! (pathOf (wanted) == path))
    {
        loudness -= loudnessStep;
        if (loudness <= 0.0)
        {
            changePath();
            loudness = -3.0;                        // the grids behind the relays need a moment to find their new rest
        }
    }
    else if (loudness < 1.0)
        loudness = juce::jmin (1.0, loudness + loudnessStep);

    const auto& v = supply.volts;
    const auto s1b = seen (v1b, now.v1b), s2a = seen (v2a, now.v2a);
    now.v1b.grid = first.process ({ in, v[early], s1b.cathode, s1b.plate })[0];

    if (path.mode == leadMode)
    {
        const auto s3a = seen (v3a, now.v3a), s3b = seen (v3b, now.v3b);
        const auto after1b = split.process ({ now.v1b.grid, v[early], s3a.cathode, s3a.plate, now.v2a.grid });
        const auto after3a = drive.process ({ after1b[0], v[late], s3b.cathode, s3b.plate });
        const auto after3b = boost.process ({ after3a[0], v[late], s2a.cathode, s2a.plate, after1b[3] });
        now.v1b = { after1b[1], after1b[2], now.v1b.grid };
        now.v3a = { after3a[1], after3a[2], after1b[0] };
        now.v3b = { after3b[1], after3b[2], after3a[0] };
        now.v2a.grid = after3b[0];
    }
    else
    {
        const auto after1b = rhythm.process ({ now.v1b.grid, v[early], s2a.cathode, s2a.plate });
        now.v1b = { after1b[1], after1b[2], now.v1b.grid };
        now.v2a.grid = after1b[0];
    }

    const auto s2b = seen (v2b, now.v2b), s5 = seen (v5, now.v5);
    const auto after2a = third.process ({ now.v2a.grid, v[late], s2b.cathode, s2b.plate, now.wet });
    const auto after2b = last.process ({ after2a[0], v[late] });
    now.v2a = { after2a[1], after2a[2], now.v2a.grid };
    now.v2b = { after2b[1], after2b[2], after2a[0] };
    now.wet = springs.process (after2a[3], v[screens], v[late]);

    const auto mixed = equalizer.process ({ clip (after2b[0], lowestIn, highestIn) * Pair (juce::jmax (0.0, loudness)) })[0];
    now.v5.grid = entry.process ({ clip (mixed, lowestOut, highestOut), s5.cathode, s5.plate, now.tail })[0];
    const auto after5 = inverter.section.process ({ now.v5.grid, v[late], now.feedback, Pair (0.0) });
    const auto grids = outer.process ({ after5[inverter.upper], after5[inverter.lower] });
    std::get<0> (output.section.devices).outer.grid = grids[0];
    std::get<1> (output.section.devices).outer.grid = grids[1];
    output.process (after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

    now.v5 = { after5[inverter.cathode], after5[inverter.plate], now.v5.grid };
    now.tail = after5[inverter.tail];
    now.feedback = prediction.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after5[inverter.upper], after5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BancoIVCircuit::Rest BancoIVCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / (path.half ? 2.0 : 4.0);
    return r;
}
}
