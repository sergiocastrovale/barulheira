#include "Feiticeiro002Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, open = 1.0e9, noFarads = 1.0e-13;
constexpr double negativeVolts = -310.7;                            // -320 volts, less what the followers and the bias pot take behind 3.4 kilohms
constexpr double bias = -50.65;                                     // from the bias pot. The builder's 34.5 mA in each power tube
constexpr double fetAmperes = 2.15e-3;                              // of the second input, which is not modelled
constexpr double bleederAmperes = 0.81e-3;                          // through 540 kilohms across each of the two large capacitors
constexpr double cutOhms = 1047.0e3;                                // R72 to R77

constexpr NextGrid u4 { 0.05, 40.0 }, u37 { 0.0, 50.0 }, u6 { 0.5, 25.0 }, followerTube { 0.8, 0.0 };

constexpr StrongFeedback fromSpeaker { { -0.35 }, 0.5 };

/** Hammond 1750W, sold for Fender's amps with the same four tubes. The builders name its sister 1760W. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 2.5, 1.31e-3, 22.8, 0.410, 4.0, 2.0e-9 };

/** One Electro-Voice EVM12L, 8 ohms. */
constexpr SpeakerLoad builtWith { 8.0, 5.4, 0.4e-3, 0.87e-3, 12.0, 100.0, 60.0, 4.4 };

/** From 25 to 8 ohms, as in Fender's amps. The same values as in Springs.cpp. */
constexpr double coilRatio = 55.902, mainHenries = 31.0, leakHenries = 39.09e-3, primaryOhms = 157.0;
constexpr double coilOhms = (0.966 + 0.8) * coilRatio * coilRatio, coilHenries = 1.27324e-3 * coilRatio * coilRatio;

/** The drawing has pots that reach a tenth of their resistance at half a turn. */
double taper (double turn)      { return audioTaper (turn, 0.1); }

template <typename Section>
void pot (Section& section, int upper, int lower, double ohms, double share)
{
    section.setOhms (upper, ohms * (1.0 - share));
    section.setOhms (lower, ohms * share);
}
}

//==============================================================================
Feiticeiro002Reverb::Feiticeiro002Reverb()
    : way (Triode (TriodeType::ecc83()), Triode (TriodeType::two5751())),
      back (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()))
{
    {
        auto& n = way.net;
        const auto grid = n.input(), high = n.input(), driverHigh = n.input(), coilEnd = n.supply (0.0);
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), top = n.node(), wiper = n.node();
        n.resistor (cathode, foot, 1.5e3);                          // R36
        n.capacitor (cathode, foot, 5.0e-6);                        // C19
        n.resistor (foot, n.ground, 100.0);                         // R37
        n.resistor (foot, coilEnd, 2.2e3);                          // R41
        n.resistor (high, plate, 100.0e3);                          // R38
        n.capacitor (plate, top, 1.0e-9);                           // C20
        sendTop = n.resistor (top, wiper, 125.0e3);
        sendBottom = n.resistor (wiper, n.ground, 125.0e3);

        const auto nextGrid = n.node(), nextCathode = n.node(), nextPlate = n.node(), around = n.node(), winding = n.node(), coil = n.node();
        n.resistor (wiper, nextGrid, 10.0e3);                       // R40
        n.resistor (wiper, around, 2.2e6);                          // R39
        n.capacitor (around, nextPlate, 0.05e-6);                   // C21
        n.capacitor (nextGrid, nextPlate, 2.0 * gridToPlate);
        n.resistor (nextCathode, n.ground, 2.2e3);                  // R43
        n.capacitor (nextCathode, n.ground, 25.0e-6);               // C25
        n.resistor (winding, nextPlate, primaryOhms);
        n.inductor (driverHigh, winding, mainHenries);
        n.inductor (winding, coil, leakHenries + coilHenries);
        n.resistor (coil, driverHigh, coilOhms);

        // The end of the other winding that lowers the gain. The drawing shows it the other way round, but then it would howl.
        n.follow (coilEnd, nextPlate, 1.0 / coilRatio);
        n.follow (coilEnd, driverHigh, -1.0 / coilRatio);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode);
        n.port (nextPlate, nextCathode);
        n.output (coil, driverHigh);
        way.highVoltage = true;
    }

    {
        auto& n = back.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), top = n.node(), wiper = n.node();
        n.resistor (cathode, foot, 1.5e3);                          // R42
        n.capacitor (cathode, foot, 5.0e-6);                        // C22
        n.resistor (foot, n.ground, 100.0);                         // R48
        n.resistor (high, plate, 100.0e3);                          // R45
        n.capacitor (plate, top, 3.0e-9);                           // C27
        returnTop = n.resistor (top, wiper, 50.0e3);
        returnBottom = n.resistor (wiper, n.ground, 50.0e3);

        const auto cathode39 = n.node(), plate39 = n.node(), out = n.node(), around = n.node();
        n.capacitor (wiper, plate39, gridToPlate);
        n.resistor (cathode39, n.ground, 1.0e3);                    // R87
        n.capacitor (cathode39, n.ground, 1.0e-6);                  // C48
        n.resistor (high, plate39, 100.0e3);                        // R86
        n.resistor (out, n.ground, 100.0e3);                        // R88
        n.resistor (out, around, 270.0e3);                          // R52
        n.capacitor (around, foot, 0.1e-6);                         // C23

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (wiper, cathode39);
        n.port (plate39, cathode39);
        n.port (plate39, out);
        n.port (high, out);
        n.output (out);
        back.highVoltage = true;
    }
}

