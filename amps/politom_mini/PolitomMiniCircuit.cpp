#include "PolitomMiniCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double closed = 1.0, open = 1.0e9;                        // ohms of a switch
constexpr double lit = 300.0, unlit = 1.0e8;                        // ohms of a photo resistor
constexpr double jackOhms = 330.0e3;                                // R1, R2
constexpr double chipHertz = 3.0e6;                                 // 4558, TL071
constexpr int feedInterval = 12;                                    // steps between two moves of the supply. A divisor of 240: see CircuitStage

const OutputLimit chipLimit { -14.1, 14.1, 0.0 };
const OutputLimit drivenLimit { -9.4, 9.4, 0.0 };                   // of the TL071, whose supply comes through 3.3k on both sides
constexpr DiodePair::Type threeDiodes { 1.4e-8, 3.0 * 1.8 };            // 1N4002 in a row

constexpr double powerHertz = 10.0e6, outputOhms = 0.10, senseOhms = 0.15, speakerOhms = 8.0;
constexpr double supplyVolts = 34.0, supplyOhms = 2.0, supplyFarads = 4000.0e-6, idleAmperes = 0.017;
constexpr double dropAbove = 1.85, dropBelow = 0.75;                // from the supply to the output, besides outputOhms

/** The first coil of an Accutronics tank for 8 ohms. The drawing does not name the pan, but its driver is one for that kind. */
constexpr double panOhms = 0.71, panHenries = 1.16e-3;

template <typename Section, typename Pot>
void turnPot (Section& section, const Pot& pot, double ohms, double share)
{
    section.setOhms (pot.top, ohms * (1.0 - share));
    section.setOhms (pot.bottom, ohms * share);
}
}

/** 60 watts into 8 ohms. Counted here as if the speaker had 16, like for all amps. */
const double PolitomMiniCircuit::fullScaleOutput = fullScaleFor (60.0) / juce::MathConstants<double>::sqrt2;

//==============================================================================
PolitomMiniCircuit::PolitomMiniCircuit()
    : tone (chipLimit, chipLimit), distortion (drivenLimit, Diode (threeDiodes), chipLimit), sum (chipLimit),
      power (OutputLimit (-supplyVolts, supplyVolts, 0.0)), toSprings (chipLimit, OutputLimit (-12.5, 12.5, 0.0)), fromSprings (chipLimit)
{
    draw();
}

