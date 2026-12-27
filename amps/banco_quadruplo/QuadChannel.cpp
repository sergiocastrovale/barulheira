#include "QuadChannel.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double supply = 450.0;                                    // the preamp has its own, which nothing pulls down
constexpr double closed = 1.0, opened = 1.0e9, none = 1.0e-12;      // the last one in farads: a part that only the other channel has

constexpr NextGrid intoMiddle { 0.0, 50.0 }, intoBoost { 0.0, 45.0 };

/** The light resistor of an optocoupler, lit and dark. */
constexpr double lit = 250.0, dark = 50.0e6;
constexpr int shareInterval = 64;                                   // steps between two updates of them

/** What the transistors of the equalizer can put out around their resting voltage, from its supply of -49 volts and ground. */
constexpr double lowest = -16.0, highest = 32.0;

Pair clip (Pair volts)      { return max (min (volts, Pair (highest)), Pair (lowest)); }

/** Ends a section in front of the grid of the next tube. */
void drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
}

/** Tells the section in front about the tube of this one. */
void tellTube (Netlist& n, int cathode, int plate)
{
    n.output (cathode);
    n.output (plate);
}
}

const QuadChannel::Parts QuadChannel::first  { 750.0e-12, true, 2.2e-6, none, 3.4e3, 0.47e-6, none, opened, none, 470.0e3, none, 100.0e3, 22.0e3 };
const QuadChannel::Parts QuadChannel::second { 500.0e-12, false, 3.3e-6, 1.0e-9, 3.9e3, 1.0e-6, 1.0e-9, 220.0e3, 180.0e-12, opened, 0.47e-6, opened, 220.0e3 };

QuadChannel::QuadChannel (const Parts& p)
    : parts (p), intoThird (p.thirdBypass > none ? NextGrid { 0.0, 50.0 } : NextGrid { 0.45, 25.0 }),
      input (Triode (TriodeType::ecc83()), intoMiddle.device (TriodeType::ecc83())),
      middle (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), intoBoost.device (TriodeType::ecc83())),
      boost (Triode (TriodeType::ecc83()), intoThird.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()))
{
    draw();
    drawLead();
    drawEqualizer();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void QuadChannel::draw()
{
    {
        auto& n = input.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), below = n.node();
        n.resistor (high, plate, 150.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 0.47e-6);
        n.capacitor (cathode, below, 15.0e-6);
        bassShift = n.resistor (below, n.ground, 22.0e3);

        const auto shifted = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), mid = n.node();
        n.capacitor (plate, top, 250.0e-12);
        n.capacitor (plate, shifted, parts.trebleShift);
        trebleShift = n.resistor (shifted, top, 10.0e6);
        n.resistor (plate, slope, 100.0e3);
        n.capacitor (slope, bottom, 0.1e-6);
        n.capacitor (slope, mid, 0.047e-6);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, mid, 125.0e3);
        middleOhms = n.resistor (mid, n.ground, 5.0e3);

        const auto bright = n.node(), nextGrid = n.node();
        volumeTop = n.resistor (wiper, nextGrid, 500.0e3);
        volumeBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        brightSwitch = n.resistor (wiper, bright, opened);
        n.capacitor (bright, nextGrid, 120.0e-12);

        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, intoMiddle);
        n.output (nextGrid);
    }

    {
        auto& n = middle.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), top = n.node(), driveGrid = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 15.0e-6);
        n.capacitor (plate, after, 0.047e-6);
        rhythmLoad = n.resistor (after, n.ground, 3.3e6);           // the way to the third tube, whose grid is far away
        leadInput = n.resistor (after, top, dark);
        driveTop = n.resistor (top, driveGrid, 500.0e3);
        driveBottom = n.resistor (driveGrid, n.ground, 500.0e3);
        n.resistor (driveGrid, n.ground, 475.0e3);

        const auto driveCathode = n.node(), drivePlate = n.node(), behind = n.node(), nextGrid = n.node();
        n.resistor (high, drivePlate, 82.0e3);
        n.resistor (driveCathode, n.ground, 1.5e3);
        n.capacitor (driveCathode, n.ground, parts.driveBypass);
        n.capacitor (driveGrid, drivePlate, gridToPlate);
        n.capacitor (drivePlate, behind, 0.02e-6);
        n.resistor (behind, nextGrid, 270.0e3);
        n.resistor (nextGrid, n.ground, 68.0e3);
        n.capacitor (nextGrid, n.ground, parts.driveToGround);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (driveGrid, driveCathode);
        n.port (drivePlate, driveCathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, intoBoost);
        n.output (nextGrid);
        tellTube (n, cathode, plate);
        n.output (after);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), top = n.node(), wiper = n.node(), base = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, parts.thirdBypass);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, n.ground, parts.thirdLoad);
        n.resistor (after, top, parts.masterSeries + lit);
        masterTop = n.resistor (top, wiper, 500.0e3);
        masterBottom = n.resistor (wiper, n.ground, 500.0e3);
        leadMaster = n.resistor (wiper, n.ground, dark);            // an optocoupler is part of it
        n.capacitor (wiper, base, 0.1e-6);
        n.resistor (base, n.ground, 320.0e3);                       // 470 kilohms and 1 megohm, which give Q1 its voltage
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (base);
        tellTube (n, cathode, plate);
    }
}