void Feiticeiro002Reverb::turn (double send, double wet)
{
    pot (way, sendTop, sendBottom, 250.0e3, taper (send));
    pot (back, returnTop, returnBottom, 100.0e3, wet);
}

void Feiticeiro002Reverb::setKnobs (double send, double wet)
{
    turn (send, wet);
    way.refresh();
    back.refresh();
}

void Feiticeiro002Reverb::look()
{
    tubes = way.portCurrent (1) + back.portCurrent (1) + back.portCurrent (3) + back.portCurrent (5);
    drivers = way.portCurrent (3);
}

void Feiticeiro002Reverb::prepare (double sampleRate, Pair grid, Pair supply, Pair driverSupply, double send, double wet)
{
    const auto rate = sampleRate / slowdown;
    turn (send, wet);
    way.tolerance = back.tolerance = 1.0e-9;                        // what is missing here would be heard as a thump
    way.prepare (rate, { grid, supply, driverSupply });
    rest = back.prepare (rate, { Pair (0.0), supply })[0];
    way.tolerance = 2.0e-2;
    back.tolerance = 2.0e-3;
    tank.prepare (rate);
    reset();
}

void Feiticeiro002Reverb::reset()
{
    way.reset();
    back.reset();
    tank.reset();
    collected = step = Pair (0.0);
    now = rest;
    phase = 0;
    look();
}

Pair Feiticeiro002Reverb::process (Pair grid, Pair supply, Pair driverSupply)
{
    collected = collected + grid;
    now = now + step;

    if (++phase == slowdown)
    {
        phase = 0;
        const auto amperes = way.process ({ collected * Pair (1.0 / slowdown), supply, driverSupply })[0] * Pair (coilRatio / coilOhms);
        step = (back.process ({ tank.process (amperes), supply })[0] - now) * Pair (1.0 / slowdown);
        collected = Pair (0.0);
        look();
    }

    return now;
}

//==============================================================================
Feiticeiro002Circuit::Feiticeiro002Circuit()
    : first (Triode (TriodeType::tube5751()), u4.device (TriodeType::tube5751()), TriodeGrid { &TriodeType::ecc83(), 1.0 }),
      second (Triode (TriodeType::tube5751()), u37.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), u6.device (TriodeType::ecc83())),
      inverter (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), followerTube.device (TriodeType::ecc83()), followerTube.device (TriodeType::ecc83())),
      followers { makeFollower(), makeFollower() },
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 23.5e-6 },                  // mains transformer, two 47 uF in series
                  { 100.0, 4.0, 50.0e-6 },                  // L1, C13, C16
                  { 1.8e3, 0.0, 20.0e-6 },                  // R6, C7
                  { 4.7e3, 0.0, 20.0e-6 },                  // R21, C12
                  { 1.0e3, 0.0, 20.0e-6 },                  // R59, C32
                  { 22.0e3, 0.0, 20.0e-6, 1 } } }, 438.0)   // R58, C26
{
    draw();
}

