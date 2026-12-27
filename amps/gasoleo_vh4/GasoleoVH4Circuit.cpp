#include "GasoleoVH4Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr int glideInterval = 64;                                   // steps between two updates of the tone controls while a channel is switched

constexpr NextGrid v1bGrid { 0.0, 60.0 }, v2bGrid { 0.0, 55.0 }, v2aGrid { 0.0, 55.0 }, v4aGrid { 0.27, 45.0 },
                   v6aGrid { 0.27, 40.0 }, v7Grid { 0.55, 25.0 };
constexpr StrongFeedback fromSpeaker { { -0.8 }, 0.3 };

/** The drawing has no data for the original. These are measurements of a Hammond 1750U, sold for amps with four EL34. The
    capacitance is an estimate. */
constexpr OutputTransformer transformer { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** Behind Volume: 56 kilohms for One, 680 for the others. Those of the channels that are off lead to ground. */
constexpr std::array<double, 4> mix { 56.0e3, 680.0e3, 680.0e3, 680.0e3 };

/** The tube behind a grid: 120 kilohms at the plate, a resistor and maybe a capacitor at the cathode. */
struct Nodes { int cathode, plate; };

Nodes tube (Netlist& n, int grid, int high, double cathodeOhms, double cathodeFarads)
{
    const Nodes t { n.node(), n.node() };
    n.resistor (high, t.plate, 120.0e3);
    n.resistor (t.cathode, n.ground, cathodeOhms);
    if (cathodeFarads > 0.0)
        n.capacitor (t.cathode, n.ground, cathodeFarads);
    n.port (grid, t.cathode);
    n.port (t.plate, t.cathode);
    return t;
}

/** The grid that a section ends at. */
void nextGrid (Netlist& n, const NextGrid& next, int grid, int cathode, int plate)
{
    n.capacitor (grid, plate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (grid, cathode, grid, n.ground);
}
}

GasoleoVH4Circuit::GasoleoVH4Circuit()
    : first (Triode (TriodeType::ecc83()), v2bGrid.device (TriodeType::ecc83()), v2aGrid.device (TriodeType::ecc83()), v1bGrid.device (TriodeType::ecc83())),
      fourth (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83())),
      gain (Triode (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v4aGrid.device (TriodeType::ecc83())),
      send (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v6aGrid.device (TriodeType::ecc83())),
      back (Triode (TriodeType::ecc83()), v7Grid.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::el34(), 2.0),
      output (PentodeType::el34(), 2.0),
      supply ({ { { 40.0, 0.0, 100.0e-6 },              // mains transformer
                  { 140.0, 12.0, 100.0e-6 },            // choke
                  { 4.7e3, 0.0, 100.0e-6 },
                  { 1.0e3, 0.0, 100.0e-6 } } }, 463.0)
{
    drawFirst();
    drawTubes();
    drawTone();
    drawPower();
}

void GasoleoVH4Circuit::drawFirst()
{
    auto& n = first.net;
    const auto in = n.input(), high = n.input(), grid3a = n.input();
    const std::array<Nodes, 3> next { Nodes { n.input(), n.input() }, { n.input(), n.input() }, { n.input(), n.input() } };
    const auto v1a = tube (n, in, high, 2.2e3, 47.0e-6);            // R3, R2, C2

    // One
    const auto a = n.node(), b = n.node(), c = n.node(), d = n.node(), behind = n.node();
    n.capacitor (v1a.plate, a, 220.0e-9);                           // C3
    n.resistor (a, b, 470.0e3);                                     // R4
    n.capacitor (a, b, 2.2e-9);                                     // C4
    n.resistor (b, n.ground, 220.0e3);                              // R7
    n.resistor (b, c, 470.0e3);                                     // R5
    n.capacitor (b, c, 220.0e-12);                                  // C5
    n.resistor (c, d, 470.0e3);                                     // R6
    n.capacitor (c, d, 220.0e-12);                                  // C6
    n.capacitor (a, behind, 68.0e-12);                              // C7
    bright1 = n.resistor (behind, d, 10.0e6);
    gains[0] = n.resistor (d, n.ground, 250.0e3);
    n.resistor (d, grid3a, 470.0e3);                                // R26

    // Two
    const auto e = n.node(), grid2b = n.node();
    n.capacitor (v1a.plate, e, 10.0e-9);                            // C8
    n.resistor (e, n.ground, 220.0e3);                              // R8
    n.resistor (e, grid2b, 3.3e6);                                  // R9
    n.capacitor (e, grid2b, 680.0e-12);                             // C9
    gains[1] = n.resistor (grid2b, n.ground, 250.0e3);
    nextGrid (n, v2bGrid, grid2b, next[0].cathode, next[0].plate);

    // Three
    const auto f = n.node(), g = n.node(), grid2a = n.node();
    n.capacitor (v1a.plate, f, 1.0e-9);                             // C13
    n.resistor (f, g, 220.0e3);                                     // R14
    gains[2] = n.resistor (g, n.ground, 250.0e3);
    n.resistor (g, grid2a, 47.0e3);                                 // R21
    n.resistor (grid2a, n.ground, 3.3e6);                           // R22
    nextGrid (n, v2aGrid, grid2a, next[1].cathode, next[1].plate);

    // Four
    const auto h = n.node(), grid1b = n.node();
    n.capacitor (v1a.plate, h, 1.0e-9);                             // C14
    n.resistor (h, grid1b, 220.0e3);                                // R15
    n.resistor (grid1b, n.ground, 220.0e3);                         // R16
    gains[3] = n.resistor (grid1b, n.ground, 250.0e3);
    nextGrid (n, v1bGrid, grid1b, next[2].cathode, next[2].plate);

    n.output (d);
    n.output (grid2b);
    n.output (grid2a);
    n.output (grid1b);
}

void GasoleoVH4Circuit::drawTubes()
{
    {
        auto& n = fourth.net;
        const auto grid = n.input(), high = n.input(), grid3a = n.input();
        const auto v1b = tube (n, grid, high, 3.3e3, 1.0e-6);       // R18, R17, C15
        const auto after = n.node(), middleOf = n.node(), grid2a = n.node(), behind = n.node();
        n.capacitor (v1b.plate, after, 2.2e-9);                     // C16
        n.resistor (after, middleOf, 470.0e3);                      // R19
        n.resistor (middleOf, n.ground, 220.0e3);                   // R20
        n.resistor (middleOf, grid2a, 47.0e3);                      // R21
        n.resistor (grid2a, n.ground, 3.3e6);                       // R22

        const Nodes v2a { n.node(), n.node() };
        n.resistor (high, v2a.plate, 120.0e3);                      // R24
        n.resistor (v2a.cathode, n.ground, 680.0);                  // R23
        n.capacitor (v2a.cathode, n.ground, 1.0e-6);                // C17
        n.capacitor (grid2a, v2a.plate, gridToPlate);
        n.capacitor (grid2a, v2a.cathode, gridToCathode);
        n.port (grid2a, v2a.cathode);
        n.port (v2a.plate, v2a.cathode);
        n.capacitor (v2a.plate, behind, 4.7e-9);                    // C18
        n.resistor (behind, n.ground, 500.0e3);                     // R24, R25
        n.resistor (behind, grid3a, 470.0e3);                       // R26
        n.output (behind);
        n.output (v1b.cathode);
        n.output (v1b.plate);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), grid3a = n.input();
        const auto v2b = tube (n, grid, high, 680.0, 1.0e-6);       // R11, R10, C10
        const auto after = n.node(), behind = n.node(), joined = n.node();
        n.capacitor (v2b.plate, after, 4.7e-9);                     // C11
        n.resistor (after, joined, 470.0e3);                        // R12
        n.capacitor (after, behind, 470.0e-12);                     // C12
        bright2 = n.resistor (behind, joined, 10.0e6);
        n.resistor (joined, n.ground, 500.0e3);                     // R13, R25
        n.resistor (joined, grid3a, 470.0e3);                       // R26
        n.output (joined);
        n.output (v2b.cathode);
        n.output (v2b.plate);
    }

    {
        auto& n = gain.net;
        const auto grid = n.input(), high = n.input(), grid3a = n.input();
        const auto v2a = tube (n, grid, high, 680.0, 1.0e-6);       // R24, R23, C17
        const auto after = n.node();
        n.capacitor (v2a.plate, after, 4.7e-9);                     // C18
        n.resistor (after, n.ground, 500.0e3);                      // R24, R25
        n.resistor (after, grid3a, 470.0e3);                        // R26
        n.output (after);
        n.output (v2a.cathode);
        n.output (v2a.plate);
    }

    {
        auto& n = send.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto v4a = tube (n, grid, high, 640.0, 0.0);
        const auto follower = n.node(), out = n.node(), jack = n.node(), grid6a = n.node();
        n.resistor (follower, n.ground, 120.0e3);
        n.capacitor (follower, out, 220.0e-9);
        n.resistor (out, jack, 100.0e3);
        n.resistor (jack, n.ground, 4.7e3);
        n.capacitor (jack, grid6a, 47.0e-9);
        n.resistor (grid6a, n.ground, 1.0e6);
        n.port (v4a.plate, follower);
        n.port (high, follower);
        nextGrid (n, v6aGrid, grid6a, nextCathode, nextPlate);
        n.output (grid6a);
        n.output (v4a.cathode);
        n.output (v4a.plate);
    }

    {
        auto& n = back.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto v6a = tube (n, grid, high, 680.0, 0.0);
        const auto after = n.node(), joined = n.node(), grid7 = n.node();
        n.capacitor (v6a.plate, after, 0.1e-6);
        n.resistor (after, joined, 220.0e3);
        n.resistor (joined, n.ground, 220.0e3);                     // the way to the parallel loop, whose knob is at zero
        master = n.resistor (joined, n.ground, 1.0e6);
        n.capacitor (joined, grid7, 22.0e-9);                       // C1
        n.resistor (grid7, tail, 1.0e6);                            // R2
        nextGrid (n, v7Grid, grid7, nextCathode, nextPlate);
        n.output (grid7);
        n.output (v6a.cathode);
        n.output (v6a.plate);
    }
}