void QuadChannel::drawLead()
{
    {
        auto& n = boost.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), rhythm = n.input();
        const auto cathode = n.node(), plate = n.node(), below = n.node(), after = n.node(), leadOut = n.node(), rhythmOut = n.node(), fast = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 270.0e3);
        n.capacitor (plate, n.ground, parts.boostToGround);
        n.resistor (cathode, n.ground, parts.boostCathode);
        n.capacitor (cathode, below, parts.boostBypass);
        leadBright = n.resistor (below, n.ground, 22.0e3);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, leadOut, 150.0e3);
        n.capacitor (after, leadOut, 250.0e-12);
        n.resistor (leadOut, n.ground, 100.0e3);
        n.capacitor (leadOut, n.ground, 500.0e-12);
        leadOutput = n.resistor (leadOut, nextGrid, dark);

        rhythmOutput = n.resistor (rhythm, rhythmOut, lit);
        n.resistor (rhythmOut, n.ground, parts.rhythmLoad);
        n.resistor (rhythmOut, nextGrid, 3.3e6);
        n.capacitor (rhythmOut, nextGrid, 20.0e-12);
        n.resistor (rhythmOut, fast, 3.3e6);
        n.capacitor (fast, nextGrid, parts.rhythmBright);

        n.resistor (nextGrid, n.ground, parts.thirdGrid);
        n.capacitor (nextGrid, n.ground, 47.0e-12);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, intoThird);
        n.output (nextGrid);
        tellTube (n, cathode, plate);
    }
}

void QuadChannel::drawEqualizer()
{
    // Q1 passes the signal on, Q2 to Q4 are an amplifier. The sliders put resonant circuits at its input or into its feedback.
    auto& n = equalizer.net;
    const auto in = n.input(), plus = n.node(), minus = n.node(), result = n.node(), common = n.node();
    n.resistor (in, plus, 3.3e3);
    n.resistor (result, minus, 3.3e3);
    n.idealOpAmp (plus, minus, result);

    struct Band { double ohms, henries, farads; };
    constexpr std::array<Band, 5> bands { { { 470.0, 1.5, 3.3e-6 }, { 470.0, 0.39, 0.47e-6 }, { 470.0, 0.22, 0.22e-6 }, { 1.0e3, 0.068, 0.15e-6 }, { 1.0e3, 0.033, 0.033e-6 } } };
    for (size_t i = 0; i < bands.size(); ++i)
    {
        const auto wiper = n.node(), a = n.node(), b = n.node();
        sliderUp[i] = n.resistor (minus, wiper, 25.0e3);
        sliderDown[i] = n.resistor (wiper, plus, 25.0e3);
        n.resistor (wiper, a, bands[i].ohms);
        n.inductor (a, b, bands[i].henries);
        n.capacitor (b, common, bands[i].farads);
    }

    equalizerSwitch = n.resistor (common, n.ground, lit);
    n.output (result);
}

void QuadChannel::change (const Controls& c, bool lead)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double position)
    {
        section.setOhms (upper, ohms * (1.0 - position));
        section.setOhms (lower, ohms * position);
    };

    pot (input, trebleTop, trebleBottom, 250.0e3, c.treble);
    pot (input, volumeTop, volumeBottom, 1.0e6, audioTaper (c.volume));
    input.setOhms (bassOhms, 250.0e3 * audioTaper (c.bass));
    input.setOhms (middleOhms, 10.0e3 * c.middle);
    input.setOhms (brightSwitch, c.bright ? closed : opened);
    input.setOhms (trebleShift, c.trebleShift && (lead || ! parts.shiftsOnlyLead) ? lit : 10.0e6);
    input.setOhms (bassShift, c.bassShift ? closed : 22.0e3);

    pot (middle, driveTop, driveBottom, 1.0e6, audioTaper (c.leadDrive));
    boost.setOhms (leadBright, c.leadBright ? closed : 22.0e3);
    pot (third, masterTop, masterBottom, 1.0e6, audioTaper (c.master));
    leadMasterOhms = 250.0e3 * audioTaper (c.leadMaster);

    for (size_t i = 0; i < sliderUp.size(); ++i)
        pot (equalizer, sliderUp[i], sliderDown[i], 50.0e3, sTaper (c.sliders[i], 0.2));

    equalizer.setOhms (equalizerSwitch, c.equalizer == (lead ? inLead : inRhythm) ? lit : dark);
    wantedShare = lead ? 1.0 : 0.0;
}

