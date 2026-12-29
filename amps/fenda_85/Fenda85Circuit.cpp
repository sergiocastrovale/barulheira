#include "Fenda85Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double closed = 1.0, open = 1.0e9;                        // ohms of a switch
constexpr double jackOhms = 68.0e3;                                 // R2, R3
constexpr double cleanOhms = 56.0e3, dirtyOhms = 75.0e3;            // R56, R64
constexpr double chipHertz = 3.0e6;                                 // TL072
constexpr int feedInterval = 12;                                    // steps between two moves of the supply. A divisor of 240: see CircuitStage
constexpr double darkSiemens = 1.0e-6;                              // of the photocell. The voltages on the drawing ask for about 1 MOhm
constexpr int cellInterval = 6;                                     // steps between two moves of the photocell

const OutputLimit chipLimit { -14.5, 14.5, 0.0 };

/** Two silicon diodes and the light in a row, whichever way the current flows: CR1 to CR4 are a bridge. Like one junction with
    the sum of their voltages. */
DiodePair::Type bridge()
{
    constexpr auto s = DiodePair::silicon, l = DiodePair::redLed;
    const auto n = 2.0 * s.n + l.n;
    return { std::exp ((2.0 * s.n * std::log (s.is) + l.n * std::log (l.is)) / n), n };
}

constexpr double powerHertz = 1.0e6, outputOhms = 0.47, senseOhms = 0.47, speakerOhms = 8.0;               // MC1436. R84, R85; R88
constexpr double supplyVolts = 40.0, supplyOhms = 2.2, supplyFarads = 2200.0e-6, idleAmperes = 0.020;
constexpr double drop = 0.75;                                       // from the supply to the output, besides outputOhms

/** The coils of an Accutronics tank for 600 ohms: the voltages on the drawing, 479 mV at the driver and what its input gets, need one. */
constexpr double panOhms = 58.0, panHenries = 0.095, panGain = 28.0 / 3.1, pickupOhms = 200.0, pickupHenries = 0.358;

template <typename Section, typename Pot>
void turnPot (Section& section, const Pot& pot, double ohms, double share)
{
    section.setOhms (pot.top, ohms * (1.0 - share));
    section.setOhms (pot.bottom, ohms * share);
}
}

/** 65 watts into 8 ohms. Counted here as if the speaker had 16, like for all amps. */
const double Fenda85Circuit::fullScaleOutput = fullScaleFor (65.0) / juce::MathConstants<double>::sqrt2;

//==============================================================================
Fenda85Circuit::Fenda85Circuit()
    : input (chipLimit), drive (chipLimit), limiter (DiodePair (bridge(), 1, 1), Load(), chipLimit), shape (chipLimit),
      tone (DiodePair (DiodePair::silicon, 1, 1), chipLimit, chipLimit), power (DiodePair (DiodePair::silicon, 1, 1), OutputLimit (-supplyVolts, supplyVolts, 0.0)),
      toSprings (chipLimit), fromSprings (chipLimit)
{
    draw();
}