Feiticeiro002Circuit::Follower Feiticeiro002Circuit::makeFollower()
{
    return Follower (Triode (TriodeType::ecc83()), PentodeGrids { &PentodeType::tube6L6GC(), 2.0 });
}

void Feiticeiro002Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), returned = n.input();
        const auto grid = n.node(), cathode = n.node(), foot = n.node(), plate = n.node();
        n.resistor (in, grid, 34.0e3);                              // R22, R24
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (cathode, foot, 1.5e3);                          // R1
        n.capacitor (cathode, foot, 5.0e-6);                        // C2
        n.resistor (foot, n.ground, 100.0);                         // R62
        n.resistor (foot, returned, 100.0e3);                       // R91
        n.resistor (high, plate, 100.0e3);                          // R2

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), mid = n.node();
        n.capacitor (plate, top, 360.0e-12);                        // C1
        n.resistor (plate, slope, 100.0e3);                         // R3
        n.capacitor (slope, mid, 0.047e-6);                         // C34
        middleOhms = n.resistor (mid, n.ground, 50.0e3);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);

        const auto bassInput = n.node(), bassWiper = n.node(), foundation = n.node();
        n.capacitor (slope, bassInput, 0.1e-6);                     // C3
        bassTop = n.resistor (bassInput, bassWiper, 125.0e3);
        bassBottom = n.resistor (bassWiper, foundation, 125.0e3);
        n.resistor (foundation, n.ground, 1.8e3);                   // R7
        part[trebleEnd] = n.resistor (bottom, bassWiper, closed);
        part[micFarads] = n.capacitor (bottom, n.ground, noFarads); // C35
        part[micOhms] = n.resistor (bassWiper, wiper, open);        // R63

        const auto out = n.node(), deep = n.node(), drain = n.node(), nextGrid = n.node(), reverbGrid = n.node(), reverbCathode = n.supply (1.7);
        volumeTop = n.resistor (wiper, out, 500.0e3);
        volumeBottom = n.resistor (out, n.ground, 500.0e3);
        part[brightFarads] = n.capacitor (wiper, out, noFarads);    // C4
        part[deepIn] = n.resistor (bassWiper, deep, open);          // R64
        part[deepOut] = n.resistor (deep, out, open);               // R65
        n.capacitor (deep, drain, 0.01e-6);                         // C36
        n.resistor (deep, drain, 1.0e6);                            // R66
        n.resistor (drain, n.ground, 10.0e3);                       // R67
        n.resistor (out, nextGrid, 68.0e3);                         // R69
        n.resistor (out, reverbGrid, 68.0e3);                       // R35
        n.capacitor (nextGrid, nextPlate, u4.capacitance (gridToPlate) + gridToCathode);
        n.capacitor (reverbGrid, n.ground, 55.0 * gridToPlate + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.port (reverbGrid, reverbCathode);
        n.output (nextGrid);
        n.output (reverbGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), returned = n.input();
        const auto cathode = n.node(), foot = n.node(), plate = n.node(), back = n.node();
        n.resistor (cathode, foot, 1.5e3);                          // R4
        n.capacitor (cathode, foot, 5.0e-6);                        // C5
        n.resistor (foot, n.ground, 100.0);                         // R68
        n.resistor (foot, returned, 470.0e3);                       // R82
        n.resistor (high, plate, 100.0e3);                          // R5
        n.capacitor (plate, back, 0.1e-6);                          // C18
        n.resistor (back, n.ground, 100.0e3);                       // R91, as a load

        const auto after = n.node(), coil = n.node(), lows = n.node(), highs = n.node(), nextGrid = n.node(), tap = n.node(), floor = n.node();
        n.capacitor (plate, after, 0.01e-6);                        // C6
        n.resistor (after, coil, 100.0e3);                          // R53
        n.inductor (coil, lows, 0.3);                               // L2
        n.capacitor (after, highs, 1.0e-9);                         // C37
        n.resistor (lows, highs, 470.0e3);                          // R34
        n.resistor (highs, nextGrid, 820.0e3);                      // R70
        part[highBridge] = n.capacitor (highs, nextGrid, noFarads); // C39 to C43, C38
        part[highCut] = n.capacitor (nextGrid, n.ground, noFarads); // C44
        n.resistor (nextGrid, n.ground, 100.0e3);                   // R71
        n.resistor (nextGrid, tap, 270.0e3);                        // R79
        part[lowAbove] = n.resistor (lows, tap, 0.5 * cutOhms);     // R72 to R77
        part[lowBelow] = n.resistor (tap, floor, 0.5 * cutOhms);
        n.capacitor (lows, floor, 0.01e-6);                         // C45
        n.resistor (floor, n.ground, 12.0e3);                       // R78
        n.capacitor (nextGrid, nextPlate, u37.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (back);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input(), wet = n.input();
        const auto cathode = n.node(), plate = n.node(), follower = n.node(), back = n.node();
        n.resistor (cathode, n.ground, 1.0e3);                      // R81
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C46
        n.resistor (high, plate, 100.0e3);                          // R80
        n.resistor (follower, n.ground, 100.0e3);                   // R83
        n.capacitor (follower, back, 0.22e-6);                      // C47
        n.resistor (back, n.ground, 470.0e3);                       // R82, as a load

        const auto sum = n.node(), top = n.node(), wiper = n.node(), nextGrid = n.node();
        n.resistor (follower, sum, 220.0e3);                        // R84
        n.resistor (wet, sum, 220.0e3);                             // R85
        n.capacitor (sum, top, 0.01e-6);                            // C49
        levelTop = n.resistor (top, wiper, 500.0e3);
        levelBottom = n.resistor (wiper, n.ground, 500.0e3);
        part[accentFarads] = n.capacitor (top, wiper, noFarads);    // C50
        n.capacitor (wiper, nextGrid, 0.02e-6);                     // C9
        n.resistor (nextGrid, tail, 1.0e6);                         // R10
        n.capacitor (nextGrid, nextPlate, u6.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
        n.output (back);
    }

    {
        auto& n = inverter.net;
        const auto grid = n.input(), high = n.input(), feedback = n.input(), upperCathode = n.input(), lowerCathode = n.input(), biasNode = n.supply (bias);
        const auto common = n.node(), plateA = n.node(), plateB = n.node(), tail = n.node(), foot = n.node(), gridB = n.node(), upper = n.node(), lower = n.node();
        n.resistor (high, plateA, 108.75e3);                        // R14, and 35 % of a pot of 25 kilohms
        n.resistor (high, plateB, 116.25e3);                        // R13, and the rest of it
        n.resistor (common, tail, 820.0);                           // R12
        n.resistor (tail, foot, 18.0e3);                            // R9
        n.resistor (grid, tail, 1.0e6);                             // R10
        n.resistor (tail, gridB, 1.0e6);                            // R11
        n.capacitor (gridB, foot, 0.1e-6);                          // C8
        n.resistor (foot, n.ground, 270.0);                         // R8
        n.resistor (feedback, foot, 2.7e3);                         // R20
        n.capacitor (plateA, upper, 0.1e-6);                        // C10
        n.capacitor (plateB, lower, 0.1e-6);                        // C11
        n.capacitor (upper, lower, 68.0e-12 + 0.5 * gridToPlate);   // C14
        n.resistor (upper, biasNode, 1.0e6);                        // R25
        n.resistor (lower, biasNode, 1.0e6);                        // R26
        fromSpeaker.draw (n, feedback, upper, lower);

        n.port (grid, common);
        n.port (plateA, common);
        n.port (gridB, common);
        n.port (plateB, common);
        n.port (upper, upperCathode, upper, n.ground);
        n.port (lower, lowerCathode, lower, n.ground);
        n.output (upper);
        n.output (lower);
        n.output (common);
        n.output (plateA);
        n.output (tail);
    }

    for (auto& f : followers)
    {
        auto& n = f.net;
        const auto grid = n.input(), high = n.input(), negative = n.supply (negativeVolts);
        const auto cathode = n.node(), grids = n.node();
        n.resistor (cathode, negative, 220.0e3);                    // R15, R16
        n.resistor (cathode, n.ground, 235.0e3);                    // R31 and R32, R47 and R51
        n.resistor (cathode, grids, 1.5e3 / 2.0);                   // R30 and R56, R46 and R57
        n.capacitor (grids, n.ground, 34.0e-12);                    // two power tubes, with what their anodes add
        n.port (grid, cathode);
        n.port (high, cathode);
        n.port (grids, n.ground);
        n.output (grids);
        n.output (cathode);
    }

    output.draw (transformer, builtWith, 470.0 / 2.0);              // R18, R19, R29, R33
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Feiticeiro002Circuit::turn (const Controls& c)
{
    pot (first, trebleTop, trebleBottom, 250.0e3, taper (c.treble));
    pot (first, bassTop, bassBottom, 250.0e3, taper (c.bass));
    pot (first, volumeTop, volumeBottom, 1.0e6, taper (c.volume));
    first.setOhms (middleOhms, 100.0e3 * c.middle);
    pot (third, levelTop, levelBottom, 1.0e6, taper (c.level));

    constexpr std::array<double, filterSteps> bridge { noFarads, 150.0e-12, 330.0e-12, 1.0e-9, 2.4e-9, 5.1e-9, 10.0e-9 };
    constexpr std::array<double, filterSteps> above { cutOhms, 657.0e3, 387.0e3, 207.0e3, 107.0e3, 39.0e3, closed };
    const auto low = above[(size_t) juce::jlimit (0, filterSteps - 1, c.low)];

    glides.aim ({
        c.microphone ? open : closed, c.microphone ? 100.0e3 : open, c.microphone ? 4.7e-9 : noFarads,
        c.deep ? 270.0e3 : open, c.deep ? 270.0e3 : open,
        c.bright ? 250.0e-12 : noFarads, c.accent ? 1.0e-9 : noFarads,
        bridge[(size_t) juce::jlimit (0, filterSteps - 1, c.high)], c.high <= 0 ? 3.0e-9 : noFarads,
        low, juce::jmax (closed, cutOhms - low) });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Feiticeiro002Circuit::setSwitches()
{
    for (const auto i : { trebleEnd, micOhms, deepIn, deepOut })
        first.setOhms (part[i], glides[i]);
    for (const auto i : { micFarads, brightFarads })
        first.setFarads (part[i], glides[i]);
    for (const auto i : { highBridge, highCut })
        second.setFarads (part[i], glides[i]);
    for (const auto i : { lowAbove, lowBelow })
        second.setOhms (part[i], glides[i]);

    third.setFarads (part[accentFarads], glides[accentFarads]);
}

void Feiticeiro002Circuit::jumpToSwitches()
{
    glides.jump();
    setSwitches();
}

void Feiticeiro002Circuit::refresh()
{
    first.refresh();
    second.refresh();
    third.refresh();
    output.section.refresh();
}

void Feiticeiro002Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
    reverb.setKnobs (c.send, c.back);
}

Supply<6>::Volts Feiticeiro002Circuit::getDraws() const
{
    return { output.anodeCurrent() + Pair (bleederAmperes),
             output.screenCurrent() + followers[0].portCurrent (1) + followers[1].portCurrent (1) + Pair (bleederAmperes),
             inverter.portCurrent (1) + inverter.portCurrent (3),
             third.portCurrent (1) + third.portCurrent (3) + reverb.current(),
             first.portCurrent (1) + second.portCurrent (1) + Pair (fetAmperes),
             reverb.driverCurrent() };
}

void Feiticeiro002Circuit::setTolerance (double signal, double power)
{
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    second.tolerance = third.tolerance = inverter.tolerance = followers[0].tolerance = followers[1].tolerance = signal;
    output.section.tolerance = power;
}

void Feiticeiro002Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    glides.prepare (rate);
    turn (c);
    jumpToSwitches();

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0), one = Pair (1.0);
    auto g4 = zero, g37 = zero, g6 = Pair (45.0);
    memory = { { Pair (2.1), Pair (208.0) }, { Pair (1.4), Pair (206.0) }, { Pair (46.5), Pair (300.0) }, g6, Pair (208.0), zero, zero, zero, {}, { Pair (bias), Pair (bias) } };
    Supply<6>::Volts draws { Pair (0.13), Pair (0.012), Pair (2.0e-3), Pair (9.0e-3), Pair (5.0e-3), Pair (3.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto after1 = first.prepare (rate, { zero, v[early], u4.cathode (g4, memory.u4.cathode), u4.plate (g4, memory.u4.plate), zero });
        g4 = after1[0];
        const auto after4 = second.prepare (rate, { g4, v[early], u37.cathode (g37, memory.u37.cathode), u37.plate (g37, memory.u37.plate), zero });
        g37 = after4[0];
        if (round % 5 == 0)                                         // slow, and its tubes need little of the supply
            reverb.prepare (rate, after1[1], v[middle], v[springs], c.send, c.back);

        const auto wet = reverb.process (after1[1], v[middle], v[springs]);
        const auto after37 = third.prepare (rate, { g37, v[middle], u6.cathode (g6, memory.u6.cathode), u6.plate (g6, memory.u6.plate), memory.tail, wet });

        // The grids of the inverter hang on its tail, and the tail follows them. Two tries show how closely, and so where they meet.
        const auto drop = memory.tail - after37[0];
        const auto look = [&] (Pair grid) { return inverter.prepare (rate, { grid, v[late], zero, memory.followers[0], memory.followers[1] }); };
        const auto here = look (g6)[4], above = look (g6 + one)[4];
        g6 = g6 + (here - drop - g6) / (one - (above - here));
        const auto after6 = look (g6);

        std::array<Pair, 2> grids;
        for (size_t i = 0; i < 2; ++i)
        {
            const auto f = followers[i].prepare (rate, { after6[i], v[screens] });
            grids[i] = f[0];
            memory.followers[i] = followerTube.cathode (after6[i], f[1]);
        }

        output.prepare (rate, grids[0], grids[1], v[anodes], v[screens]);
        memory.u4 = { after4[1], after4[2] };
        memory.u37 = { after37[1], after37[2] };
        memory.u6 = { after6[2], after6[3] };
        memory.tail = after6[4];
        memory.wet = wet;

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    reverb.prepare (rate, first.process ({ zero, supply.volts[early], u4.cathode (g4, memory.u4.cathode), u4.plate (g4, memory.u4.plate), zero })[1],
                    supply.volts[middle], supply.volts[springs], c.send, c.back);

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = memory;
    resting.u4 = seen (u4, g4, memory.u4);
    resting.u37 = seen (u37, g37, memory.u37);
    resting.u6 = seen (u6, g6, memory.u6);
    reset (c);
}

void Feiticeiro002Circuit::reset (const Controls& c)
{
    turn (c);
    jumpToSwitches();
    refresh();
    reverb.setKnobs (c.send, c.back);
    first.reset();
    second.reset();
    third.reset();
    inverter.reset();
    followers[0].reset();
    followers[1].reset();
    output.reset();
    reverb.reset();
    supply.reset();
    memory = resting;
}

Pair Feiticeiro002Circuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto& v = supply.volts;
    const auto after1 = first.process ({ in, v[early], memory.u4.cathode, memory.u4.plate, memory.toFirst });
    const auto after4 = second.process ({ after1[0], v[early], memory.u37.cathode, memory.u37.plate, memory.toSecond });
    const auto after37 = third.process ({ after4[0], v[middle], memory.u6.cathode, memory.u6.plate, memory.tail, memory.wet });
    const auto after6 = inverter.process ({ after37[0], v[late], memory.feedback, memory.followers[0], memory.followers[1] });
    const auto upper = followers[0].process ({ after6[0], v[screens] }), lower = followers[1].process ({ after6[1], v[screens] });
    output.process (upper[0], lower[0], v[anodes], v[screens]);

    memory.u4 = { u4.cathode (after1[0], after4[1]), u4.plate (after1[0], after4[2]) };
    memory.u37 = { u37.cathode (after4[0], after37[1]), u37.plate (after4[0], after37[2]) };
    memory.u6 = { u6.cathode (after37[0], after6[2]), u6.plate (after37[0], after6[3]) };
    memory.tail = after6[4];
    memory.toFirst = after4[3];
    memory.toSecond = after37[3];
    memory.wet = reverb.process (after1[1], v[middle], v[springs]);
    memory.followers = { followerTube.cathode (after6[0], upper[1]), followerTube.cathode (after6[1], lower[1]) };
    memory.feedback = fromSpeaker.late (memory.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after6[0], after6[1]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Feiticeiro002Circuit::Rest Feiticeiro002Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = (output.anodeCurrent() + output.screenCurrent()).largest() / 4.0;
    return r;
}
}