void QuadChannel::setLead (double newShare)
{
    share = newShare;
    const auto on = dark * std::pow (lit / dark, share), away = dark * std::pow (lit / dark, 1.0 - share);
    middle.setOhms (leadInput, on);
    boost.setOhms (leadOutput, on);
    third.setOhms (leadMaster, leadMasterOhms + on);
    boost.setOhms (rhythmOutput, away);
    middle.setOhms (rhythmLoad, away + 1.0 / (1.0 / parts.rhythmLoad + 1.0 / 3.3e6));
}

void QuadChannel::setControls (const Controls& c, bool lead)
{
    change (c, lead);
    setLead (share);
    input.refresh();
    middle.refresh();
    boost.refresh();
    third.refresh();
    equalizer.refresh();
}

void QuadChannel::setTolerance (double signal)
{
    forAll ([&] (auto& section) { section.tolerance = signal; });
    input.tolerance = 0.25 * signal;                                // its signals are the smallest
}

void QuadChannel::prepare (double rate, const Controls& c, bool lead)
{
    change (c, lead);
    setLead (wantedShare);
    shareStep = shareInterval / (0.01 * rate);

    // Every tube rests at voltages that depend on the next one. A few rounds find them all.
    const auto zero = Pair (0.0), high = Pair (supply);
    auto g2 = zero, g4 = zero, g5 = zero;
    const Tube usual { Pair (1.7), Pair (280.0) };
    now = { usual, usual, usual };
    setTolerance (1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        g2 = input.prepare (rate, { zero, high, intoMiddle.cathode (g2, now.middle.cathode), intoMiddle.plate (g2, now.middle.plate) })[0];
        const auto afterMiddle = middle.prepare (rate, { g2, high, intoBoost.cathode (g4, now.boost.cathode), intoBoost.plate (g4, now.boost.plate) });
        g4 = afterMiddle[0];
        const auto afterBoost = boost.prepare (rate, { g4, high, intoThird.cathode (g5, now.third.cathode), intoThird.plate (g5, now.third.plate), afterMiddle[3] });
        g5 = afterBoost[0];
        const auto afterThird = third.prepare (rate, { g5, high });
        equalizer.prepare (rate, { clip (afterThird[0]) });
        now = { { afterMiddle[1], afterMiddle[2] }, { afterBoost[1], afterBoost[2] }, { afterThird[1], afterThird[2] } };
    }

    setTolerance (2.0e-3);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (intoMiddle, g2, now.middle), seen (intoBoost, g4, now.boost), seen (intoThird, g5, now.third) };
    reset (c, lead);
}

void QuadChannel::reset (const Controls& c, bool lead)
{
    change (c, lead);
    setLead (wantedShare);
    untilShare = 0;
    forAll ([] (auto& section) { section.refresh(); section.reset(); });
    now = resting;
}

Pair QuadChannel::process (Pair in)
{
    if (! juce::exactlyEqual (share, wantedShare) && untilShare-- <= 0)
    {
        untilShare = shareInterval - 1;
        setLead (juce::jlimit (0.0, 1.0, share + (wantedShare > share ? shareStep : -shareStep)));
        middle.refresh();
        boost.refresh();
        third.refresh();
    }

    const auto high = Pair (supply);
    const auto g2 = input.process ({ in, high, now.middle.cathode, now.middle.plate })[0];
    const auto afterMiddle = middle.process ({ g2, high, now.boost.cathode, now.boost.plate });
    const auto afterBoost = boost.process ({ afterMiddle[0], high, now.third.cathode, now.third.plate, afterMiddle[3] });
    const auto afterThird = third.process ({ afterBoost[0], high });
    const auto out = clip (equalizer.process ({ clip (afterThird[0]) })[0]);

    now.middle = { intoMiddle.cathode (g2, afterMiddle[1]), intoMiddle.plate (g2, afterMiddle[2]) };
    now.boost = { intoBoost.cathode (afterMiddle[0], afterBoost[1]), intoBoost.plate (afterMiddle[0], afterBoost[2]) };
    now.third = { intoThird.cathode (afterBoost[0], afterThird[1]), intoThird.plate (afterBoost[0], afterThird[2]) };
    return out;
}
}
