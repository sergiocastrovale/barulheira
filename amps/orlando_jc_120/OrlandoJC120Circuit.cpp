#include "OrlandoJC120Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double closed = 1.0, open = 1.0e9;
constexpr double switchOhms = 300.0;                                // of a 2SK246 that is switched on
constexpr double guitarOhms = 22.2e3;                               // 33k and 68k. Both jacks end there, and Low takes a third
constexpr double lowShare = 33.0 / 101.0;
constexpr double gateToDrain = 3.0e-12, gateToSource = 10.0e-12;
constexpr double follower = 0.976;                                  // of a 2SK117 with 12 kilohms at its source

/** Volts of the supplies. Those of the front come through R7. */
constexpr double high = 30.0, frontSupply = 26.5, chipSupply = 15.0;

/** The transistors of the power amplifiers get this close to 37 volts. */
constexpr double loudestVolts = 34.6;

/** The values that make a 2SK117-GR as strong as its data sheet and the voltages of the service notes say. */
const WholeJfet transistor { 13.7e-3, -0.547, 0.01 };

constexpr double chipGain = 1.35;                                   // of the MN3007. Then the voltages of the service notes come out
constexpr int clockInterval = 16;                                   // steps between two looks at the oscillator
constexpr double swing = 6.5;                                       // volts that a 4558 on 15 volts gets away from the middle

template <typename Section, typename Pot>
void turnPot (Section& section, const Pot& pot, double ohms, double share)
{
    section.setOhms (pot.top, ohms * (1.0 - share));
    section.setOhms (pot.bottom, ohms * share);
}

/** The first transistor and the tone controls, the same in both channels but for one capacitor. Returns the wiper of Treble. */
struct Front { int trebleTop, trebleBottom, bass, middle, wiper; };

Front drawFront (Netlist& n, double supplyVolts, double middleFarads)
{
    const auto in = n.input(), supply = n.supply (supplyVolts);
    const auto a = n.node(), b = n.node(), gate = n.node(), bias = n.node(), drain = n.node(), source = n.node();
    n.resistor (in, a, guitarOhms);                                 // R1, R2
    n.capacitor (a, n.ground, 100.0e-12);                           // C1
    n.capacitor (a, b, 0.082e-6);                                   // C3
    n.resistor (b, gate, 1.0e3);                                    // R6
    n.resistor (gate, bias, 1.0e6);                                 // R5
    n.resistor (supply, bias, 220.0e3);                             // R7
    n.resistor (bias, n.ground, 6.8e3);                             // R3
    n.capacitor (gate, drain, 47.0e-12 + gateToDrain);              // C4
    n.capacitor (gate, source, gateToSource);
    n.resistor (supply, drain, 12.0e3);                             // R9
    n.resistor (source, n.ground, 1.0e3);                           // R4

    const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), foot = n.node(), middle = n.node();
    n.capacitor (drain, top, 150.0e-12);                            // C5
    n.resistor (drain, slope, 100.0e3);                             // R36
    n.capacitor (slope, bottom, 0.082e-6);                          // C20
    n.capacitor (slope, middle, middleFarads);                      // C26
    n.resistor (foot, middle, 1.0e3);                               // R43

    Front f { n.resistor (top, wiper, 125.0e3), n.resistor (wiper, bottom, 125.0e3), n.resistor (bottom, foot, 125.0e3), n.resistor (middle, n.ground, 5.0e3), wiper };
    n.port (gate, source);
    n.port (drain, source);
    return f;
}

/** From a source follower to a speaker. */
void drawPower (Netlist& n, int buffered)
{
    const auto a = n.node(), b = n.node(), plus = n.node(), minus = n.node(), foot = n.node(), out = n.node();
    n.capacitor (buffered, a, 1.0e-6);                              // C12
    n.resistor (a, n.ground, 100.0e3);                              // R22
    n.capacitor (a, b, 0.082e-6);                                   // C15
    n.resistor (b, n.ground, 100.0e3);                              // R27
    n.resistor (b, plus, 1.0e3);                                    // R28
    n.capacitor (plus, n.ground, 150.0e-12);                        // C17
    n.resistor (out, minus, 27.0e3);                                // R35
    n.capacitor (minus, foot, 10.0e-6);                             // C16
    n.resistor (foot, n.ground, 1.0e3);                             // R32
    n.opAmp (plus, minus, out, 3.0e6);                              // Q6 to Q14
    n.output (out);
}

