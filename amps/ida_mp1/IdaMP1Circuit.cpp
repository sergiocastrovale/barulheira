#include "IdaMP1Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double fetOn = 100.0, fetOff = 1.0e7;
constexpr double high = 238.0, negative = -15.0;                    // both are regulated
constexpr int voiceInterval = 64;                                   // steps between two updates while the voicing changes

constexpr NextGrid v2a { 0.0, 55.0 };

/** ADA aligns the unit so that OD1 at 10 amplifies 25 times. How far each knob reaches down is an estimate. */
constexpr double feedbackOhms = 30.0e3, mostGain = 25.0, od1Range = 40.0, od2Least = 500.0, od2Range = 66.0, masterRange = 40.0;

/** What the four filters pass on at the best frequency, and the resistor behind each. In the order bass, mid, treble, presence. */
constexpr std::array<double, 4> bandPeak { 1.0, 0.802, 0.963, 0.748 }, bandOhms { 620.0, 1.5e3, 620.0, 1.0e3 };
constexpr double bandAgainst = 5.1e3, open = 1.0e9;

double fromDb (double db)                   { return std::pow (10.0, db / 20.0); }
}

IdaMP1Circuit::IdaMP1Circuit()
    : input (Zeners (9.4), OutputLimit (-15.0, 15.0, 1.5)),
      front (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      back (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      equalizer (TwoNinety::gridDevice())
{
    draw();
    drawEqualizer();
    front.highVoltage = back.highVoltage = true;
}

void IdaMP1Circuit::draw()
{
    {
        auto& n = input.net;
        const auto in = n.input();
        const auto minus = n.node(), out = n.node(), before = n.node();
        od1 = n.resistor (in, minus, 1.2e3);                        // U5
        n.resistor (in, minus, 1.0e6);                              // R83
        n.resistor (minus, out, feedbackOhms);                      // R74, T2 in its middle
        n.capacitor (minus, out, 270.0e-12);                        // C32
        n.resistor (minus, before, 2.2e3);                          // R84
        n.port (before, out);                                       // D45 in a bridge of four diodes
        n.opAmp (n.ground, minus, out, 10.0e6);                     // U4
        n.output (out);
    }

    {
        auto& n = front.net;
        const auto in = n.input(), supply = n.input(), below = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto rail = n.node(), a = n.node(), b = n.node(), sent = n.node(), grid1 = n.node(), cathode1 = n.node(), plate1 = n.node();
        const auto foot = n.node(), slow1 = n.node(), fast1 = n.node(), after1 = n.node(), grid2 = n.node(), cathode2 = n.node(), plate2 = n.node();
        const auto slow2 = n.node(), after2 = n.node(), nextGrid = n.node();
        n.resistor (supply, rail, 10.0e3);                          // R4
        n.capacitor (rail, n.ground, 10.0e-6);                      // C8
        n.capacitor (in, a, 33.0e-9);                               // C31
        n.resistor (a, sent, 2.2e3);                                // R70
        n.resistor (a, b, 2.2e3);                                   // R69
        n.resistor (b, n.ground, 100.0e3);                          // R73
        n.capacitor (sent, b, 33.0e-9);                             // C29
        tight = n.resistor (b, n.ground, fetOff);                   // Q5
        n.resistor (sent, grid1, 10.0e3);                           // R8
        n.capacitor (grid1, plate1, gridToPlate);

        n.resistor (rail, plate1, 100.0e3);                         // R6
        n.resistor (cathode1, foot, 16.0e3);                        // R25
        n.capacitor (cathode1, fast1, 10.0e-9);                     // C15
        n.resistor (fast1, foot, 4.7e3);                            // R24
        n.capacitor (cathode1, slow1, 33.0e-6);                     // C16
        n.resistor (slow1, n.ground, 100.0e3);                      // R7
        bypass1 = n.resistor (slow1, n.ground, fetOff);             // Q3
        n.resistor (below, foot, 3.9e3);                            // R26
        n.capacitor (foot, n.ground, 33.0e-6);                      // C13

        n.capacitor (plate1, after1, 6.8e-9);                       // C10
        n.capacitor (after1, n.ground, 100.0e-12);                  // C11
        n.resistor (after1, grid2, 750.0e3);                        // R20
        n.resistor (grid2, n.ground, 270.0e3);                      // R21
        n.capacitor (grid2, plate2, gridToPlate);
        n.resistor (rail, plate2, 100.0e3);                         // R5
        n.resistor (cathode2, foot, 16.0e3);                        // R22
        n.capacitor (cathode2, foot, 2.7e-9);                       // C14
        n.capacitor (cathode2, slow2, 33.0e-6);                     // C12
        n.resistor (slow2, n.ground, 100.0e3);                      // R23
        bypass2 = n.resistor (slow2, n.ground, fetOff);             // Q4

        n.capacitor (plate2, after2, 6.8e-9);                       // C9
        n.resistor (after2, nextGrid, 510.0e3);                     // R19
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R18
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R43
        od2 = n.resistor (nextGrid, n.ground, 1.0e6);               // U3
        n.capacitor (nextGrid, nextPlate, v2a.capacitance (gridToPlate) + gridToCathode);
        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (rail);
    }

    {
        auto& n = back.net;
        const auto grid1 = n.input(), supply = n.input();
        const auto rail = n.node(), cathode1 = n.node(), plate1 = n.node(), after1 = n.node(), grid2 = n.node(), cathode2 = n.node(), plate2 = n.node();
        const auto after2 = n.node(), out = n.node();
        n.resistor (supply, rail, 10.0e3);                          // R1
        n.capacitor (rail, n.ground, 10.0e-6);                      // C2
        n.resistor (rail, plate1, 100.0e3);                         // R3
        n.resistor (cathode1, n.ground, 1.1e3);                     // R15
        n.capacitor (cathode1, n.ground, 33.0e-6);                  // C7
        n.capacitor (plate1, after1, 6.8e-9);                       // C3
        n.capacitor (after1, n.ground, 100.0e-12);                  // C4
        n.resistor (after1, grid2, 750.0e3);                        // R13
        n.resistor (grid2, n.ground, 270.0e3);                      // R14
        n.capacitor (grid2, plate2, gridToPlate);
        n.resistor (rail, plate2, 100.0e3);                         // R2
        n.resistor (cathode2, n.ground, 1.1e3);                     // R16
        n.capacitor (cathode2, n.ground, 33.0e-6);                  // C6
        n.capacitor (plate2, after2, 15.0e-9);                      // C5
        n.resistor (after2, out, 430.0e3);                          // R17
        n.resistor (out, n.ground, 50.0e3);                         // U13, the electronic Master
        n.port (grid1, cathode1);
        n.port (plate1, cathode1);
        n.port (grid2, cathode2);
        n.port (plate2, cathode2);
        n.output (out);
        n.output (cathode1);
        n.output (plate1);
    }
}

/** Every band goes to two amplifiers: at the first one it is taken away, at the second one it is added. */
void IdaMP1Circuit::drawEqualizer()
{
    auto& n = equalizer.net;
    const auto in = n.input(), nextCathode = n.input(), nextPlate = n.input();
    const auto first = n.node(), even = n.node(), second = n.node(), result = n.node();
    master = n.resistor (in, first, 10.0e3);                        // R256
    n.idealOpAmp (n.ground, first, even);                           // U18
    n.resistor (first, even, 5.1e3);                                // R147
    n.resistor (even, second, 5.1e3);                               // R149
    n.idealOpAmp (n.ground, second, result);                        // U13
    n.resistor (second, result, 6.8e3);                             // R148

    const auto bell = [&] (double into, double farads, double toGround, double around)
    {
        const auto a = n.node(), b = n.node();
        const auto out = n.copy (b, 2.0);
        n.resistor (even, a, into);
        n.capacitor (a, n.ground, farads);
        n.capacitor (a, b, farads);
        n.resistor (b, n.ground, toGround);
        n.resistor (out, a, around);
        return out;
    };

    const auto low = n.node(), edge = n.node(), top = n.node();
    n.resistor (even, low, 5.1e3);                                  // R168
    n.capacitor (low, n.ground, 0.1e-6);                            // C82
    n.capacitor (even, edge, 10.0e-9);                              // C84
    n.resistor (edge, n.ground, 5.1e3);                             // R167
    n.resistor (edge, top, 39.0e3);                                 // R166
    n.capacitor (top, n.ground, 390.0e-12);                         // C83

    const std::array<int, 4> bands { n.copy (low, 1.0), bell (11.3e3, 47.0e-9, 7.87e3, 8.2e3), bell (11.0e3, 10.0e-9, 9.1e3, 8.2e3), n.copy (top, 1.0) };
    for (size_t i = 0; i < bands.size(); ++i)
    {
        cut[i] = n.resistor (bands[i], first, open);
        boost[i] = n.resistor (bands[i], second, open);
    }

    const auto wiper = n.node(), nextGrid = n.node();
    outputTop = n.resistor (result, wiper, 25.0e3);                 // the knob beside the display
    outputBottom = n.resistor (wiper, n.ground, 25.0e3);
    n.resistor (n.copy (wiper, 1.0), nextGrid, 100.0 + 4.7e3);
    n.resistor (nextGrid, n.ground, 1.5e3);                         // the power amp's switch at "line"
    TwoNinety::drawGrid (n, nextGrid, nextCathode, nextPlate);
    n.output (nextGrid);
}

void IdaMP1Circuit::change (const Controls& c)
{
    input.setOhms (od1, feedbackOhms / mostGain * fromDb (od1Range * (1.0 - c.od1)));
    front.setOhms (od2, od2Least * fromDb (od2Range * c.od2));
    equalizer.setOhms (master, c.master > 0.0 ? 10.0e3 * fromDb (masterRange * (1.0 - c.master)) : open);
    equalizer.setOhms (outputTop, 50.0e3 * (1.0 - audioTaper (c.output)));
    equalizer.setOhms (outputBottom, 50.0e3 * audioTaper (c.output));

    const std::array<double, 4> decibels { c.bass, c.mid, c.treble, c.presence };
    for (size_t i = 0; i < decibels.size(); ++i)
    {
        const auto ohms = std::abs (decibels[i]) < 0.01 ? open : juce::jmax (bandOhms[i], bandAgainst * bandPeak[i] / (fromDb (std::abs (decibels[i])) - 1.0));
        equalizer.setOhms (boost[i], decibels[i] > 0.0 ? ohms : open);
        equalizer.setOhms (cut[i], decibels[i] < 0.0 ? ohms : open);
    }

    wantedVoice = c.clean ? 0.0 : 1.0;
}

void IdaMP1Circuit::setVoice (double amount)
{
    voice = amount;
    const auto ohms = fetOff * std::pow (fetOn / fetOff, voice);
    front.setOhms (tight, ohms);
    front.setOhms (bypass1, ohms);
    front.setOhms (bypass2, ohms);
}

void IdaMP1Circuit::setControls (const Controls& c)
{
    change (c);
    input.refresh();
    front.refresh();
    equalizer.refresh();
    power.setControls (c.powerPresence, c.speaker);
}

void IdaMP1Circuit::setTolerance (double volts)
{
    input.tolerance = front.tolerance = back.tolerance = equalizer.tolerance = volts;
}

void IdaMP1Circuit::prepare (double rate, const Controls& c)
{
    voiceStep = voiceInterval / (0.03 * rate);
    change (c);
    setVoice (wantedVoice);
    setTolerance (1.0e-9);

    const auto zero = Pair (0.0);
    auto grid = zero, last = zero;
    now = { Pair (1.2), Pair (140.0) };
    const auto quiet = input.prepare (rate, { zero })[0];
    for (int round = 0; round < 25; ++round)
    {
        grid = front.prepare (rate, { quiet, Pair (high), Pair (negative), v2a.cathode (grid, now.cathode), v2a.plate (grid, now.plate) })[0];
        const auto behind = back.prepare (rate, { grid, Pair (high) });
        now = { behind[1], behind[2] };
        last = behind[0];
    }

    power.prepare (rate, zero);
    const auto entry = equalizer.prepare (rate, { last, power.getFirstTube().cathode, power.getFirstTube().plate })[0];
    power.prepare (rate, entry);

    resting = { v2a.cathode (grid, now.cathode), v2a.plate (grid, now.plate) };
    setTolerance (2.0e-3);
    reset (c);
}

void IdaMP1Circuit::reset (const Controls& c)
{
    change (c);
    setVoice (wantedVoice);
    setControls (c);
    input.reset();
    front.reset();
    back.reset();
    equalizer.reset();
    power.reset();
    untilVoice = 0;
    now = resting;
}

Pair IdaMP1Circuit::process (Pair in)
{
    if (! juce::exactlyEqual (voice, wantedVoice) && untilVoice-- <= 0)
    {
        untilVoice = voiceInterval - 1;
        setVoice (wantedVoice > voice ? juce::jmin (wantedVoice, voice + voiceStep) : juce::jmax (wantedVoice, voice - voiceStep));
        front.refresh();
    }

    const auto driven = input.process ({ in })[0];
    const auto grid = front.process ({ driven, Pair (high), Pair (negative), now.cathode, now.plate })[0];
    const auto behind = back.process ({ grid, Pair (high) });
    now = { v2a.cathode (grid, behind[1]), v2a.plate (grid, behind[2]) };
    const auto& next = power.getFirstTube();
    return power.process (equalizer.process ({ behind[0], next.cathode, next.plate })[0]);
}
}
