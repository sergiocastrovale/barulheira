#include "Rendeiro100Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double toneOhms = 14.0e3;                                 // what the tone controls take from a master
constexpr double closed = 1.0, open = 1.0e9;                        // ohms of a switch
constexpr double preampVolts = 24.0;
constexpr double gateToSource = 3.0e-12, gateToDrain = 1.5e-12;     // of a 2N5484
constexpr int feedInterval = 12;                                    // steps between two moves of the supply. A divisor of 240: see CircuitStage

/** 2N5484, between the limits of its data sheet, with the gain that the voltages in the drawing give. */
const WholeJfet transistor() { return { 1.9e-3, -1.1, 5.0e-3 }; }

/** D3 and D4: two zener diodes of 4 volts against each other. Those for so few volts bend very softly. */
constexpr DiodePair::Type zeners { 2.16e-7, 16.0 };

const OutputLimit chipLimit { -12.0, 12.0, 1.5 };
constexpr double chipHertz = 3.0e6;                                 // 4558

/** The power amplifier: gain of Q8 to Q10 at high notes, by C32, and what stands for their limited gain at low ones. */
constexpr double powerHertz = 7.6e6, gainOhms = 667.0e3;
constexpr double senseOhms = 0.18, speakerOhms = 8.0, outputOhms = 0.27;
constexpr double supplyVolts = 42.0, supplyOhms = 3.5, supplyFarads = 6000.0e-6, idleAmperes = 0.06;
constexpr double dropAbove = 2.15, ohmsAbove = 0.0, dropBelow = 1.15, ohmsBelow = 0.0;         // from the supply to the output, besides outputOhms

/** Nothing is printed on the pan but "Type IV". So it is the one of Sol Beta, with a first coil of 600 ohms, the usual one behind chips. */
constexpr double panOhms = 58.0, panHenries = 0.095, panGain = 28.0 / 3.1;

template <typename Section, typename Pot>
void turnPot (Section& section, const Pot& pot, double ohms, double share)
{
    section.setOhms (pot.top, ohms * (1.0 - share));
    section.setOhms (pot.bottom, ohms * share);
}

/** What the gate of the other channel puts across the input. */
void drawOtherGate (Netlist& n, int input)
{
    const auto gate = n.node();
    n.capacitor (input, gate, 0.01e-6);
    n.resistor (gate, n.ground, 1.0e6);
    n.capacitor (gate, n.ground, 262.0e-12);
}
}

/** 80 watts into 8 ohms. Counted here as if the speaker had 16, like for all amps. */
const double Rendeiro100Circuit::fullScaleOutput = fullScaleFor (80.0) / juce::MathConstants<double>::sqrt2;

//==============================================================================
Rendeiro100Circuit::Rendeiro100Circuit()
    : greenGain (transistor(), transistor(), transistor()),
      redGain (transistor(), transistor(), transistor(), DiodePair (zeners, 1, 1), DiodePair (DiodePair::silicon, 1, 1)),
      line (transistor()), power (OutputLimit (-supplyVolts, supplyVolts, 0.0)), toSprings (chipLimit), fromSprings (chipLimit)
{
    draw();
}