const OutputLimit powerLimit { -loudestVolts, loudestVolts, 0.0 };
const OutputLimit chipLimit { -chipSupply / 2.0, chipSupply / 2.0, 1.0 };
}

/** The service notes give 21.5 volts into 8 ohms. Counted here as if the speaker had 16, like for all amps. */
const double OrlandoJC120Circuit::fullScaleOutput = fullScaleFor (60.0) / std::sqrt (2.0);

OrlandoJC120Circuit::OrlandoJC120Circuit()
    : normal (transistor, transistor),
      front (transistor),
      drive (transistor, DiodePair (DiodePair::silicon, 1, 1), transistor),
      lift (transistor, Bjt (1.0e-14, 300.0, 1.0, 100.0)),
      toSprings (chipLimit),                                        // Q7 and Q8 have less supply than IC1
      fromSprings (OutputLimit (-high / 2.0, high / 2.0, 1.0)),
      toChip (chipLimit), fromChip (chipLimit), left (powerLimit), right (powerLimit),
      small ({ { { 680.0, 0.0, 100.0e-6 } } }, 12.6)               // R105, C47
{
    draw();
}

void OrlandoJC120Circuit::draw()
{
    {
        auto& n = normal.net;
        const auto f = drawFront (n, high, 0.056e-6);
        normalTreble = { f.trebleTop, f.trebleBottom };
        normalBass = f.bass;
        normalMiddle = f.middle;

        const auto wiper = n.node(), bend = n.node(), a = n.node(), gate = n.node(), bias = n.node(), drain = n.node(), source = n.node(), foot = n.node(), supply = n.supply (high);
        normalVolume = { n.resistor (f.wiper, wiper, 500.0e3), n.resistor (wiper, n.ground, 500.0e3) };
        n.capacitor (f.wiper, bend, 330.0e-12);                     // C6
        part[Switched::normalBright] = n.resistor (bend, wiper, 1.0e6);         // R10
        n.capacitor (wiper, a, 0.082e-6);                           // C8
        n.resistor (a, gate, 1.0e3);                                // R16
        n.resistor (gate, bias, 1.0e6);                             // R15
        n.resistor (supply, bias, 220.0e3);                         // R14
        n.resistor (bias, n.ground, 4.7e3);                         // R13
        n.capacitor (gate, drain, gateToDrain);
        n.capacitor (gate, source, gateToSource);
        n.resistor (supply, drain, 33.0e3);                         // R8
        n.resistor (source, n.ground, 2.2e3);                       // R17
        n.capacitor (source, foot, 10.0e-6);                        // C10
        n.resistor (foot, n.ground, 120.0);                         // R18
        n.port (gate, source);
        n.port (drain, source);
        n.output (drain);                                           // Q2 only follows it
    }

    {
        auto& n = front.net;
        const auto f = drawFront (n, frontSupply, 0.047e-6);
        treble = { f.trebleTop, f.trebleBottom };
        bass = f.bass;
        middle = f.middle;

        const auto a = n.node(), bias = n.node(), supply = n.supply (frontSupply);
        n.capacitor (f.wiper, a, 0.082e-6);                         // C17
        n.resistor (a, bias, 471.0e3);                              // R15, R13
        n.resistor (supply, bias, 220.0e3);                         // R12
        n.resistor (bias, n.ground, 220.0e3);                       // R11
        n.output (n.copy (a, follower));                            // Q2
    }

    {
        auto& n = drive.net;
        const auto in = n.input(), lastSupply = n.input(), supply = n.supply (frontSupply);
        const auto a = n.node(), gate = n.node(), bias = n.node(), drain = n.node(), source = n.node(), beyond = n.node(), foot = n.node();
        n.capacitor (in, a, 0.082e-6);                              // C6
        n.resistor (a, gate, 33.0e3);                               // R17
        n.resistor (gate, bias, 1.0e6);                             // R22
        n.resistor (supply, bias, 220.0e3);                         // R21
        n.resistor (bias, n.ground, 47.0e3);                        // R20
        n.capacitor (drain, gate, 100.0e-12 + gateToDrain);         // C11
        n.capacitor (gate, source, gateToSource);
        n.resistor (supply, drain, 15.0e3);                         // R23
        n.resistor (source, n.ground, 4.7e3);                       // R24
        n.capacitor (source, foot, 1.0e-6);                         // C43
        distortion = n.resistor (foot, n.ground, 5.0e3);            // R29, VR5
        n.capacitor (beyond, drain, 0.082e-6);                      // C10

        const auto b = n.node(), c = n.node(), d = n.node(), top = n.node(), wiper = n.node(), bend = n.node(), e = n.node();
        n.capacitor (drain, b, 0.082e-6);                           // C12
        n.resistor (b, c, 10.0e3);                                  // R28
        n.resistor (c, n.ground, 10.0e3);                           // R27
        part[distorted] = n.resistor (c, d, open);                  // Q4
        n.resistor (d, n.ground, 1.0e6);                            // R26
        n.capacitor (d, top, 0.082e-6);                             // C15
        n.capacitor (in, e, 0.082e-6);                              // C4
        n.resistor (e, top, 100.0e3);                               // R16
        volume = { n.resistor (top, wiper, 500.0e3), n.resistor (wiper, n.ground, 500.0e3) };
        n.capacitor (top, bend, 220.0e-12);                         // C5
        part[bright] = n.resistor (bend, wiper, 1.0e6);             // R14

        const auto g = n.node(), lastGate = n.node(), lastDrain = n.node(), lastSource = n.node(), send = n.node(), lastBias = n.node();
        n.capacitor (wiper, g, 0.082e-6);                           // C16
        n.resistor (g, lastGate, 1.0e3);                            // R30
        n.resistor (lastGate, lastBias, 1.0e6);                     // R40
        n.resistor (lastSupply, lastBias, 220.0e3);                 // R50
        n.resistor (lastBias, n.ground, 4.7e3);                     // R39
        n.capacitor (lastGate, lastDrain, gateToDrain);
        n.capacitor (lastGate, lastSource, gateToSource);
        n.resistor (lastSupply, lastDrain, 12.0e3);                 // R80
        n.resistor (lastSource, n.ground, 1.0e3);                   // R35
        n.capacitor (lastDrain, send, 0.47e-6);                     // C36
        n.resistor (send, n.ground, 200.0e3);                       // R81, R62

        n.port (gate, source);
        n.port (drain, source);
        n.port (gate, beyond);                                      // D1, D2
        n.port (lastGate, lastSource);
        n.port (lastDrain, lastSource);
        n.output (lastDrain);
        n.output (send);
    }

    {
        auto& n = lift.net;
        const auto in = n.input(), supply = n.input(), bias = n.node(), gate = n.node(), drain = n.node(), source = n.node(), foot = n.node(), out = n.node();
        n.capacitor (in, gate, 0.082e-6);                           // C54
        n.resistor (gate, bias, 1.0e6);                             // R99
        n.resistor (supply, bias, 100.0e3);                         // R102
        n.resistor (bias, n.ground, 220.0e3);                       // R100
        n.resistor (supply, drain, 33.0e3);                         // R90
        n.resistor (out, source, 100.0e3);                          // R93
        n.capacitor (out, source, 150.0e-12);                       // C50
        n.capacitor (source, foot, 10.0e-6);                        // C53
        n.resistor (foot, n.ground, 8.2e3);                         // R94
        n.resistor (out, n.ground, 2.2e3);                          // R87
        n.port (gate, source);
        n.port (drain, source);
        n.port (supply, drain);                                     // Q15
        n.port (out, drain, supply, out);
        n.output (out);
    }

    {
        // IC1 drives the springs through two transistors that only follow, and R37 tells it the current.
        auto& n = toSprings.net;
        const auto in = n.input(), minus = n.node(), a = n.node(), result = n.node(), driver = n.node(), b = n.node(), c = n.node(), sense = n.node();
        n.capacitor (result, minus, 47.0e-12);                      // C34
        n.resistor (result, minus, 47.0e3);                         // R60
        n.capacitor (minus, a, 10.0e-6);                            // C32
        n.resistor (a, n.ground, 680.0);                            // R64
        n.resistor (a, sense, 680.0);                               // R44
        n.opAmp (in, minus, result, 3.0e6);
        n.resistor (result, driver, 5.0);                           // R45, R46
        n.capacitor (driver, b, 47.0e-6);                           // C19
        n.resistor (b, c, 0.8);                                     // the first coil, 8 ohms at 1 kHz
        n.inductor (c, sense, 1.27e-3);
        n.resistor (sense, n.ground, 0.5);                          // R37
        n.output (sense);
    }

    {
        auto& n = fromSprings.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), foot = n.node(), result = n.node(), a = n.node(), top = n.node(), wiper = n.node();
        n.capacitor (in, plus, 1.0e-6);                             // C35
        n.resistor (plus, n.ground, 100.0e3);                       // R65
        n.capacitor (result, minus, 47.0e-12);                      // C39
        n.resistor (result, minus, 56.0e3);                         // R68
        n.capacitor (minus, foot, 10.0e-6);                         // C40
        n.resistor (foot, n.ground, 1.0e3);                         // R72
        n.opAmp (plus, minus, result, 3.0e6);
        n.capacitor (result, a, 0.082e-6);                          // C38
        n.resistor (a, top, 1.0e3);                                 // R69
        reverb = { n.resistor (top, wiper, 5.0e3), n.resistor (wiper, n.ground, 5.0e3) };       // VR6
        n.resistor (wiper, n.ground, 60.0e3);                       // R61, R59 as a load
        n.output (wiper);
    }

    {
        auto& n = toChip.net;
        const auto in = n.input(), a = n.node(), b = n.node(), plus = n.node(), minus = n.node(), c = n.node(), result = n.node();
        n.capacitor (in, a, 0.047e-6);                              // C59
        n.resistor (a, n.ground, 220.0e3);                          // R114
        n.resistor (a, b, 5.6e3);                                   // R115
        n.capacitor (b, n.ground, 2.2e-9);                          // C61
        n.resistor (b, plus, 56.0e3);                               // R120
        n.capacitor (plus, n.ground, 220.0e-12);                    // C62
        n.resistor (minus, n.ground, 27.0e3);                       // R121
        n.resistor (minus, c, 4.7e3);                               // R123
        n.capacitor (c, n.ground, 0.01e-6);                         // C65
        n.resistor (result, minus, 56.0e3);                         // R125
        n.capacitor (result, minus, 100.0e-12);                     // C64
        n.idealOpAmp (plus, minus, result);
        const auto limited = n.node();
        n.resistor (result, limited, 1.0e3);                        // R132
        n.port (limited, n.ground, n.ground, limited);              // a limit counts what it adds, not what it takes
        n.output (limited);
    }

    {
        auto& n = fromChip.net;
        const auto in = n.input(), a = n.node(), b = n.node(), c = n.node(), base = n.node(), buffered = n.copy (base, 1.0);
        n.capacitor (in, a, 0.047e-6);                              // C68
        n.resistor (a, n.ground, 220.0e3);                          // R130
        n.resistor (a, b, 8.2e3);                                   // R137
        n.capacitor (b, n.ground, 3.3e-9);                          // C75
        n.resistor (b, c, 8.2e3);                                   // R136
        n.capacitor (c, buffered, 8.2e-9);                          // C69
        n.resistor (c, base, 8.2e3);                                // R135
        n.capacitor (base, n.ground, 470.0e-12);                    // C70

        const auto plus = n.node(), minus = n.node(), d = n.node(), result = n.node();
        n.capacitor (buffered, plus, 0.047e-6);                     // C60
        n.resistor (plus, n.ground, 220.0e3);                       // R116
        n.resistor (minus, n.ground, 22.0e3);                       // R112
        n.resistor (result, minus, 47.0e3);                         // R111
        n.resistor (minus, d, 8.2e3);                               // R113
        n.capacitor (d, result, 4.7e-9);                            // C58
        n.opAmp (plus, minus, result, 3.0e6);
        n.output (result);
    }

    {
        auto& n = left.net;
        const auto fromNormal = n.input(), fromEffect = n.input(), fromSpringsIn = n.input(), a = n.node(), b = n.node(), joined = n.node(), gate = n.node();
        n.capacitor (fromNormal, a, 1.0e-6);                        // C2
        n.resistor (a, joined, 47.0e3);                             // R11
        n.capacitor (fromEffect, b, 1.0e-6);                        // C30
        n.resistor (b, joined, 47.0e3);                             // R58
        n.resistor (fromSpringsIn, joined, 100.0e3);                // R61
        n.capacitor (joined, gate, 0.082e-6);                       // C9
        n.resistor (gate, n.ground, 1.111e6);                       // R21, R24, R19, R20
        drawPower (n, n.copy (gate, follower));                     // Q5
    }

    {
        auto& n = right.net;
        const auto fromNormal = n.input(), fromEffect = n.input(), fromSpringsIn = n.input(), fromChipIn = n.input();
        const auto a = n.node(), b = n.node(), c = n.node(), d = n.node(), wetSide = n.node(), sum = n.node(), chosen = n.node(), gate = n.node();
        n.capacitor (fromNormal, a, 1.0e-6);                        // C2
        n.resistor (a, sum, 47.0e3);                                // R38
        n.resistor (fromSpringsIn, sum, 100.0e3);                   // R59
        n.capacitor (sum, gate, 0.082e-6);                          // C26
        n.capacitor (fromEffect, b, 1.0e-6);                        // C42
        n.resistor (b, c, 47.0e3);                                  // R70
        part[direct] = n.resistor (c, chosen, switchOhms);          // Q10
        n.capacitor (fromChipIn, d, 0.047e-6);                      // C48
        n.resistor (d, wetSide, 47.0e3);                            // R66
        part[delayed] = n.resistor (wetSide, chosen, open);         // Q9
        n.resistor (chosen, n.ground, 1.0e6);                       // R56
        n.capacitor (chosen, gate, 0.082e-6);                       // C81
        n.resistor (gate, n.ground, 1.111e6);                       // R49, R47, R42, R43
        drawPower (n, n.copy (gate, follower));                     // Q6
    }
}

