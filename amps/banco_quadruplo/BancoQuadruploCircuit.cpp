#include "BancoQuadruploCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, opened = 1.0e9;
constexpr double preampVolts = 450.0;                               // the preamp has its own supply, which nothing pulls down

constexpr NextGrid v14 { 0.0, 55.0 }, v22 { 0.0, 50.0 }, v1 { 0.0, 50.0 }, v3 { 0.5, 25.0 };
constexpr StrongFeedback fromSpeaker { { -0.2 }, 0.3 };

/** From each channel to the mixer, and what channel 2 sends to the reverb compared to channel 1: both in ohms. */
constexpr std::array<double, 2> channelOut { 2.2e6, 3.3e6 }, reverbSend { 330.0e3, 680.0e3 };
constexpr double reverbLeak = 475.0e3;

/** 2000 ohms, as for Mesa's other transformers for four 6L6GC. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.37e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** The Quad has two tanks of different lengths side by side. This is one spring of each. */
constexpr SpringTank::Type tanks { { 0.0290, 0.0411 }, 3.6, 0.155 };

/** Ends a section in front of the grid of the next tube. */
void drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
}
}

BancoQuadruploCircuit::BancoQuadruploCircuit()
    : join (v14.device (TriodeType::ecc83())),
      mix (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v22.device (TriodeType::ecc83())),
      last (Triode (TriodeType::ecc83()), v1.device (TriodeType::ecc83())),
      entry (Triode (TriodeType::ecc83()), v3.device (TriodeType::ecc83())),
      reverb ({ &TriodeType::ecc83(), reverbSend[0], 0.1e-6, reverbLeak, 3.4e3, 2.0e-9, 100.0e3, 1.5e3, 1.0e-6, 10.0e-9, closed, 250.0e3, true, 470.0e3, 0.47e-6, 22.0e3, tanks }),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 1.0),    // two of the four grids hang behind 220 kilohms and draw no current to speak of
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 220.0e-6 },             // mains transformer
                  { 230.0, 5.0, 30.0e-6 },              // choke
                  { 2.7e3, 0.0, 30.0e-6 } } }, 456.0)
{
    drawMixer();
    drawPower();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void BancoQuadruploCircuit::drawMixer()
{
    {
        auto& n = join.net;
        const auto in = n.input(), wet = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (in, after, 0.032e-6);                          // 0.047 and 0.1 uF
        n.resistor (after, n.ground, 1.0e6);
        n.resistor (after, n.ground, reverbSend[0] + reverbLeak);
        channelOhms = n.resistor (after, nextGrid, channelOut[0]);
        otherOhms = n.resistor (nextGrid, n.ground, channelOut[1]);
        wetOhms = n.resistor (wet, nextGrid, 330.0e3);
        n.resistor (nextGrid, n.ground, 150.0e3);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v14);
        n.output (nextGrid);
    }

    {
        auto& n = mix.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), below = n.node(), plate = n.node(), follower = n.node(), after = n.node(), send = n.node(), back = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 220.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 2.2e-6);
        n.capacitor (cathode, below, 15.0e-6);
        deepSwitch = n.resistor (below, n.ground, 1.0e6);
        n.resistor (follower, n.ground, 100.0e3);
        n.capacitor (follower, after, 0.22e-6);
        n.resistor (after, send, 22.0e3);
        n.resistor (send, n.ground, 10.0e3);
        n.resistor (send, back, 22.0e3);
        n.resistor (back, n.ground, 27.6e3);                       // the other output, with its switch as below
        n.resistor (back, nextGrid, 22.0e3);
        n.resistor (nextGrid, n.ground, 5.6e3);                     // switch at "line level"
        n.resistor (nextGrid, n.ground, 1.0e6);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v22);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = last.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), out = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 120.0e3);
        n.resistor (cathode, n.ground, 1.0e3);
        n.capacitor (cathode, n.ground, 2.2e-6);
        n.capacitor (plate, after, 0.1e-6);
        n.resistor (after, out, 10.0e3);
        outputOhms = n.resistor (out, n.ground, 50.0e3);
        n.resistor (out, nextGrid, 4.7e3);
        n.resistor (nextGrid, n.ground, 1.5e3);                     // switch of the power amp at "line"
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }
}