void Rendeiro100Circuit::draw()
{
    {
        auto& n = greenGain.net;
        const auto in = n.input(), a = n.node(), gate = n.node(), drain = n.node(), source = n.node(), top = n.node(), wiper = n.node(), next = n.node(), out = n.node(), foot = n.node(), follower = n.node(), end = n.node(), load = n.node();
        const auto supply = n.supply (preampVolts);
        n.resistor (in, a, 68.0e3);                                 // R1
        drawOtherGate (n, a);
        n.capacitor (a, gate, 0.01e-6);                             // C1
        n.resistor (gate, n.ground, 1.0e6);                         // R3
        n.capacitor (gate, n.ground, 250.0e-12 + gateToSource + 6.0 * gateToDrain);     // C2
        n.resistor (supply, drain, 33.0e3);                         // R4
        n.resistor (source, n.ground, 2.2e3);                       // R5
        n.capacitor (drain, top, 0.02e-6);                          // C4
        gain1 = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };
        n.capacitor (top, wiper, 0.005e-6);                         // C5
        n.resistor (wiper, next, 1.0e3);                            // R7
        n.capacitor (next, out, 20.0e-12 + gateToDrain);            // C6
        n.resistor (supply, out, 33.0e3);                           // R8
        n.resistor (foot, n.ground, 2.2e3);                         // R9
        n.capacitor (foot, n.ground, 10.0e-6);                      // C7
        n.port (gate, source);
        n.port (drain, source);
        n.port (next, foot);
        n.port (out, foot);
        n.resistor (follower, n.ground, 4.7e3);                     // R10
        n.capacitor (follower, end, 1.0e-6);                        // C8
        loads1 = { n.resistor (end, load, 1.0), n.resistor (load, n.ground, 1.0) };
        n.resistor (load, n.ground, toneOhms);
        greenShort = n.resistor (end, n.ground, open);
        n.port (out, follower);
        n.port (supply, follower);
        n.output (end);
    }

    {
        auto& n = redGain.net;
        const auto in = n.input(), a = n.node(), gate = n.node(), drain = n.node(), source = n.node(), top = n.node(), wiper = n.node(), bright = n.node(), next = n.node(), out = n.node(), foot = n.node(), follower = n.node(), end = n.node(), load = n.node();
        const auto supply = n.supply (preampVolts);
        n.resistor (in, a, 68.0e3);                                 // R1
        drawOtherGate (n, a);
        n.capacitor (a, gate, 0.01e-6);                             // C15
        n.resistor (gate, n.ground, 1.0e6);                         // R20
        n.capacitor (gate, n.ground, 250.0e-12 + gateToSource + 20.0 * gateToDrain);    // C16
        n.resistor (supply, drain, 33.0e3);                         // R21
        n.resistor (source, n.ground, 2.2e3);                       // R22
        n.capacitor (source, n.ground, 0.47e-6);                    // C17
        n.capacitor (drain, top, 0.02e-6);                          // C18
        gain2 = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };
        n.resistor (top, bright, 22.0e3);                           // R23
        n.capacitor (bright, wiper, 0.005e-6);                      // C19
        n.resistor (wiper, next, 1.0e3);                            // R24
        n.capacitor (next, out, 20.0e-12 + gateToDrain);            // C20
        n.resistor (supply, out, 33.0e3);                           // R25
        n.resistor (foot, n.ground, 2.2e3);                         // R26
        n.capacitor (foot, n.ground, 10.0e-6);                      // C21
        n.port (gate, source);
        n.port (drain, source);
        n.port (next, foot);
        n.port (out, foot);
        n.resistor (follower, n.ground, 4.7e3);                     // R27
        n.capacitor (follower, end, 1.0e-6);                        // C22
        loads2 = { n.resistor (end, load, 1.0), n.resistor (load, n.ground, 1.0) };
        n.capacitor (end, load, 0.002e-6);
        n.resistor (load, n.ground, toneOhms);
        redShort = n.resistor (end, n.ground, open);
        const auto diodes = n.node();
        boost = n.resistor (diodes, n.ground, open);
        n.port (out, follower);
        n.port (supply, follower);
        n.port (end, n.ground);
        n.port (end, diodes);
        n.output (end);
    }

    {
        // Behind the followers, which hardly notice what hangs here. A rough copy of it, toneOhms, is in the sections above.
        auto& n = tone.net;
        const auto fromGreen = n.input(), fromRed = n.input(), supply = n.supply (preampVolts), greenWiper = n.node(), redWiper = n.node(), sum = n.node();
        master1 = { n.resistor (fromGreen, greenWiper, 1.0), n.resistor (greenWiper, n.ground, 1.0) };
        n.resistor (greenWiper, sum, 10.0e3);                       // R11
        master2 = { n.resistor (fromRed, redWiper, 1.0), n.resistor (redWiper, n.ground, 1.0) };
        n.capacitor (fromRed, redWiper, 0.002e-6);
        n.resistor (redWiper, sum, 10.0e3);                         // R28

        const auto slope = n.node(), high = n.node(), wiper = n.node(), low = n.node(), foot = n.node(), body = n.node(), gate = n.node(), toReverb = n.node();
        n.resistor (sum, slope, 4.7e3);                             // R12
        n.capacitor (sum, high, 0.002e-6);                          // C9
        treble = { n.resistor (high, wiper, 1.0), n.resistor (wiper, low, 1.0) };
        n.capacitor (slope, low, 0.22e-6);                          // C10
        bass = n.resistor (low, foot, 1.0);
        middle = { n.resistor (foot, body, 1.0), n.resistor (body, n.ground, 1.0) };
        n.capacitor (slope, body, 0.2e-6);                          // C11
        n.capacitor (wiper, toReverb, 0.005e-6);                    // C23
        n.resistor (toReverb, n.ground, 1.0e6);                     // R31
        n.capacitor (wiper, gate, 0.005e-6);                        // C12
        n.resistor (supply, gate, 1.0e6);                           // R13
        n.resistor (gate, n.ground, 1.0e6);                         // R14
        n.output (gate);
        n.output (toReverb);
    }

    {
        auto& n = line.net;
        const auto gate = n.input(), wet = n.input(), supply = n.supply (preampVolts);
        const auto source = n.node(), a = n.node(), b = n.node(), c = n.node(), send = n.node(), d = n.node(), out = n.node(), top = n.node(), wiper = n.node();
        n.resistor (source, n.ground, 10.0e3);                      // R15
        n.capacitor (source, a, 10.0e-6);                           // C13
        n.resistor (a, b, 1.0e3);                                   // R16
        presence = n.resistor (b, c, 1.0);
        n.capacitor (c, n.ground, 0.1e-6);                          // C14
        n.resistor (b, send, 2.2e3);                                // R17
        n.capacitor (wet, top, 0.22e-6);                            // C29
        reverb = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };
        n.resistor (wiper, send, 47.0e3);                           // R38
        n.capacitor (send, d, 0.22e-6);                             // C30
        n.resistor (d, out, 1.0e3);                                 // R39
        n.capacitor (out, n.ground, 500.0e-12);                     // C3
        n.resistor (out, n.ground, 47.0e3);                         // R40
        n.port (gate, source);
        n.port (supply, source);
        n.output (out);
    }

    {
        // Hardly anything of the voltage at the speaker comes back, but for what is below the lowest note. The current does, across R63.
        auto& n = power.net;
        const auto in = n.input(), back = n.node(), out = n.node(), slow = n.node(), foot = n.node(), a = n.node(), sense = n.node();
        const auto coil = n.node(), lossy = n.node(), cone = n.node();
        n.opAmp (in, back, out, powerHertz, outputOhms);            // Q8 to Q16, R55 to R60
        n.resistor (back, out, gainOhms);
        n.resistor (out, slow, 22.0e3);                             // R46
        n.capacitor (slow, n.ground, 10.0e-6);                      // C34
        n.resistor (slow, back, 22.0e3);                            // R45
        n.resistor (back, a, 330.0);                                // R44
        n.capacitor (a, n.ground, 10.0e-6);                         // C33
        n.resistor (sense, foot, 1.5e3);                            // R52
        n.capacitor (foot, back, 10.0e-6);                          // C36
        n.resistor (sense, n.ground, senseOhms);                    // R63
        coilOhms = n.resistor (out, coil, 1.0);
        coilHenries = n.inductor (coil, lossy, 1.0);
        lossOhms = n.resistor (lossy, cone, 1.0);
        lossHenries = n.inductor (lossy, cone, 1.0);
        coneOhms = n.resistor (cone, sense, 1.0);
        coneHenries = n.inductor (cone, sense, 1.0);
        coneFarads = n.capacitor (cone, sense, 1.0);
        n.output (out);
        n.output (sense);
    }

    {
        auto& n = toSprings.net;
        const auto in = n.input(), minus = n.node(), c = n.node(), out = n.node(), d = n.node(), e = n.node(), sense = n.node();
        n.opAmp (in, minus, out, chipHertz);
        n.resistor (minus, n.ground, 47.0e3);                       // R29
        n.resistor (minus, c, 4.7e3);                               // R30
        n.capacitor (c, n.ground, 0.022e-6);                        // C24
        n.resistor (minus, out, 470.0e3);                           // R32
        n.capacitor (out, d, 3.3e-6);                               // C25
        n.resistor (d, e, 100.0 + panOhms);                         // R33
        n.inductor (e, sense, panHenries);
        n.resistor (sense, n.ground, 1.0);
        n.output (sense);
    }

    {
        auto& n = fromSprings.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), c = n.node(), d = n.node(), out = n.node();
        n.capacitor (in, plus, 0.01e-6);                            // C26
        n.resistor (plus, n.ground, 1.0e6);                         // R34
        n.opAmp (plus, minus, out, chipHertz);
        n.resistor (minus, out, 1.0e6);                             // R35
        n.resistor (minus, d, 470.0e3);                             // R36
        n.capacitor (d, out, 50.0e-12);                             // C28
        n.resistor (minus, c, 10.0e3);                              // R37
        n.capacitor (c, n.ground, 0.01e-6);                         // C27
        n.output (out);
    }

    connect ({ 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 });
}