void OrlandoJC120Circuit::turn (const Controls& c)
{
    turnPot (normal, normalTreble, 250.0e3, c.normalTreble);
    normal.setOhms (normalBass, 250.0e3 * audioTaper (c.normalBass));
    normal.setOhms (normalMiddle, 10.0e3 * c.normalMiddle);
    turnPot (normal, normalVolume, 1.0e6, c.normalVolume);
    turnPot (front, treble, 250.0e3, c.treble);
    front.setOhms (bass, 250.0e3 * audioTaper (c.bass));
    front.setOhms (middle, 10.0e3 * c.middle);
    drive.setOhms (distortion, 330.0 + 10.0e3 * audioTaper (1.0 - c.distortion));
    turnPot (drive, volume, 1.0e6, c.volume);
    turnPot (fromSprings, reverb, 10.0e3, c.reverb);
    speed = c.speed;
    depth = c.depth;
    effect = c.effect;
    oneSide = c.oneSide;

    // The channel that is not in use hears nothing, as if nothing was plugged in.
    const auto input = c.low ? lowShare : 1.0, nothing = 1.0e-6;
    const auto modulated = c.effect != off;
    glides.aim ({ c.effectChannel ? nothing : input, c.effectChannel ? input : nothing,
                  c.normalBright ? closed : 1.0e6, c.bright ? closed : 1.0e6,
                  c.distortion > 0.0 ? switchOhms : open,
                  modulated ? open : switchOhms, modulated ? switchOhms : open });
}