void Fenda85Circuit::draw()
{
    {
        auto& n = input.net;
        const auto in = n.input(), a = n.node(), b = n.node(), plus = n.node(), held = n.node(), minus = n.node(), out = n.node(), sent = n.node();
        source = n.resistor (in, a, jackOhms / 2.0);                // R2 and R3, side by side in input 1. In input 2 one of them goes to ground
        divider = n.resistor (a, n.ground, open);
        n.capacitor (a, b, 4700.0e-12);                             // C1
        n.capacitor (b, plus, 4700.0e-12);                          // C2
        n.resistor (plus, n.ground, 510.0e3);                       // R4
        n.resistor (b, held, 510.0e3);                              // R5
        n.resistor (held, out, 15.0e3);                             // R6
        n.resistor (held, minus, 5.1e3);                            // R7
        n.resistor (minus, n.ground, 6.8e3);                        // R8
        n.opAmp (plus, minus, out, chipHertz);                      // U1A
        n.capacitor (out, sent, 22.0e-6);                           // C3

        const auto top = n.node(), wiper = n.node();
        n.resistor (sent, top, 470.0);                              // R54
        volume = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };                       // R55
        n.capacitor (top, wiper, 2200.0e-12);                       // C21
        n.resistor (wiper, n.ground, cleanOhms);                    // R56, to the input of U1B, which stays at zero volts

        const auto c = n.node(), d = n.node(), e = n.node(), f = n.node(), g = n.node();
        n.resistor (sent, c, 2.7e3);                                // R9
        n.capacitor (c, n.ground, 0.033e-6);                        // C4
        n.resistor (c, d, 220.0e3);                                 // R10
        n.capacitor (d, n.ground, 0.0033e-6);                       // C5
        n.resistor (d, e, 220.0e3);                                 // R11
        n.resistor (e, n.ground, 100.0e3);                          // R12
        n.capacitor (c, e, 0.001e-6);                               // C7
        plain = n.resistor (e, f, closed);                          // S1A across R13
        n.resistor (f, n.ground, 300.0e3);                          // R14
        n.resistor (f, g, 10.0e6);                                  // R15
        n.capacitor (c, g, 0.0033e-6);                              // C6
        boosted = n.resistor (e, g, open);                          // S1A
        n.output (wiper);
        n.output (f);
    }

    {
        auto& n = drive.net;
        const auto in = n.input(), minus = n.node(), out = n.node(), a = n.node();
        n.opAmp (in, minus, out, chipHertz);                        // U3A
        n.resistor (minus, a, 3.3e3);                               // R16
        n.capacitor (a, n.ground, 0.47e-6);                         // C9
        n.capacitor (minus, out, 470.0e-12);                        // C8
        gain.top = n.resistor (minus, out, 1.0);                    // R17, up to its wiper
        n.output (out);
    }

    {
        auto& n = limiter.net;
        const auto in = n.input(), a = n.node(), minus = n.node(), out = n.node(), wiper = n.node();
        gain.bottom = n.resistor (in, a, 1.0);                      // the rest of R17, and R18
        n.capacitor (a, minus, 0.47e-6);                            // C10
        n.port (out, minus);                                        // CR1 to CR4, and the light in OP1
        n.resistor (minus, out, 1.0e6);                             // R19
        limit = { n.resistor (minus, wiper, 1.0), n.resistor (wiper, out, 1.0) };                           // R20
        n.port (wiper, out);                                        // the photocell in OP1
        n.opAmp (n.ground, minus, out, chipHertz);                  // U3B
        n.output (out);
    }

    {
        // Two bridged T filters, one in each way back. Together they cut out the middle.
        auto& n = shape.net;
        const auto in = n.input(), a = n.node(), minus = n.node(), plus = n.node(), out = n.node(), b = n.node(), c = n.node(), d = n.node(), e = n.node();
        n.capacitor (in, a, 0.0022e-6);                             // C11
        n.resistor (a, minus, 1.0e6);                               // R21
        n.opAmp (plus, minus, out, chipHertz);                      // U4B
        n.capacitor (minus, b, 0.0033e-6);                          // C12
        n.resistor (minus, b, 1.0e6);                               // R22
        n.capacitor (b, out, 560.0e-12);                            // C13
        n.resistor (b, c, 22.0e3);                                  // R23
        n.capacitor (c, n.ground, 0.0022e-6);                       // C14
        n.resistor (c, out, 22.0e3);                                // R24
        n.resistor (plus, n.ground, 820.0e3);                       // R27
        n.capacitor (plus, d, 0.001e-6);                            // C16
        n.resistor (d, out, 68.0e3);                                // R25
        n.resistor (d, e, 22.0e3);                                  // R26
        n.capacitor (e, n.ground, 0.0022e-6);                       // C15

        const auto top = n.node(), middleOfAll = n.node(), bottom = n.node(), wiper = n.node();
        n.capacitor (out, top, 0.015e-6);                           // C17
        presence = { n.resistor (top, middleOfAll, 1.0), n.resistor (middleOfAll, bottom, 1.0) };           // R28
        n.capacitor (bottom, n.ground, 0.015e-6);                   // C18
        n.resistor (out, middleOfAll, 7.5e3);                       // R29
        n.resistor (middleOfAll, n.ground, 7.5e3);                  // R30
        driveVolume = { n.resistor (middleOfAll, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };          // R31
        n.resistor (wiper, n.ground, dirtyOhms);                    // R64, to the input of U1B
        n.output (wiper);
    }

    {
        auto& n = tone.net;
        const auto fromClean = n.input(), fromDirty = n.input(), wet = n.input();
        const auto minus = n.node(), out = n.node(), tap = n.node();
        clean = n.resistor (fromClean, minus, cleanOhms);           // R56, and the switch U6C
        dirty = n.resistor (fromDirty, minus, open);                // R64, and the switch U6B
        n.resistor (minus, tap, 39.0e3);                            // R58
        n.port (tap, minus);                                        // CR17, CR18
        n.resistor (tap, out, 3.3e3);                               // R57
        n.resistor (tap, n.ground, 130.0);                          // R59
        n.opAmp (n.ground, minus, out, chipHertz);                  // U1B

        const auto slope = n.node(), high = n.node(), wiper = n.node(), low = n.node(), foot = n.node();
        n.resistor (out, slope, 22.0e3);                            // R60
        n.capacitor (out, high, 560.0e-12);                         // C23
        treble = { n.resistor (high, wiper, 1.0), n.resistor (wiper, low, 1.0) };                           // R61
        n.capacitor (slope, low, 0.47e-6);                          // C22
        n.capacitor (slope, foot, 0.22e-6);                         // C24
        bass = n.resistor (low, foot, 1.0);                         // R62
        middle = n.resistor (foot, n.ground, 1.0);                  // R63

        const auto a = n.node(), sum = n.node(), last = n.node();
        n.capacitor (wiper, a, 0.033e-6);                           // C25
        n.resistor (a, sum, 220.0e3);                               // R65
        n.resistor (wet, sum, 1.8e6);                               // R74
        n.resistor (sum, last, 470.0e3);                            // R66
        n.capacitor (sum, last, 50.0e-12);                          // C26
        n.opAmp (n.ground, sum, last, chipHertz);                   // U2A
        n.output (last);
        n.output (wiper);
    }

    {
        auto& n = power.net;
        const auto in = n.input(), ready = n.node(), plus = n.node(), minus = n.node(), out = n.node(), a = n.node(), sense = n.node(), coil = n.node(), lossy = n.node(), cone = n.node();
        n.capacitor (in, ready, 11.0e-6);                           // C27 and C33 in a row
        n.resistor (ready, plus, 1680.0);                           // R68, R75
        n.resistor (plus, n.ground, 110.0e3);                       // R76
        n.port (plus, minus);                                       // CR19, CR20. They conduct when the output cannot follow
        n.opAmp (plus, minus, out, powerHertz, outputOhms);         // U7, Q1, Q2
        n.resistor (minus, out, 110.0e3);                           // R95, and R79, which is really before the last transistors
        n.capacitor (minus, a, 100.0e-6);                           // C40
        n.resistor (a, sense, 680.0);                               // R89
        n.resistor (sense, n.ground, senseOhms);                    // R88
        coilOhms = n.resistor (out, coil, 1.0);
        coilHenries = n.inductor (coil, lossy, 1.0);
        lossOhms = n.resistor (lossy, cone, 1.0);
        lossHenries = n.inductor (lossy, cone, 1.0);
        coneOhms = n.resistor (cone, sense, 1.0);
        coneHenries = n.inductor (cone, sense, 1.0);
        coneFarads = n.capacitor (cone, sense, 1.0);
        n.output (out, sense);
        n.output (sense);
    }

    {
        // The coil hangs between the output and the inverting input, so the driver sends a current through it, whatever it does.
        auto& n = toSprings.net;
        const auto in = n.input(), foot = n.node(), out = n.node(), a = n.node(), b = n.node();
        n.opAmp (in, foot, out, chipHertz);                         // U4A
        n.resistor (out, foot, 4.7e3);                              // R69
        n.resistor (foot, b, 47.0);                                 // R70
        n.capacitor (b, n.ground, 22.0e-6);                         // C28
        n.inductor (out, a, panHenries);
        n.resistor (a, foot, panOhms);
        n.output (a, foot);
    }

    {
        auto& n = fromSprings.net;
        const auto in = n.input(), a = n.node(), plus = n.node(), minus = n.node(), out = n.node(), b = n.node(), top = n.node(), wiper = n.node();
        n.resistor (in, a, pickupOhms);
        n.inductor (a, plus, pickupHenries);
        n.capacitor (plus, n.ground, 0.0022e-6);                    // C29
        n.opAmp (plus, minus, out, chipHertz);                      // U2B
        n.resistor (minus, out, 470.0e3);                           // R71
        n.capacitor (minus, out, 50.0e-12);                         // C30
        n.resistor (minus, b, 3.3e3);                               // R72
        n.capacitor (b, n.ground, 0.22e-6);                         // C31
        n.capacitor (out, top, 0.015e-6);                           // C32
        reverb = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };                       // R73
        n.resistor (wiper, n.ground, 1.8e6);                        // R74
        n.output (wiper);
    }

    connect ({ 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 });
}