/** Every speaker counts as one of 8 ohms. */
void Rendeiro100Circuit::connect (const SpeakerLoad& s)
{
    const auto scale = speakerOhms / s.nominal, omega = juce::MathConstants<double>::twoPi * s.resonance;
    power.setOhms (coilOhms, s.coil * scale);
    power.setHenries (coilHenries, s.inductance * scale);
    power.setOhms (lossOhms, s.lossOhms * scale);
    power.setHenries (lossHenries, s.lossyInductance * scale);
    power.setOhms (coneOhms, s.peakOhms * scale);
    power.setHenries (coneHenries, s.peakOhms * scale / (omega * s.quality));
    power.setFarads (coneFarads, s.quality / (omega * s.peakOhms * scale));
}

void Rendeiro100Circuit::turn (const Controls& c)
{
    turnPot (greenGain, gain1, 50.0e3, audioTaper (c.gain1));
    turnPot (redGain, gain2, 50.0e3, audioTaper (c.gain2));
    turnPot (tone, master1, 10.0e3, c.master1);
    turnPot (tone, master2, 10.0e3, c.master2);
    turnPot (greenGain, loads1, 10.0e3, c.master1);
    turnPot (redGain, loads2, 10.0e3, c.master2);
    turnPot (tone, treble, 50.0e3, c.treble);
    turnPot (tone, middle, 2.0e3, c.middle);
    tone.setOhms (bass, 50.0e3 * audioTaper (c.bass));
    line.setOhms (presence, 2.0e3 * c.presence);
    turnPot (line, reverb, 2.0e3, c.reverb);
    glides.aim ({ c.channel == red ? closed : open, c.channel == green ? closed : open, c.boost ? closed : open });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        connect (*c.speaker);
}