/** V3 drives the tone controls of all channels at once. Those of the one that is on are drawn with their knobs. The other three
    are only a load, drawn as one, with their knobs in the middle. */
void GasoleoVH4Circuit::drawTone()
{
    auto& n = tone.net;
    const auto before3a = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
    const auto grid = n.node();
    n.resistor (before3a, grid, 470.0e3);                           // R26
    const auto v3a = tube (n, grid, high, 680.0, 2.2e-6);           // R28, R27, C19
    n.capacitor (grid, v3a.plate, gridToPlate);
    n.capacitor (grid, v3a.cathode, gridToCathode);
    const auto follower = n.node(), bus = n.node(), corner = n.node();
    n.resistor (follower, n.ground, 120.0e3);                       // R29
    n.capacitor (follower, bus, 220.0e-9);                          // C20
    n.resistor (bus, n.ground, 1.0e6);                              // R30
    n.capacitor (bus, corner, 10.0e-9);                             // C20 again
    n.resistor (corner, n.ground, 47.0e3);                          // R31
    n.port (v3a.plate, follower);
    n.port (high, follower);

    {
        const auto top = n.node(), upper = n.node(), wiper = n.node(), lower = n.node(), slope = n.node(), foot = n.node();
        n.resistor (bus, top, 10.0e3);                              // R40
        n.capacitor (top, upper, 560.0e-12);                        // C27
        trebleTop = n.resistor (upper, wiper, 110.0e3);
        trebleBottom = n.resistor (wiper, lower, 110.0e3);
        n.resistor (top, slope, 39.0e3);                            // R41
        n.capacitor (slope, lower, 22.0e-9);                        // C28
        bass = n.resistor (lower, foot, 1.0e6);
        n.capacitor (slope, foot, 22.0e-9);                         // C29
        middle = n.resistor (foot, n.ground, 22.0e3);

        const auto loud = n.node(), volume = n.node(), grid4a = n.node();
        n.resistor (wiper, loud, 470.0e3);                          // R42
        volumeTop = n.resistor (loud, volume, 235.0e3);
        volumeBottom = n.resistor (volume, n.ground, 235.0e3);
        mixOwn = n.resistor (volume, grid4a, 680.0e3);              // R43
        mixOthers = n.resistor (grid4a, n.ground, 48.0e3);          // R35, R39, R47
        nextGrid (n, v4aGrid, grid4a, nextCathode, nextPlate);
        n.output (grid4a);
    }

    {
        const auto top = n.node(), upper = n.node(), lower = n.node(), slope = n.node(), foot = n.node();
        n.resistor (bus, top, 10.0e3 / 3.0);
        n.capacitor (top, upper, 3.0 * 560.0e-12);
        n.resistor (upper, lower, 220.0e3 / 3.0);
        n.resistor (top, slope, 39.0e3 / 3.0);
        n.capacitor (slope, lower, 3.0 * 22.0e-9);
        n.resistor (lower, foot, 150.0e3 / 3.0);
        n.capacitor (slope, foot, 3.0 * 22.0e-9);
        n.resistor (foot, n.ground, 11.0e3 / 3.0);
    }

    n.output (grid);
}