void OrlandoJC120Circuit::setSwitches()
{
    normal.setOhms (part[Switched::normalBright], glides[Switched::normalBright]);
    drive.setOhms (part[bright], glides[bright]);
    drive.setOhms (part[distorted], glides[distorted]);
    right.setOhms (part[direct], glides[direct]);
    right.setOhms (part[delayed], glides[delayed]);
}

void OrlandoJC120Circuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void OrlandoJC120Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

void OrlandoJC120Circuit::prepare (double sampleRate, const Controls& c)
{
    rate = sampleRate;
    glides.prepare (rate);
    turn (c);
    glides.jump();
    setSwitches();

    // Nothing flows back, so one pass from the input to the speakers finds all resting voltages.
    const auto zero = Pair (0.0);
    const auto a = normal.prepare (rate, { zero })[0], b = front.prepare (rate, { zero })[0];
    small.prepare (rate);
    small.settle ({ Pair (3.7e-3) });
    const auto driven = drive.prepare (rate, { b, small.volts[0] });
    const auto lifted = lift.prepare (rate, { driven[0], small.volts[0] })[0];
    small.settle ({ getDraw() });
    toSprings.prepare (rate / slowdown, { zero });
    fromSprings.prepare (rate / slowdown, { zero });
    toChip.prepare (rate, { zero });
    fromChip.prepare (rate, { zero });
    left.prepare (rate, { a, lifted, zero });
    right.prepare (rate, { a, lifted, zero, zero });
    tank.prepare (rate / slowdown);

    rest = { b.largest(), lifted.largest() };
    reset (c);
}