/** Every speaker counts as one of 8 ohms. */
void Fenda85Circuit::connect (const SpeakerLoad& s)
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

/** The tapers are printed on the drawing: 15A, 30C and 5C. */
void Fenda85Circuit::turn (const Controls& c)
{
    turnPot (input, volume, 50.0e3, c.volume);
    turnPot (tone, treble, 50.0e3, audioTaper (c.treble));
    tone.setOhms (bass, 50.0e3 * audioTaper (c.bass));
    tone.setOhms (middle, 2.0e3 * audioTaper (c.middle));
    turnPot (fromSprings, reverb, 50.0e3, c.reverb);

    const auto rest = audioTaper (1.0 - c.gain, 0.30);
    drive.setOhms (gain.top, 100.0e3 * (1.0 - rest));
    limiter.setOhms (gain.bottom, 100.0e3 * rest + 3.3e3);
    turnPot (limiter, limit, 1.0e6, 1.0 - audioTaper (1.0 - c.limiter, 0.05));
    turnPot (shape, presence, 50.0e3, c.presence);
    turnPot (shape, driveVolume, 50.0e3, c.driveVolume);
    glides.aim ({ c.second ? jackOhms : open, c.boost ? open : closed, c.boost ? closed : open, c.overdrive ? open : cleanOhms, c.overdrive ? dirtyOhms : open });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        connect (*c.speaker);
}