void BancoQuadruploCircuit::drawPower()
{
    {
        auto& n = entry.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), level = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 120.0e3);
        n.resistor (cathode, n.ground, 1.0e3);
        n.capacitor (cathode, n.ground, 15.0e-6);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, level, 22.0e3);
        n.resistor (level, n.ground, 250.0e3);                      // Level, fully up
        n.capacitor (level, nextGrid, 0.1e-6);
        n.resistor (nextGrid, tail, 150.0e3);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v3);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    // Two power tubes put 20 pF between the sides, the drawing 260 pF more.
    inverter.draw ({ 68.0e3, 100.0e3, 470.0 * 16.0 / 16.47, 22.0e3, 100.0e3, opened, 0.0, 0.1e-6, 0.1e-6, 200.0e3, 1.5e3, 277.0e-12, -52.0, fromSpeaker, 150.0e3 });
    {
        auto& n = inverter.section.net;
        const auto below = n.node(), turned = n.node(), first = n.node(), before = n.node(), fast = n.node();
        n.resistor (inverter.foot, below, 1.5e3);
        n.capacitor (below, n.ground, 0.047e-6);
        n.resistor (below, n.ground, 3.3e3);
        n.capacitor (inverter.winding, first, 0.1e-6);
        n.resistor (first, turned, 3.3e3);
        n.capacitor (first, turned, 3.0e-9);
        presence = n.resistor (turned, before, 125.0e3);
        n.resistor (before, inverter.foot, 56.0e3);
        n.resistor (before, fast, 15.0e3);
        n.capacitor (fast, inverter.foot, 5.0e-9);
    }

    output.draw (transformer, builtWith, 470.0 / 2.0);
}

/** Sets everything behind the channels for the one that is on now. */
void BancoQuadruploCircuit::turn()
{
    join.setOhms (channelOhms, channelOut[channel]);
    join.setOhms (otherOhms, channelOut[1 - channel]);
    join.setOhms (wetOhms, 330.0e3 + reverb.sourceOhms (wanted.reverb));
    mix.setOhms (deepSwitch, wanted.channels[channel].deep ? closed : 1.0e6);
    last.setOhms (outputOhms, 100.0e3 * audioTaper (wanted.output));
    inverter.section.setOhms (presence, 250.0e3 * audioTaper (wanted.presence));

    if (wanted.speaker != nullptr && std::exchange (speaker, wanted.speaker) != wanted.speaker)
        output.connect (*wanted.speaker);
}

void BancoQuadruploCircuit::refresh()
{
    join.refresh();
    mix.refresh();
    last.refresh();
    inverter.section.refresh();
    output.section.refresh();
    reverb.setKnob (wanted.reverb);
}

void BancoQuadruploCircuit::setControls (const Controls& c)
{
    wanted = c;
    if (channelOf (c.mode) == channel)                              // else the channel that is on fades out as it is
        channels[channel].setControls (c.channels[channel], leadIn (c.mode));

    turn();
    refresh();
}

Supply<3>::Volts BancoQuadruploCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), entry.portCurrent (1) + inverter.current() };
}