void OrlandoJC120Circuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    forAll ([] (auto& section) { section.reset(); });
    small.reset();
    tank.reset();
    chip.reset();
    collected = sprung = sprungStep = Pair (0.0);
    springPhase = untilClock = 0;
    triangle = atTrigger = control = heard = loudest = 0.0;
    rising = true;
}

/** What Q5, Q15 and Q16 take from the small supply that they share. Its ripple travels from the last to the first. */
Pair OrlandoJC120Circuit::getDraw() const
{
    return drive.portCurrent (4) + lift.portCurrent (2) + lift.portCurrent (3);
}

/** The springs carry only low notes, so all around them runs at a quarter of the rate. */
Pair OrlandoJC120Circuit::playSprings (Pair volts)
{
    collected = collected + volts;

    if (++springPhase == slowdown)
    {
        springPhase = 0;
        const auto sense = toSprings.process ({ collected * Pair (0.5 / slowdown) })[0];                // R81 and R62 share the signal
        const auto next = fromSprings.process ({ tank.process (sense * Pair (1.0 / 0.5)) })[0];         // amperes through R37
        sprungStep = (next - sprung) * Pair (1.0 / slowdown);
        collected = Pair (0.0);
    }

    return sprung = sprung + sprungStep;
}

/** IC5 makes a triangle, IC4 a clock from it. Works out how long one period of the clock is. */
void OrlandoJC120Circuit::moveClock (Pair speaker)
{
    loudest = std::max (loudest, std::max (speaker.largest(), (Pair (0.0) - speaker).largest()));

    if (untilClock-- > 0)
        return;

    untilClock = clockInterval - 1;
    const auto seconds = clockInterval / rate;

    // Without a signal at the first speaker Q25 and Q26 stop the oscillator, so that nobody hears it. C84 waits a moment.
    const auto detected = std::min (6.0, 16.0 * std::exchange (loudest, 0.0)) - 0.5;
    heard += seconds / 10.0e-6 * (std::max (detected - heard, 0.0) / 10.0e3 - std::max (heard - 0.6, 0.0) / 4.7e3);
    const auto runs = heard > 0.65;

    // A trigger, slowed down by C87, and an integrator. VR7 has 76 instead of 100 kilohms, so that the chorus takes the
    // 1.2 seconds of the service notes.
    constexpr double r140 = 10.0e3, r148 = 3.9e3, r149 = 220.0e3, r150 = 27.0e3, r153 = 39.0e3, vr7 = 76.0e3;
    rising = atTrigger <= (runs ? 0.0 : chipSupply / 2.0);
    const auto trigger = rising ? -swing : swing;
    atTrigger += seconds / 1.0e-6 * ((triangle - atTrigger) / r150 + (trigger - atTrigger) / r153);
    const auto tapped = effect == vibrato ? r148 + r140 + vr7 * audioTaper (speed) : r148;
    triangle = juce::jlimit (-swing, swing, triangle - seconds * trigger * tapped / (vr7 + r140 + r148) / (r149 * 0.082e-6));

    // Vibrato has its own Depth, with C80 behind it. The chorus always takes everything.
    const auto whole = chipSupply / 2.0 + triangle;
    if (effect == vibrato)
        control += (depth * whole - control) * (1.0 - std::exp (-seconds / ((100.0e3 + 100.0e3 * depth * (1.0 - depth)) * 1.0e-6)));
    else
        control = whole;

    // Q24 charges C73 at once as far as the control voltage allows, and R142 does the rest until the clock turns over. The two
    // constants give the 2.5 to 12 microseconds of the service notes. A stopped oscillator leaves nothing to charge, and then
    // the transistors themselves set the pace.
    const auto begin = std::max (control - 1.2, 0.6);
    clockPeriod = std::max (2.0e-6, 7.86e-6 * std::log ((chipSupply - begin) / 2.91));
}

Pair OrlandoJC120Circuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto a = normal.process ({ in * Pair (glides[normalShare]) })[0];
    const auto driven = drive.process ({ front.process ({ in * Pair (glides[effectShare]) })[0], small.volts[0] });
    const auto lifted = lift.process ({ driven[0], small.volts[0] })[0], springs = playSprings (driven[1]);
    small.process ({ getDraw() });
    const auto late = chip.process (saturate (toChip.process ({ driven[1] * Pair (follower) })[0], 4.0), 1.0 / (rate * clockPeriod));     // Q19
    const auto first = left.process ({ a, lifted, springs })[0], second = right.process ({ a, lifted, springs, fromChip.process ({ late * Pair (chipGain) })[0] })[0];
    moveClock (first);

    if (oneSide)
        return (first + second) * Pair (0.5);

    std::array<double, Pair::size> speakers, other;
    first.store (speakers.data());
    second.store (other.data());
    speakers[1] = other[1];
    return Pair::load (speakers.data());
}
}