void PolitomMiniCircuit::draw()
{
    {
        auto& n = tone.net;
        const auto in = n.input(), a = n.node(), plus = n.node(), minus = n.node(), first = n.node(), c = n.node(), s = n.node(), d = n.node(), t = n.node();
        input = n.resistor (in, a, jackOhms / 2.0);                 // R1 and R2, side by side in Hi. In Lo one of them goes to ground
        divider = n.resistor (a, n.ground, open);
        n.capacitor (a, plus, 4700.0e-12);                          // C1
        n.capacitor (plus, n.ground, 10.0e-12);                     // C2
        n.resistor (plus, n.ground, 680.0e3);                       // R3
        n.opAmp (plus, minus, first, chipHertz);                    // U1B
        n.capacitor (minus, first, 33.0e-12);                       // C4
        n.resistor (minus, first, 100.0e3);                         // R4
        n.resistor (minus, n.ground, 47.0e3);                       // R5
        n.capacitor (minus, c, 0.01e-6);                            // C5
        n.resistor (c, s, 10.0e3);                                  // R6
        n.resistor (s, n.ground, 1.0e6);                            // R7
        n.capacitor (first, t, 1.0e-6);                             // C6
        n.resistor (t, d, 47.0e3);                                  // R8
        toDark = n.resistor (d, s, open);
        toBrite = n.resistor (s, n.ground, open);

        const auto sumNode = n.node(), out = n.node();
        const auto b1 = n.node(), bw = n.node(), b2 = n.node();
        n.resistor (t, b1, 10.0e3);                                 // R9
        bass = { n.resistor (b1, bw, 1.0), n.resistor (bw, b2, 1.0) };                                      // R65
        n.capacitor (b1, bw, 0.039e-6);                             // C7
        n.capacitor (bw, b2, 0.039e-6);                             // C8
        n.resistor (b2, out, 10.0e3);                               // R11
        n.resistor (bw, sumNode, 10.0e3);                           // R14

        const auto m1 = n.node(), mw = n.node(), m2 = n.node(), m3 = n.node();
        n.resistor (t, m1, 4.7e3);                                  // R10
        middle = { n.resistor (m1, mw, 1.0), n.resistor (mw, m2, 1.0) };                                    // R66
        n.capacitor (m1, m2, 0.01e-6);                              // C9
        n.resistor (m2, out, 4.7e3);                                // R12
        n.capacitor (mw, m3, 0.01e-6);                              // C10
        n.resistor (m3, sumNode, 4.7e3);                            // R13

        const auto tw = n.node(), t3 = n.node();
        treble = { n.resistor (t, tw, 1.0), n.resistor (tw, out, 1.0) };                                    // R67
        n.capacitor (tw, t3, 4700.0e-12);                           // C13
        n.resistor (t3, sumNode, 10.0e3);                           // R15
        n.capacitor (sumNode, out, 33.0e-12);                       // C34
        n.opAmp (n.ground, sumNode, out, chipHertz);                // U1A

        const auto top = n.node(), wiper = n.node(), played = n.node();
        n.capacitor (out, top, 1.0e-6);                             // C3
        volume = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };                       // R68
        clean = n.resistor (wiper, played, lit);                    // OP4
        n.resistor (played, n.ground, 5.0e3);                       // R16 and R22
        n.output (out);
        n.output (played);
    }

    {
        auto& n = distortion.net;
        const auto in = n.input(), a = n.node(), plus = n.node(), minus = n.node(), first = n.node(), b = n.node(), c = n.node(), sumNode = n.node(), out = n.node(), d = n.node(), top = n.node(), wiper = n.node();
        dirty[0] = n.resistor (in, a, lit);                         // OP1 and R36
        n.capacitor (a, plus, 0.01e-6);                             // C24
        n.resistor (plus, n.ground, 470.0e3);                       // R37
        n.opAmp (plus, minus, first, chipHertz);                    // U4
        n.resistor (minus, b, 4.7e3);                               // R38
        drive = n.resistor (b, first, 1.0);                         // R69
        n.capacitor (minus, first, 0.001e-6);                       // C25
        n.resistor (minus, n.ground, 1.5e3);                        // R39
        n.port (first, minus);                                      // the diodes
        n.capacitor (first, c, 0.01e-6);                            // C26
        n.resistor (first, c, 22.0e3);                              // R41
        n.resistor (c, n.ground, 680.0);                            // R42
        n.resistor (c, sumNode, 22.0e3);                            // R43
        n.opAmp (n.ground, sumNode, out, chipHertz);                // U5B
        n.resistor (sumNode, out, 82.0e3);
        n.capacitor (sumNode, out, 0.001e-6);                       // C29
        n.capacitor (out, d, 1.0e-6);                               // C30
        dirty[1] = n.resistor (d, top, lit);                        // OP2
        gain = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };                         // R72
        n.resistor (wiper, n.ground, 5.0e3);                        // R17 and R23
        n.output (wiper);
    }

    {
        auto& n = sum.net;
        const auto fromClean = n.input(), fromDirty = n.input(), wet = n.input(), minus = n.node(), out = n.node(), a = n.node(), b = n.node(), plus = n.node();
        n.resistor (fromClean, minus, 10.0e3);                      // R16
        n.resistor (fromDirty, minus, 10.0e3);                      // R17
        n.resistor (wet, minus, 12.0e3);                            // R25
        n.resistor (minus, out, 100.0e3);                           // R18
        n.capacitor (minus, out, 68.0e-12);                         // C15
        n.opAmp (n.ground, minus, out, chipHertz);                  // U3A
        n.capacitor (out, a, 1.0e-6);                               // C16
        n.resistor (a, n.ground, 100.0e3);                          // R20
        n.resistor (a, b, 1047.0);                                  // R21, and R1 of the power amplifier
        n.capacitor (b, n.ground, 3300.0e-12);                      // C1
        n.capacitor (b, plus, 10.0e-6);                             // C2
        n.resistor (plus, n.ground, 15.0e3);                        // R2
        n.output (plus);
    }

    {
        auto& n = power.net;
        const auto in = n.input(), back = n.node(), out = n.node(), slow = n.node(), half = n.node(), sense = n.node(), coil = n.node(), lossy = n.node(), cone = n.node();
        n.opAmp (in, back, out, powerHertz, outputOhms);            // Q1 to Q6
        n.resistor (back, out, 10.0e3);                             // R8
        n.capacitor (back, out, 100.0e-12);                         // C8, which is really before the last transistors
        n.capacitor (back, slow, 50.0e-6);                          // C6
        n.resistor (slow, n.ground, 470.0);                         // R6
        n.resistor (slow, half, 470.0);                             // R9
        n.resistor (sense, half, 220.0);                            // R22
        n.resistor (half, n.ground, 220.0);                         // R23
        n.resistor (sense, n.ground, senseOhms);                    // R20, R21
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
        // The coil hangs between the output of its driver and R27, so the driver sends a current through it, whatever it does.
        auto& n = toSprings.net;
        const auto fromClean = n.input(), fromDirty = n.input(), minus = n.node(), out = n.node(), plus = n.node(), driven = n.node(), a = n.node(), b = n.node(), foot = n.node();
        n.resistor (fromClean, minus, 10.0e3);                      // R22
        n.resistor (fromDirty, minus, 10.0e3);                      // R23
        n.resistor (minus, out, 180.0e3);                           // R24
        n.capacitor (minus, out, 220.0e-12);                        // C14
        n.opAmp (n.ground, minus, out, chipHertz);                  // U3B
        n.capacitor (out, plus, 0.02e-6);                           // C17
        n.resistor (plus, n.ground, 15.0e3);                        // R26
        n.opAmp (plus, foot, driven, 1.5e6, 5.0);                   // U2, Q1, Q2, R30, R31
        n.resistor (driven, foot, 100.0);                           // R32
        n.capacitor (driven, a, 10.0e-6);                           // C20
        n.inductor (a, b, panHenries);
        n.resistor (b, foot, panOhms);
        n.resistor (foot, n.ground, 27.0);                          // R27
        n.output (b, foot);
    }

    {
        auto& n = fromSprings.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), out = n.node(), a = n.node(), top = n.node(), wiper = n.node();
        n.capacitor (in, plus, 0.01e-6);                            // C23
        n.resistor (plus, n.ground, 15.0e3);                        // R35
        n.opAmp (plus, minus, out, chipHertz);                      // U5A
        n.resistor (minus, out, 82.0e3);                            // R33
        n.capacitor (minus, out, 470.0e-12);                        // C22
        n.resistor (minus, n.ground, 8.2e3);                        // R34
        n.capacitor (minus, n.ground, 0.039e-6);
        n.capacitor (out, a, 1.0e-6);                               // C21
        n.resistor (a, top, 10.0e3);
        reverb = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };                       // R71
        n.resistor (wiper, n.ground, 12.0e3);                       // R25
        n.output (wiper);
    }

    connect ({ 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 });
}