void BancoQuadruploCircuit::setTolerance (double signal, double power)
{
    join.tolerance = 0.25 * signal;                                 // its signals are the smallest
    mix.tolerance = last.tolerance = entry.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

void BancoQuadruploCircuit::prepare (double rate, const Controls& c)
{
    wanted = c;
    channel = channelOf (c.mode);
    supply.prepare (rate);
    turn();
    muteStep = 1.0 / (0.005 * rate);
    mutePause = (int) (0.03 * rate);
    for (size_t i = 0; i < channels.size(); ++i)
        channels[i].prepare (rate, c.channels[i], leadIn (c.mode));

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0), high = Pair (preampVolts);
    auto g14 = zero, g22 = zero, g1 = zero, g3 = Pair (65.0);
    now = { { Pair (1.5), Pair (217.0) }, { Pair (1.6), Pair (257.0) }, { Pair (1.6), Pair (242.0) }, { Pair (67.0), Pair (311.0) }, g3, zero, zero, {} };
    Supply<3>::Volts draws { Pair (0.12), Pair (0.012), Pair (4.5e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g14 = join.prepare (rate, { zero, zero, v14.cathode (g14, now.v14.cathode), v14.plate (g14, now.v14.plate) })[0];
        const auto mixed = mix.prepare (rate, { g14, high, v22.cathode (g22, now.v22.cathode), v22.plate (g22, now.v22.plate) });
        g22 = mixed[0];
        const auto after22 = last.prepare (rate, { g22, high, v1.cathode (g1, now.v1.cathode), v1.plate (g1, now.v1.plate) });
        g1 = after22[0];
        const auto after1 = entry.prepare (rate, { g1, v[late], v3.cathode (g3, now.v3.cathode), v3.plate (g3, now.v3.plate), now.tail });
        g3 = inverter.findGrid (rate, { g3, v[late], zero, zero }, now.tail - after1[0]);
        const auto after3 = inverter.section.prepare (rate, { g3, v[late], zero, zero });
        output.prepare (rate, after3[inverter.upper], after3[inverter.lower], v[anodes], v[screens]);

        now = { { mixed[1], mixed[2] }, { after22[1], after22[2] }, { after1[1], after1[2] }, { after3[inverter.cathode], after3[inverter.plate] }, after3[inverter.tail], zero, zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v14, g14, now.v14), seen (v22, g22, now.v22), seen (v1, g1, now.v1), seen (v3, g3, now.v3), now.tail, zero, zero, {} };
    reverb.prepare (rate, zero, high, high, c.reverb);
    reset (c);
}

void BancoQuadruploCircuit::reset (const Controls& c)
{
    wanted = c;
    channel = channelOf (c.mode);
    channels[channel].reset (c.channels[channel], leadIn (c.mode));
    turn();
    refresh();
    mute = 1.0;
    mutedFor = 0;
    join.reset();
    mix.reset();
    last.reset();
    entry.reset();
    inverter.section.reset();
    output.reset();
    reverb.reset();
    supply.reset();
    now = resting;
}

Pair BancoQuadruploCircuit::process (Pair in)
{
    if (const auto next = channelOf (wanted.mode); next != channel)
    {
        mute = juce::jmax (0.0, mute - muteStep);
        if (mute <= 0.0)
        {
            channel = next;
            channels[channel].reset (wanted.channels[channel], leadIn (wanted.mode));
            mutedFor = mutePause;
            turn();
            join.refresh();
            mix.refresh();
        }
    }
    else if (mutedFor > 0)
        --mutedFor;
    else
        mute = juce::jmin (1.0, mute + muteStep);

    const auto high = Pair (preampVolts);
    const auto& v = supply.volts;
    const auto heard = channels[channel].process (in) * Pair (mute);
    const auto g14 = join.process ({ heard, now.wet, now.v14.cathode, now.v14.plate })[0];
    const auto mixed = mix.process ({ g14, high, now.v22.cathode, now.v22.plate });
    const auto after22 = last.process ({ mixed[0], high, now.v1.cathode, now.v1.plate });
    const auto after1 = entry.process ({ after22[0], v[late], now.v3.cathode, now.v3.plate, now.tail });
    const auto after3 = inverter.section.process ({ after1[0], v[late], now.feedback, Pair (0.0) });
    output.process (after3[inverter.upper], after3[inverter.lower], v[anodes], v[screens]);

    now.v14 = { v14.cathode (g14, mixed[1]), v14.plate (g14, mixed[2]) };
    now.v22 = { v22.cathode (mixed[0], after22[1]), v22.plate (mixed[0], after22[2]) };
    now.v1 = { v1.cathode (after22[0], after1[1]), v1.plate (after22[0], after1[2]) };
    now.v3 = { v3.cathode (after1[0], after3[inverter.cathode]), v3.plate (after1[0], after3[inverter.plate]) };
    now.tail = after3[inverter.tail];
    constexpr auto lessForSecond = (reverbSend[0] + reverbLeak) / (reverbSend[1] + reverbLeak);
    now.wet = reverb.process (heard * Pair (channel == 0 ? 1.0 : lessForSecond), high, high);
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after3[inverter.upper], after3[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

BancoQuadruploCircuit::Rest BancoQuadruploCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