void Rendeiro100Circuit::setSwitches()
{
    greenGain.setOhms (greenShort, glides[0]);
    redGain.setOhms (redShort, glides[1]);
    redGain.setOhms (boost, glides[2]);
}

void Rendeiro100Circuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void Rendeiro100Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

void Rendeiro100Circuit::prepare (double sampleRate, const Controls& c)
{
    rate = sampleRate;
    seconds = feedInterval / rate;
    glides.prepare (rate);
    turn (c);
    glides.jump();
    setSwitches();

    // Nothing flows back, so one pass from the input to the speaker finds all resting voltages.
    const auto zero = Pair (0.0);
    const auto fromGreen = greenGain.prepare (rate, { zero })[0], fromRed = redGain.prepare (rate, { zero })[0];
    const auto after = tone.prepare (rate, { fromGreen, fromRed });
    line.prepare (rate, { after[0], zero });
    above = below = Pair (supplyVolts - supplyOhms * idleAmperes);
    setLimits (zero);
    power.prepare (rate, { zero });
    toSprings.prepare (rate / slowdown, { zero });
    fromSprings.prepare (rate / slowdown, { zero });
    tank.prepare (rate / slowdown);
    rest = { greenGain.getDrain(), after[0].largest(), above.largest() };
    reset (c);
}

void Rendeiro100Circuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    above = below = Pair (supplyVolts - supplyOhms * idleAmperes);
    drawnAbove = drawnBelow = Pair (0.0);
    phase = 0;
    setLimits (Pair (0.0));
    forAll ([] (auto& section) { section.reset(); });
    tank.reset();
    collected = sprung = sprungStep = Pair (0.0);
    springPhase = 0;
}

/** The loudest voltages: those of the supply, less what the transistors and their resistors need. */
void Rendeiro100Circuit::setLimits (Pair amperes)
{
    const auto zero = Pair (0.0);
    const auto top = above - Pair (dropAbove) - max (amperes, zero) * Pair (ohmsAbove);
    const auto bottom = below - Pair (dropBelow) + min (amperes, zero) * Pair (ohmsBelow);
    std::get<0> (power.devices) = OutputLimit (zero - bottom, top, 0.0);
}

/** Moves the supply by what the speaker takes from it. */
void Rendeiro100Circuit::feed (Pair amperes)
{
    const auto zero = Pair (0.0), idle = Pair (idleAmperes);
    drawnAbove = drawnAbove + max (amperes, idle);
    drawnBelow = drawnBelow + max (zero - amperes, idle);

    if (++phase < feedInterval)
        return;

    phase = 0;
    const auto move = [&] (Pair& volts, Pair& drawn)
    {
        volts = volts + ((Pair (supplyVolts) - volts) * Pair (1.0 / supplyOhms) - drawn * Pair (1.0 / feedInterval)) * Pair (seconds / supplyFarads);
        drawn = Pair (0.0);
    };
    move (above, drawnAbove);
    move (below, drawnBelow);
    setLimits (amperes);
    power.deviceChanged();
}

/** The springs carry only low notes, so all around them runs at an eighth of the rate. */
Pair Rendeiro100Circuit::playSprings (Pair send)
{
    collected = collected + send;

    if (++springPhase == slowdown)
    {
        springPhase = 0;
        const auto share = Pair (1.0 / slowdown);
        const auto amperes = toSprings.process ({ collected * share })[0];
        const auto next = fromSprings.process ({ tank.process (amperes) * Pair (panGain) })[0];
        sprungStep = (next - sprung) * share;
        collected = Pair (0.0);
    }

    return sprung = sprung + sprungStep;
}

Pair Rendeiro100Circuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto after = tone.process ({ greenGain.process ({ in })[0], redGain.process ({ in })[0] });
    const auto played = power.process ({ line.process ({ after[0], playSprings (after[1]) })[0] });
    feed (played[1] * Pair (1.0 / senseOhms));
    return played[0];
}
}
