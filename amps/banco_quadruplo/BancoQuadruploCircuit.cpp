#include "BancoQuadruploCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double closed = 1.0;
constexpr double preampVolts = 450.0;                               // the preamp has its own supply, which nothing pulls down

constexpr NextGrid v14 { 0.0, 55.0 }, v22 { 0.0, 50.0 };

/** From each channel to the mixer, and what channel 2 sends to the reverb compared to channel 1: both in ohms. */
constexpr std::array<double, 2> channelOut { 2.2e6, 3.3e6 }, reverbSend { 330.0e3, 680.0e3 };
constexpr double reverbLeak = 475.0e3;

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
      last (Triode (TriodeType::ecc83()), TwoNinety::gridDevice()),
      reverb ({ &TriodeType::ecc83(), reverbSend[0], 0.1e-6, reverbLeak, 3.4e3, 2.0e-9, 100.0e3, 1.5e3, 1.0e-6, 10.0e-9, closed, 250.0e3, true, 470.0e3, 0.47e-6, 22.0e3, tanks })
{
    drawMixer();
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
        TwoNinety::drawGrid (n, nextGrid, nextCathode, nextPlate);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }
}

/** Sets everything behind the channels for the one that is on now. */
void BancoQuadruploCircuit::turn()
{
    join.setOhms (channelOhms, channelOut[channel]);
    join.setOhms (otherOhms, channelOut[1 - channel]);
    join.setOhms (wetOhms, 330.0e3 + reverb.sourceOhms (wanted.reverb));
    mix.setOhms (deepSwitch, wanted.channels[channel].deep ? closed : 1.0e6);
    last.setOhms (outputOhms, 100.0e3 * audioTaper (wanted.output));
}

void BancoQuadruploCircuit::refresh()
{
    join.refresh();
    mix.refresh();
    last.refresh();
    reverb.setKnob (wanted.reverb);
    power.setControls (wanted.presence, wanted.speaker);
}

void BancoQuadruploCircuit::setControls (const Controls& c)
{
    wanted = c;
    if (channelOf (c.mode) == channel)                              // else the channel that is on fades out as it is
        channels[channel].setControls (c.channels[channel], leadIn (c.mode));

    turn();
    refresh();
}

void BancoQuadruploCircuit::setTolerance (double volts)
{
    join.tolerance = 0.25 * volts;                                  // its signals are the smallest
    mix.tolerance = last.tolerance = volts;
}

void BancoQuadruploCircuit::prepare (double rate, const Controls& c)
{
    wanted = c;
    channel = channelOf (c.mode);
    turn();
    muteStep = 1.0 / (0.005 * rate);
    mutePause = (int) (0.03 * rate);
    for (size_t i = 0; i < channels.size(); ++i)
        channels[i].prepare (rate, c.channels[i], leadIn (c.mode));

    // Every part rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0), high = Pair (preampVolts);
    auto g14 = zero, g22 = zero, g1 = zero;
    now = { { Pair (1.5), Pair (217.0) }, { Pair (1.6), Pair (257.0) }, zero };
    setTolerance (1.0e-9);
    power.prepare (rate, g1);

    for (int round = 0; round < 25; ++round)
    {
        g14 = join.prepare (rate, { zero, zero, v14.cathode (g14, now.v14.cathode), v14.plate (g14, now.v14.plate) })[0];
        const auto mixed = mix.prepare (rate, { g14, high, v22.cathode (g22, now.v22.cathode), v22.plate (g22, now.v22.plate) });
        g22 = mixed[0];
        const auto after22 = last.prepare (rate, { g22, high, power.getFirstTube().cathode, power.getFirstTube().plate });
        g1 = after22[0];
        now = { { mixed[1], mixed[2] }, { after22[1], after22[2] }, zero };
    }

    power.prepare (rate, g1);
    setTolerance (2.0e-3);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v14, g14, now.v14), seen (v22, g22, now.v22), zero };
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
    power.reset();
    reverb.reset();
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
    const auto& next = power.getFirstTube();
    const auto heard = channels[channel].process (in) * Pair (mute);
    const auto g14 = join.process ({ heard, now.wet, now.v14.cathode, now.v14.plate })[0];
    const auto mixed = mix.process ({ g14, high, now.v22.cathode, now.v22.plate });
    const auto after22 = last.process ({ mixed[0], high, next.cathode, next.plate });
    now.v14 = { v14.cathode (g14, mixed[1]), v14.plate (g14, mixed[2]) };
    now.v22 = { v22.cathode (mixed[0], after22[1]), v22.plate (mixed[0], after22[2]) };
    constexpr auto lessForSecond = (reverbSend[0] + reverbLeak) / (reverbSend[1] + reverbLeak);
    now.wet = reverb.process (heard * Pair (channel == 0 ? 1.0 : lessForSecond), high, high);
    return power.process (after22[0]);
}
}