void GasoleoVH4Circuit::drawPower()
{
    // Two power tubes a side put 30.4 pF at each stopper, and 2.2 pF from there to the anodes. The bias gives the current that Diezel wants.
    inverter.draw ({ 120.0e3, 100.0e3, 680.0, 10.0e3, 1.0e6, 4.7e3, 0.0, 100.0e-9, 22.0e-9, 220.0e3, 10.0e3 / 2.0, 100.0e-12 + 17.0e-12, -41.0, fromSpeaker, 1.0e6 });
    auto& n = inverter.section.net;
    const auto feed = n.node(), presenceTop = n.node(), presenceWiper = n.node(), deepTop = n.node(), coil = n.node();
    n.capacitor (inverter.winding, feed, 100.0e-9);                 // C6
    n.resistor (feed, inverter.foot, 22.0e3);                       // R18
    n.capacitor (inverter.foot, presenceTop, 0.1e-6);               // C7. The drawing says 1 uF, which would be no treble control
    n.resistor (presenceTop, presenceWiper, 680.0);                 // R20
    presence = n.resistor (presenceWiper, n.ground, 11.0e3);
    n.capacitor (inverter.foot, deepTop, 2.2e-6);                   // C7 again
    deep = n.resistor (deepTop, coil, 11.0e3);
    n.inductor (coil, n.ground, 0.5);                               // L1

    first.highVoltage = fourth.highVoltage = second.highVoltage = gain.highVoltage = tone.highVoltage = send.highVoltage = back.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, builtWith, 1.0e3 / 2.0);              // R12, R13, R16, R17
}