/** Every speaker counts as one of 8 ohms. */
void PolitomMiniCircuit::connect (const SpeakerLoad& s)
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

void PolitomMiniCircuit::turn (const Controls& c)
{
    turnPot (tone, volume, 10.0e3, audioTaper (c.volume));
    // For more of a tone the wiper goes to the input.
    turnPot (tone, bass, 100.0e3, c.bass);
    turnPot (tone, middle, 100.0e3, c.middle);
    turnPot (tone, treble, 100.0e3, c.treble);
    distortion.setOhms (drive, 1.0e6 * audioTaper (c.drive));
    turnPot (distortion, gain, 10.0e3, audioTaper (c.gain));
    turnPot (fromSprings, reverb, 10.0e3, c.reverb);
    glides.aim ({ c.high ? open : jackOhms, c.voice == dark ? closed : open, c.voice == brite ? closed : open, c.distortion ? unlit : lit, c.distortion ? lit : unlit });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        connect (*c.speaker);
}

void PolitomMiniCircuit::setSwitches()
{
    // The second resistor leaves the side of the guitar and goes to ground.
    tone.setOhms (divider, glides[0]);
    tone.setOhms (input, 1.0 / (2.0 / jackOhms - 1.0 / glides[0]));
    tone.setOhms (toDark, glides[1]);
    tone.setOhms (toBrite, glides[2]);
    tone.setOhms (clean, glides[3]);
    distortion.setOhms (dirty[0], glides[4] + 1.0e3);
    distortion.setOhms (dirty[1], glides[4]);
}

void PolitomMiniCircuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void PolitomMiniCircuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

void PolitomMiniCircuit::prepare (double sampleRate, const Controls& c)
{
    rate = sampleRate;
    seconds = feedInterval / rate;
    glides.prepare (rate);
    turn (c);
    glides.jump();
    setSwitches();

    // Everything rests at zero volts.
    const auto zero = Pair (0.0);
    above = below = Pair (supplyVolts - supplyOhms * idleAmperes);
    setLimits();
    tone.prepare (rate, { zero });
    distortion.prepare (rate, { zero });
    sum.prepare (rate, { zero, zero, zero });
    power.prepare (rate, { zero });
    toSprings.prepare (rate / slowdown, { zero, zero });
    fromSprings.prepare (rate / slowdown, { zero });
    tank.prepare (rate / slowdown);
    reset (c);
}

void PolitomMiniCircuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    above = below = Pair (supplyVolts - supplyOhms * idleAmperes);
    drawnAbove = drawnBelow = Pair (0.0);
    phase = 0;
    setLimits();
    forAll ([] (auto& section) { section.reset(); });
    tank.reset();
    plays = c.distortion;
    collected = { Pair (0.0), Pair (0.0) };
    sprung = sprungStep = Pair (0.0);
    springPhase = 0;
}

/** The loudest voltages: those of the supply, less what the transistors need. */
void PolitomMiniCircuit::setLimits()
{
    std::get<0> (power.devices) = OutputLimit (Pair (dropBelow) - below, above - Pair (dropAbove), 0.0);
}

/** Moves the supply by what the speaker takes from it. */
void PolitomMiniCircuit::feed (Pair amperes)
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
    setLimits();
    power.deviceChanged();
}

/** The springs carry only low notes, so all around them runs at an eighth of the rate. */
Pair PolitomMiniCircuit::playSprings (Pair fromClean, Pair fromDirty)
{
    collected = { collected[0] + fromClean, collected[1] + fromDirty };

    if (++springPhase == slowdown)
    {
        springPhase = 0;
        const auto share = Pair (1.0 / slowdown);
        const auto amperes = toSprings.process ({ collected[0] * share, collected[1] * share })[0] * Pair (1.0 / panOhms);
        const auto next = fromSprings.process ({ tank.process (amperes) })[0];
        sprungStep = (next - sprung) * share;
        collected = { Pair (0.0), Pair (0.0) };
    }

    return sprung = sprung + sprungStep;
}

Pair PolitomMiniCircuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto after = tone.process ({ in });

    // Without light on its photo resistors nobody hears the distortion. It starts again from its rest.
    const auto before = std::exchange (plays, glides[4] < 0.99 * unlit);
    if (plays && ! before)
        distortion.reset();
    const auto dirt = plays ? distortion.process ({ after[0] })[0] : Pair (0.0);

    const auto played = power.process ({ sum.process ({ after[1], dirt, playSprings (after[1], dirt) })[0] });
    feed (played[1] * Pair (1.0 / senseOhms));
    return played[0];
}
}