void Fenda85Circuit::setSwitches()
{
    // The second resistor leaves the side of the guitar and goes to ground.
    input.setOhms (divider, glides[0]);
    input.setOhms (source, 1.0 / (2.0 / jackOhms - 1.0 / glides[0]));
    input.setOhms (plain, 1.0 / (1.0 / glides[1] + 1.0 / 180.0e3));                                         // with R13
    input.setOhms (boosted, glides[2]);
    tone.setOhms (clean, glides[3]);
    tone.setOhms (dirty, glides[4]);
}

void Fenda85Circuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void Fenda85Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

void Fenda85Circuit::prepare (double sampleRate, const Controls& c)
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
    std::get<1> (limiter.devices).siemens = Photocell::settled (zero, darkSiemens);
    input.prepare (rate, { zero });
    drive.prepare (rate, { zero });
    limiter.prepare (rate, { zero });
    shape.prepare (rate, { zero });
    tone.prepare (rate, { zero, zero, zero });
    power.prepare (rate, { zero });
    toSprings.prepare (rate / slowdown, { zero });
    fromSprings.prepare (rate / slowdown, { zero });
    tank.prepare (rate / slowdown);
    reset (c);
}

void Fenda85Circuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    above = below = Pair (supplyVolts - supplyOhms * idleAmperes);
    drawnAbove = drawnBelow = Pair (0.0);
    phase = 0;
    setLimits();
    std::get<1> (limiter.devices).siemens = cell.siemens = Photocell::settled (Pair (0.0), darkSiemens);
    cellPhase = 0;
    forAll ([] (auto& section) { section.reset(); });
    tank.reset();
    plays = c.overdrive;
    collected = sprung = sprungStep = Pair (0.0);
    springPhase = 0;
}

/** The loudest voltages: those of the supply, less what the transistors need. */
void Fenda85Circuit::setLimits()
{
    std::get<1> (power.devices) = OutputLimit (Pair (drop) - below, above - Pair (drop), 0.0);
}

/** Moves the supply by what the speaker takes from it. */
void Fenda85Circuit::feed (Pair amperes)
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

/** From the filter before the overdrive to its volume. */
Pair Fenda85Circuit::overdrive (Pair in)
{
    const auto cut = limiter.process ({ drive.process ({ in })[0] })[0];

    if (++cellPhase == cellInterval)
    {
        cellPhase = 0;
        const auto amperes = limiter.portCurrent (0);
        cell.move (Photocell::settled (max (amperes, Pair (0.0) - amperes), darkSiemens), cellInterval / rate);
        std::get<1> (limiter.devices).siemens = cell.siemens;
        limiter.deviceChanged();
    }

    return shape.process ({ cut })[0];
}

/** The springs carry only low notes, so all around them runs at an eighth of the rate. */
Pair Fenda85Circuit::playSprings (Pair dry)
{
    collected = collected + dry;

    if (++springPhase == slowdown)
    {
        springPhase = 0;
        const auto share = Pair (1.0 / slowdown);
        const auto amperes = toSprings.process ({ collected * share })[0] * Pair (1.0 / panOhms);
        const auto next = fromSprings.process ({ tank.process (amperes) * Pair (panGain) })[0];
        sprungStep = (next - sprung) * share;
        collected = Pair (0.0);
    }

    return sprung = sprung + sprungStep;
}

Pair Fenda85Circuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto first = input.process ({ in });

    // Behind an open switch nobody hears the overdrive. It starts again from its rest.
    const auto before = std::exchange (plays, glides[4] < 0.99 * open);
    if (plays && ! before)
    {
        drive.reset();
        limiter.reset();
        shape.reset();
    }

    const auto mixed = tone.process ({ first[0], plays ? overdrive (first[1]) : Pair (0.0), sprung });
    playSprings (mixed[1]);
    const auto played = power.process ({ mixed[0] });
    feed (played[1] * Pair (1.0 / senseOhms));
    return played[0];
}
}