void GasoleoVH4Circuit::change (const Controls& c)
{
    for (size_t i = 0; i < gains.size(); ++i)
        first.setOhms (gains[i], juce::jmax (1.0, 250.0e3 * audioTaper (c.channels[i].gain)));

    first.setOhms (bright1, c.bright[0] ? 1.0 : 10.0e6);
    second.setOhms (bright2, c.bright[1] ? 1.0 : 10.0e6);
    back.setOhms (master, juce::jmax (1.0, 1.0e6 * audioTaper (c.master)));
    inverter.section.setOhms (presence, 22.0e3 * (1.0 - c.presence));
    inverter.section.setOhms (deep, 22.0e3 * (1.0 - c.deep));

    if (const auto next = (size_t) juce::jlimit (0, 3, c.channel); std::exchange (channel, next) != next)
    {
        before = shown;
        glide = 0.0;
    }

    const auto& k = c.channels[channel];
    auto others = 0.0;
    for (size_t i = 0; i < mix.size(); ++i)
        others += i == channel ? 0.0 : 1.0 / mix[i];

    wanted = { k.treble, k.middle, audioTaper (k.bass), audioTaper (k.volume), std::log (mix[channel]), -std::log (others) };
    setTone (glide);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void GasoleoVH4Circuit::setTone (double progress)
{
    glide = progress;
    const auto at = [&] (double Stack::* value) { return before.*value + (wanted.*value - before.*value) * progress; };
    shown = { at (&Stack::treble), at (&Stack::middle), at (&Stack::bass), at (&Stack::volume), at (&Stack::own), at (&Stack::others) };
    tone.setOhms (trebleTop, 220.0e3 * (1.0 - shown.treble));
    tone.setOhms (trebleBottom, 220.0e3 * shown.treble);
    tone.setOhms (middle, 22.0e3 * shown.middle);
    tone.setOhms (bass, 1.0e6 * shown.bass);
    tone.setOhms (volumeTop, 470.0e3 * (1.0 - shown.volume));
    tone.setOhms (volumeBottom, 470.0e3 * shown.volume);
    tone.setOhms (mixOwn, std::exp (shown.own));
    tone.setOhms (mixOthers, std::exp (shown.others));
}

void GasoleoVH4Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    second.refresh();
    tone.refresh();
    back.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

Supply<4>::Volts GasoleoVH4Circuit::getDraws() const
{
    // V6b, of the parallel loop, does the same as V6a at rest. V2a is drawn twice, and one of the two always rests.
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(),
             first.portCurrent (1) + fourth.portCurrent (1) + fourth.portCurrent (3) - v2aAtRest + second.portCurrent (1) + gain.portCurrent (1) + tone.portCurrent (1) + tone.portCurrent (3)
                 + send.portCurrent (1) + send.portCurrent (3) + back.portCurrent (1) * Pair (2.0) };
}

