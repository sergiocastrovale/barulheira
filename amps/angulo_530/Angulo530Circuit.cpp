#include "Angulo530Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12;                             // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double closed = 100.0, opened = 1.0e10;
constexpr double high = 280.0;
constexpr double mostOutput = 6.1;                                  // of the op amp with its trimmer fully up
constexpr double opAmpVolts = 10.5;                                 // it has 24 volts, and comes that far from their middle
constexpr int relayInterval = 64;                                   // steps between two updates while the relays move

double relay (double on)                    { return opened * std::pow (closed / opened, on); }
}

Angulo530Circuit::Angulo530Circuit()
    : front (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      back (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Zeners (opAmpVolts * 1.5 / 7.2), TwoNinety::gridDevice())
{
    drawFront();
    drawBack();
    front.highVoltage = back.highVoltage = true;
}

void Angulo530Circuit::drawFront()
{
    auto& n = front.net;
    const auto grid1 = n.input(), supply = n.input(), third = n.input(), fourth = n.input();
    const auto rail = n.node(), cathode1 = n.node(), plate1 = n.node(), after1 = n.node();
    n.resistor (supply, rail, 2.2e3);
    n.capacitor (rail, n.ground, 22.0e-6);
    n.resistor (rail, plate1, 100.0e3);
    n.resistor (cathode1, n.ground, 1.5e3);
    n.capacitor (cathode1, n.ground, 22.0e-6);
    n.capacitor (plate1, after1, 47.0e-9);
    n.resistor (after1, n.ground, 2.2e6);

    // The way of clean and crunch: tone controls, then the knob Clean
    const auto top = n.node(), wiper = n.node(), low = n.node(), slope = n.node(), foot = n.node(), before = n.node(), quiet = n.node(), afterClean = n.node();
    n.capacitor (after1, top, 1.0e-9);
    n.resistor (after1, slope, 100.0e3);
    n.capacitor (slope, low, 22.0e-9);
    n.capacitor (slope, foot, 47.0e-9);
    trebleTop = n.resistor (top, wiper, 125.0e3);
    trebleBottom = n.resistor (wiper, low, 125.0e3);
    bass = n.resistor (low, foot, 100.0e3);
    middle = n.resistor (foot, n.ground, 5.0e3);
    n.resistor (wiper, before, 47.0e3);
    n.resistor (before, quiet, 47.0e3);
    cleanTop = n.resistor (quiet, afterClean, 500.0e3);
    cleanBottom = n.resistor (afterClean, n.ground, 500.0e3);
    const auto edge = n.node();
    n.capacitor (before, edge, 220.0e-12);
    brightSwitch = n.resistor (edge, afterClean, opened);

    // The way of the lead sounds: the knob Lead, then the second tube
    const auto grid2 = n.node(), cathode2 = n.node(), plate2 = n.node(), afterLead = n.node();
    leadTop = n.resistor (after1, grid2, 500.0e3);
    leadBottom = n.resistor (grid2, n.ground, 500.0e3);
    n.capacitor (grid2, plate2, gridToPlate);
    n.resistor (rail, plate2, 100.0e3);
    n.resistor (cathode2, n.ground, 1.0e3);
    n.capacitor (cathode2, n.ground, 22.0e-6);
    n.capacitor (plate2, afterLead, 47.0e-9);
    n.resistor (afterLead, n.ground, 2.2e6);

    // RE4 grounds the way that is off. What follows is only there as a load.
    cleanToGround = n.resistor (afterClean, n.ground, opened);
    leadToGround = n.resistor (afterLead, n.ground, opened);
    n.resistor (afterClean, third, 220.0e3);
    n.resistor (afterLead, third, 220.0e3);
    cleanPast = n.resistor (afterClean, fourth, opened);
    leadPast = n.resistor (afterLead, fourth, opened);
    n.port (grid1, cathode1);
    n.port (plate1, cathode1);
    n.port (grid2, cathode2);
    n.port (plate2, cathode2);
    n.output (afterClean);
    n.output (afterLead);
}

void Angulo530Circuit::drawBack()
{
    auto& n = back.net;
    const auto cleanIn = n.input(), leadIn = n.input(), supply = n.input(), nextCathode = n.input(), nextPlate = n.input();
    const auto grid1 = n.node(), cathode1 = n.node(), plate1 = n.node(), after1 = n.node(), grid2 = n.node(), cathode2 = n.node(), plate2 = n.node(), after2 = n.node();
    n.resistor (cleanIn, grid1, 220.0e3);
    n.resistor (leadIn, grid1, 220.0e3);
    n.resistor (grid1, n.ground, 470.0e3);
    n.capacitor (grid1, plate1, gridToPlate);
    n.resistor (supply, plate1, 330.0e3);
    n.resistor (cathode1, n.ground, 1.0e3);
    n.capacitor (plate1, after1, 47.0e-9);
    n.resistor (after1, n.ground, 10.0e6);

    // RE2 and RE4 choose what goes into the 330 kilohms in front of the last tube
    cleanStraight = n.resistor (cleanIn, grid2, opened);
    leadStraight = n.resistor (leadIn, grid2, opened);
    throughTube = n.resistor (after1, grid2, 330.0e3);
    n.resistor (grid2, n.ground, 1.0e6);
    n.capacitor (grid2, plate2, gridToPlate);
    n.resistor (supply, plate2, 100.0e3);
    n.resistor (cathode2, n.ground, 1.0e3);
    n.capacitor (cathode2, n.ground, 22.0e-6);
    n.capacitor (plate2, after2, 47.0e-9);
    n.resistor (after2, n.ground, 1.0e6);

    const auto cleanWiper = n.node(), leadWay = n.node(), top = n.node(), wiper = n.node(), low = n.node(), slope = n.node(), foot = n.node();
    const auto cut = n.node(), leadWiper = n.node(), out = n.node();
    toClean = n.resistor (after2, cleanWiper, opened);              // RE3, 220 kilohms, Clean Volume
    toLead = n.resistor (after2, leadWay, opened);                  // RE3
    cleanVolume = n.resistor (cleanWiper, n.ground, 25.0e3);

    n.capacitor (leadWay, top, 1.0e-9);
    n.resistor (leadWay, slope, 100.0e3);
    n.capacitor (slope, low, 47.0e-9);
    n.capacitor (slope, foot, 47.0e-9);
    leadTrebleTop = n.resistor (top, wiper, 125.0e3);
    leadTrebleBottom = n.resistor (wiper, low, 125.0e3);
    leadBass = n.resistor (low, foot, 500.0e3);
    leadMiddle = n.resistor (foot, n.ground, 10.0e3);
    postTreble = n.resistor (wiper, cut, 500.0e3);
    n.capacitor (cut, n.ground, 10.0e-9);
    leadVolumeTop = n.resistor (wiper, leadWiper, 245.0e3);         // 220 kilohms, Lead Volume
    leadVolumeBottom = n.resistor (leadWiper, n.ground, 25.0e3);

    fromClean = n.resistor (cleanWiper, out, opened);               // RE7, 100 kilohms
    fromLead = n.resistor (leadWiper, out, opened);
    n.resistor (out, n.ground, 47.0e3);
    n.port (grid1, cathode1);
    n.port (plate1, cathode1);
    n.port (grid2, cathode2);
    n.port (plate2, cathode2);

    // The op amp with its trimmer, 1 and 4.7 kilohms, and the 1.5 kilohms of the power amp's switch at "line"
    const auto nextGrid = n.node();
    outputTop = n.resistor (n.copy (out, mostOutput), nextGrid, 1.0e4);
    outputBottom = n.resistor (nextGrid, n.ground, 1.5e3);
    n.port (nextGrid, n.ground);                                    // the limit of the op amp, seen from here
    TwoNinety::drawGrid (n, nextGrid, nextCathode, nextPlate);
    n.output (nextGrid);
    n.output (grid1);
    n.output (grid2);
}

void Angulo530Circuit::setRelays (Relays r)
{
    relays = r;
    const auto cleanOnly = juce::jmin (1.0 - r.lead, 1.0 - r.boost), leadOnly = juce::jmin (r.lead, 1.0 - r.boost);
    front.setOhms (cleanToGround, relay (r.lead));
    front.setOhms (leadToGround, relay (1.0 - r.lead));
    front.setOhms (cleanPast, 330.0e3 + relay (cleanOnly));
    front.setOhms (leadPast, 330.0e3 + relay (leadOnly));
    back.setOhms (cleanStraight, 330.0e3 + relay (cleanOnly));
    back.setOhms (leadStraight, 330.0e3 + relay (leadOnly));
    back.setOhms (throughTube, 330.0e3 + relay (r.boost));
    back.setOhms (toClean, 220.0e3 + cleanVolumeOhms + relay (1.0 - r.lead));
    back.setOhms (toLead, relay (r.lead));
    back.setOhms (fromClean, 100.0e3 + relay (1.0 - r.lead));
    back.setOhms (fromLead, 100.0e3 + relay (r.lead));
}

void Angulo530Circuit::change (const Controls& c)
{
    const auto& a = c.cleanChannel;
    front.setOhms (cleanTop, 1.0e6 * (1.0 - audioTaper (a.gain)));
    front.setOhms (cleanBottom, 1.0e6 * audioTaper (a.gain));
    front.setOhms (brightSwitch, c.bright ? closed : opened);
    front.setOhms (trebleTop, 250.0e3 * (1.0 - a.treble));
    front.setOhms (trebleBottom, 250.0e3 * a.treble);
    front.setOhms (bass, 250.0e3 * audioTaper (a.bass));
    front.setOhms (middle, 10.0e3 * audioTaper (a.middle));
    cleanVolumeOhms = 50.0e3 * (1.0 - a.volume);
    back.setOhms (cleanVolume, 50.0e3 * a.volume);

    const auto& b = c.leadChannel;
    front.setOhms (leadTop, 1.0e6 * (1.0 - audioTaper (b.gain)));
    front.setOhms (leadBottom, 1.0e6 * audioTaper (b.gain));
    back.setOhms (leadTrebleTop, 250.0e3 * (1.0 - b.treble));
    back.setOhms (leadTrebleBottom, 250.0e3 * b.treble);
    back.setOhms (leadBass, 1.0e6 * audioTaper (b.bass));
    back.setOhms (leadMiddle, 20.0e3 * b.middle);
    back.setOhms (postTreble, 1.0e6 * audioTaper (c.postTreble));
    back.setOhms (leadVolumeTop, 220.0e3 + 50.0e3 * (1.0 - audioTaper (b.volume)));
    back.setOhms (leadVolumeBottom, 50.0e3 * audioTaper (b.volume));

    // Two resistors that act like the amplifier with its divider
    constexpr auto source = 5.7e3 * 1.5e3 / 7.2e3;
    const auto share = 1.5 / 7.2 * (1.1 + 5.0 * c.output) / mostOutput;
    back.setOhms (outputTop, source / share);
    back.setOhms (outputBottom, source / (1.0 - share));

    wanted = { c.sound >= lowLead ? 1.0 : 0.0, c.sound == crunch || c.sound == highLead ? 1.0 : 0.0 };
    setRelays (relays);
}

void Angulo530Circuit::setControls (const Controls& c)
{
    change (c);
    front.refresh();
    back.refresh();
    power.setControls (c.powerPresence, c.speaker);
}

void Angulo530Circuit::setTolerance (double volts)
{
    front.tolerance = back.tolerance = volts;
}

void Angulo530Circuit::prepare (double rate, const Controls& c)
{
    relayStep = relayInterval / (0.01 * rate);
    fadeStep = 1.0 / (0.005 * rate);
    silence = (int) (0.04 * rate);
    change (c);
    setRelays (wanted);
    setTolerance (1.0e-9);

    const auto zero = Pair (0.0);
    now = { zero, zero };
    auto entry = zero;
    power.prepare (rate, zero);
    for (int round = 0; round < 40; ++round)
    {
        const auto ways = front.prepare (rate, { zero, Pair (high), now.third, now.fourth });
        const auto behind = back.prepare (rate, { ways[0], ways[1], Pair (high), power.getFirstTube().cathode, power.getFirstTube().plate });
        entry = behind[0];
        now = { behind[1], behind[2] };
    }

    power.prepare (rate, entry);
    resting = now;
    setTolerance (2.0e-3);
    reset (c);
}

void Angulo530Circuit::reset (const Controls& c)
{
    change (c);
    setRelays (wanted);
    setControls (c);
    front.reset();
    back.reset();
    power.reset();
    untilRelays = 0;
    loudness = 1.0;
    silentFor = 0;
    now = resting;
}

Pair Angulo530Circuit::process (Pair in)
{
    const auto moving = ! juce::exactlyEqual (relays.lead, wanted.lead) || ! juce::exactlyEqual (relays.boost, wanted.boost);
    if (moving)
        silentFor = silence;
    else if (silentFor > 0)
        --silentFor;

    loudness = silentFor > 0 ? juce::jmax (0.0, loudness - fadeStep) : juce::jmin (1.0, loudness + fadeStep);
    if (moving && loudness <= 0.0 && untilRelays-- <= 0)
    {
        untilRelays = relayInterval - 1;
        const auto towards = [this] (double from, double to) { return to > from ? juce::jmin (to, from + relayStep) : juce::jmax (to, from - relayStep); };
        setRelays ({ towards (relays.lead, wanted.lead), towards (relays.boost, wanted.boost) });
        front.refresh();
        back.refresh();
    }

    const auto ways = front.process ({ in, Pair (high), now.third, now.fourth });
    const auto& next = power.getFirstTube();
    const auto behind = back.process ({ ways[0], ways[1], Pair (high), next.cathode, next.plate });
    now = { behind[1], behind[2] };
    return power.process (behind[0] * Pair (loudness));
}
}