void GasoleoVH4Circuit::setTolerance (double signal, double power)
{
    forAll ([&] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    output.section.tolerance = power;
}

void GasoleoVH4Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    levelStep = 1.0 / (0.01 * rate);
    awakeFor = (int) (0.3 * rate);
    glide = 1.0;
    change (c);
    setTone (1.0);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto before3a = zero, before3aTwo = zero, before3aThree = zero, before3aFour = zero, g3a = zero, g2b = zero, g2Three = zero, g1b = zero, g4a = zero, g6a = zero, g7 = Pair (33.0);
    Tube v1b { Pair (1.5), Pair (200.0) }, v2b = v1b, v2a = v1b, v4a = v1b, v6a = v1b, v7 { Pair (35.0), Pair (260.0) };
    auto tail = g7;
    Supply<4>::Volts draws { Pair (0.14), Pair (0.015), Pair (3.0e-3), Pair (13.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);
    const auto seen = [] (const NextGrid& next, Pair grid, Tube t) { return Tube { next.cathode (grid, t.cathode), next.plate (grid, t.plate) }; };
    const auto look = [&]
    {
        now = { seen (v1bGrid, g1b, v1b), seen (v2bGrid, g2b, v2b), seen (v2aGrid, g2Three, v2a), seen (v4aGrid, g4a, v4a), seen (v6aGrid, g6a, v6a), seen (v7Grid, g7, v7), tail, zero, g3a, {} };
    };

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        look();
        const auto after1a = first.prepare (rate, { zero, v[early], g3a, now.v2b.cathode, now.v2b.plate, now.v2aThree.cathode, now.v2aThree.plate,
                                                    now.v1b.cathode, now.v1b.plate });
        before3a = after1a[0];
        g2b = after1a[1];
        g2Three = after1a[2];
        g1b = after1a[3];
        const auto after1b = fourth.prepare (rate, { g1b, v[early], g3a });
        before3aFour = after1b[0];
        const auto after2b = second.prepare (rate, { g2b, v[early], g3a });
        before3aTwo = after2b[0];
        const auto after2a = gain.prepare (rate, { g2Three, v[early], g3a });
        before3aThree = after2a[0];
        const auto after3 = tone.prepare (rate, { channel == 0 ? before3a : channel == 1 ? before3aTwo : channel == 2 ? before3aThree : before3aFour, v[early], now.v4a.cathode, now.v4a.plate });
        g4a = after3[0];
        g3a = after3[1];
        const auto after4 = send.prepare (rate, { g4a, v[early], now.v6a.cathode, now.v6a.plate });
        g6a = after4[0];
        const auto after6 = back.prepare (rate, { g6a, v[early], now.v7.cathode, now.v7.plate, tail });
        g7 = inverter.findGrid (rate, { g7, v[late], zero, zero }, tail - after6[0]);
        const auto after7 = inverter.section.prepare (rate, { g7, v[late], zero, zero });
        output.prepare (rate, after7[inverter.upper], after7[inverter.lower], v[anodes], v[screens]);

        v1b = { after1b[1], after1b[2] };
        v2b = { after2b[1], after2b[2] };
        v2a = { after2a[1], after2a[2] };
        v4a = { after4[1], after4[2] };
        v6a = { after6[1], after6[2] };
        v7 = { after7[inverter.cathode], after7[inverter.plate] };
        tail = after7[inverter.tail];

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        v2aAtRest = gain.portCurrent (1);
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    look();
    resting = now;
    setTolerance (2.0e-3, 5.0e-2);
    reset (c);
}

void GasoleoVH4Circuit::reset (const Controls& c)
{
    change (c);
    setTone (1.0);
    tone.refresh();
    untilGlide = 0;
    for (size_t i = 0; i < level.size(); ++i)
        level[i] = i == channel ? 1.0 : 0.0;

    awake = { channel == 3 ? awakeFor : 0, channel == 1 ? awakeFor : 0, channel == 2 ? awakeFor : 0 };
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

/** The relays take 10 ms here. The real amp is silent for a moment instead. */
void GasoleoVH4Circuit::moveChannels()
{
    if (glide < 1.0 && untilGlide-- <= 0)
    {
        untilGlide = glideInterval - 1;
        setTone (juce::jmin (1.0, glide + glideInterval * levelStep / 3.0));       // slower than the sound, else the next grid thumps
        tone.refresh();
    }

    for (size_t i = 0; i < level.size(); ++i)
        level[i] = i == channel ? juce::jmin (1.0, level[i] + levelStep) : juce::jmax (0.0, level[i] - levelStep);

    // Tubes that are not solved for a while rest, and draw the current of that.
    const auto stir = [&] (Sleeper which, bool needed, auto& section)
    {
        if (needed)
            awake[which] = awakeFor;
        else if (awake[which] > 0 && --awake[which] == 0)
        {
            section.reset();
            return true;
        }
        return false;
    };

    if (stir (v1bAwake, channel == 3, fourth))
        now.v1b = resting.v1b;
    if (stir (v2bAwake, channel == 1, second))
        now.v2b = resting.v2b;
    if (stir (v2aAwake, channel == 2, gain))
        now.v2aThree = resting.v2aThree;
}

Pair GasoleoVH4Circuit::process (Pair in)
{
    moveChannels();

    // Relays keep the channels that are off away from the grid of V3a. Without this it would talk to them.
    const auto grid3a = [&] (size_t i) { return level[i] > 0.0 ? now.grid3a : resting.grid3a; };

    const auto& v = supply.volts;
    const auto after1a = first.process ({ in, v[early], grid3a (0), now.v2b.cathode, now.v2b.plate, now.v2aThree.cathode, now.v2aThree.plate,
                                          now.v1b.cathode, now.v1b.plate });
    auto before3a = after1a[0] * Pair (level[0]);

    if (awake[v1bAwake] > 0)
    {
        const auto after1b = fourth.process ({ after1a[3], v[early], grid3a (3) });
        now.v1b = { v1bGrid.cathode (after1a[3], after1b[1]), v1bGrid.plate (after1a[3], after1b[2]) };
        before3a = before3a + after1b[0] * Pair (level[3]);
    }

    if (awake[v2bAwake] > 0)
    {
        const auto after2b = second.process ({ after1a[1], v[early], grid3a (1) });
        now.v2b = { v2bGrid.cathode (after1a[1], after2b[1]), v2bGrid.plate (after1a[1], after2b[2]) };
        before3a = before3a + after2b[0] * Pair (level[1]);
    }

    if (awake[v2aAwake] > 0)
    {
        const auto after2a = gain.process ({ after1a[2], v[early], grid3a (2) });
        now.v2aThree = { v2aGrid.cathode (after1a[2], after2a[1]), v2aGrid.plate (after1a[2], after2a[2]) };
        before3a = before3a + after2a[0] * Pair (level[2]);
    }

    const auto after3 = tone.process ({ before3a, v[early], now.v4a.cathode, now.v4a.plate });
    const auto after4 = send.process ({ after3[0], v[early], now.v6a.cathode, now.v6a.plate });
    const auto after6 = back.process ({ after4[0], v[early], now.v7.cathode, now.v7.plate, now.tail });
    const auto after7 = inverter.section.process ({ after6[0], v[late], now.feedback, Pair (0.0) });
    output.process (after7[inverter.upper], after7[inverter.lower], v[anodes], v[screens]);

    now.grid3a = after3[1];
    now.v4a = { v4aGrid.cathode (after3[0], after4[1]), v4aGrid.plate (after3[0], after4[2]) };
    now.v6a = { v6aGrid.cathode (after4[0], after6[1]), v6aGrid.plate (after4[0], after6[2]) };
    now.v7 = { v7Grid.cathode (after6[0], after7[inverter.cathode]), v7Grid.plate (after6[0], after7[inverter.plate]) };
    now.tail = after7[inverter.tail];
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after7[inverter.upper], after7[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

GasoleoVH4Circuit::Rest GasoleoVH4Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
