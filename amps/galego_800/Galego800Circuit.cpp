#include "Galego800Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double opAmpHertz = 4.0e6;                                // LF353
constexpr double closed = 1.0, open = 1.0e9;                        // ohms of a switch
constexpr double potOhms = 50.0e3;
constexpr double sourceOhms = 3.9e3, sourceLeak = 1.0e6;       // of Q89 with the crossover as a load, and a way for the direct current around C95
constexpr double powerOhms = 64.5e3;                                // what a power amplifier takes: R1 of 100k, and what flows back through R3 of 1M
constexpr int feedInterval = 12;                                    // steps between two moves of a supply. A divisor of 240: see CircuitStage

const OutputLimit chipLimit { -14.5, 14.5, 1.5 };

/** The transistors of a power amplifier work like an op amp with its input at the emitter of Q1. This many volts there per volt of the op amp before it. */
constexpr double transistorHertz = 7.5e6;
constexpr double biasOhms = 6.62e3;                                 // to 14.5 V: brings the op amp to the -7.9 V it has at rest

constexpr double weakOhms = 1.2;                                    // what an amplifier loses more, once its driving transistors have no more current to give

template <typename Section, typename Pot>
void turnPot (Section& section, const Pot& pot, double share)
{
    section.setOhms (pot.top, potOhms * (1.0 - share));
    section.setOhms (pot.bottom, potOhms * share);
}

/** What a master and the power amplifier behind it take from the line. */
double loadOf (double share)
{
    return potOhms * (1.0 - share) + 1.0 / (1.0 / juce::jmax (potOhms * share, 1.0) + 1.0 / powerOhms);
}

/** A tone control: the wiper between the input of an op amp and its output. At 100 % it is at the input. */
template <typename Section, typename Pot>
void turnTone (Section& section, const Pot& pot, double before, double after, double share)
{
    section.setOhms (pot.top, before + potOhms * (1.0 - share));
    section.setOhms (pot.bottom, after + potOhms * share);
}
}

/** 300 watts into 4 ohms. Counted here as if the speaker had 16, like for all amps. */
const double Galego800Circuit::fullScaleOutput = fullScaleFor (300.0) / 2.0;

//==============================================================================
Galego800Circuit::Power::Power (const Values& v) : amp (OutputLimit (-13.3, 13.3, 0.0), OutputLimit (-v.volts, v.volts, 0.0), Diode ({ 1.4e-8, 1.8 })), values (v)
{
    auto& n = amp.net;
    const auto in = n.input(), same = n.node(), lifted = n.node(), a = n.node(), b = n.node(), top = n.node(), wiper = n.node(), feed = n.node(), minus = n.node(), plus = n.node(), first = n.node(), c = n.node(), emitter = n.node(), out = n.node(), d = n.node();

    // The signal arrives as loud as it is with an ordinary load. An overdriven amplifier takes more, so the source stands here again,
    // with an amplifier before it that lifts the signal by what the ordinary load takes away.
    n.idealOpAmp (in, same, lifted);
    load = n.resistor (same, n.ground, potOhms);
    sources = { n.resistor (lifted, a, sourceOhms), n.resistor (lifted, b, sourceOhms) };
    n.capacitor (a, same, 0.22e-6);                                 // C95
    n.capacitor (b, top, 0.22e-6);
    leaks = { n.resistor (a, same, sourceLeak), n.resistor (b, top, sourceLeak) };

    master = { n.resistor (top, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };     // R115, or R118 for the low notes
    n.capacitor (wiper, feed, 0.22e-6);                             // C86, C85
    n.resistor (feed, n.ground, 100.0e3);                           // R1
    n.resistor (feed, minus, 5.6e3);                                // R2
    n.capacitor (minus, c, 0.1e-6);                                 // C1
    n.resistor (c, first, 1.0e6);                                   // R3
    n.opAmp (plus, minus, first, opAmpHertz);                       // U1
    n.resistor (first, emitter, 3.3e3);                             // R7
    n.resistor (emitter, n.supply (14.5), biasOhms);
    n.resistor (out, emitter, 44.0e3);                              // R6 has 56k. The rest stands for the gain of the transistors, which is not endless
    n.opAmp (n.ground, emitter, out, transistorHertz);              // Q1 to Q10
    n.resistor (plus, n.ground, 12.0e3);                            // R4
    n.resistor (plus, out, 56.0e3);                                 // R5
    n.capacitor (plus, out, 47.0e-12);                              // C3
    n.resistor (plus, d, 1.0e3);                                    // R8
    n.capacitor (d, n.ground, 10.0e-6);                             // C2
    n.port (first, minus);                                          // D1. An overdriven amplifier loads the capacitors through it
    n.output (out);
}

void Galego800Circuit::Power::turn (double share)
{
    turnPot (amp, master, share);
    amp.setOhms (load, loadOf (share));
}

void Galego800Circuit::Power::setSource (double ohms, double leak)
{
    for (size_t i = 0; i < 2; ++i)
    {
        amp.setOhms (sources[i], ohms);
        amp.setOhms (leaks[i], leak);
    }
}

void Galego800Circuit::Power::prepare (double rate)
{
    seconds = feedInterval / rate;
    above = below = Pair (values.volts - values.ohms * values.idle);
    setLimits();
    offset = amp.prepare (rate, { Pair (0.0) })[0];
    reset();
}

void Galego800Circuit::Power::reset()
{
    above = below = Pair (values.volts - values.ohms * values.idle);
    drawnAbove = drawnBelow = Pair (0.0);
    phase = 0;
    setLimits();
    amp.reset();
}

/** The loudest voltages: those of the supply, less what the transistors and their resistors need for the current of the speaker. */
void Galego800Circuit::Power::setLimits()
{
    const auto share = [this] (double ohms) { return Pair (values.speaker / (values.speaker + ohms)); };
    // Upwards the transistors before the last ones run out of current first, downwards only the loudest peaks need more than they have.
    const auto top = min ((above - Pair (values.dropAbove)) * share (values.ohmsAbove), Pair (values.mostAbove));
    const auto free = below - Pair (values.dropBelow);
    const auto bottom = min (free * share (values.ohmsBelow), (free + Pair (weakOhms * values.amperesBelow)) * share (values.ohmsBelow + weakOhms));
    std::get<1> (amp.devices) = OutputLimit (Pair (0.0) - bottom, top, 0.0);
}

forcedinline Pair Galego800Circuit::Power::process (Pair in)
{
    const auto out = amp.process ({ in })[0] - offset, zero = Pair (0.0);
    const auto idle = Pair (values.idle * values.speaker);
    drawnAbove = drawnAbove + max (out, idle);
    drawnBelow = drawnBelow + max (zero - out, idle);

    if (++phase == feedInterval)
    {
        phase = 0;
        const auto move = [&] (Pair& volts, Pair& drawn)
        {
            const auto amperes = drawn * Pair (1.0 / (feedInterval * values.speaker));
            volts = volts + ((Pair (values.volts) - volts) * Pair (1.0 / values.ohms) - amperes) * Pair (seconds / values.farads);
            drawn = Pair (0.0);
        };
        move (above, drawnAbove);
        move (below, drawnBelow);
        setLimits();
        amp.deviceChanged();
    }

    return out;
}

//==============================================================================
Galego800Circuit::Galego800Circuit()
    : input (chipLimit), contour (chipLimit, chipLimit), highMid (chipLimit), lowMid (chipLimit), tone (chipLimit),
      boost (Zeners (12.7), WholeJfet (4.3e-3, -3.0, 2.0e-3)),
      low ({ 85.0, 7.4, 3000.0e-6, 4.0, 0.31, 2.78, 0.155, 1.0, 0.1, 59.6, 16.5 }), high ({ 60.0, 10.0, 940.0e-6, 8.0, 0.038, 2.85, 0.3, 0.65, 0.35, 60.0, 9.0 })
{
    draw();
}

void Galego800Circuit::draw()
{
    {
        auto& n = input.net;
        const auto in = n.input(), a = n.node(), plus = n.node(), minus = n.node(), out = n.node(), b = n.node(), c = n.node();
        n.resistor (in, a, 12.0e3);                                 // R1
        n.capacitor (a, plus, 0.1e-6);                              // C2
        n.capacitor (plus, n.ground, 100.0e-12);                    // C6
        n.resistor (plus, n.ground, 1.0e6);                         // R4
        n.opAmp (plus, minus, out, opAmpHertz);
        pad = n.resistor (minus, out, 33.0e3);                      // R5, and R3 with the button -10dB
        n.capacitor (minus, out, 560.0e-12);                        // C7
        n.capacitor (minus, b, 10.0e-6);                            // C11
        n.capacitor (b, c, 0.22e-6);                                // C25
        lowCut = n.resistor (b, c, closed);
        n.resistor (c, n.ground, 3.3e3);                            // R24
        n.output (out);
    }

    {
        auto& n = contour.net;
        const auto in = n.input(), wiper = n.node(), bright = n.node(), x = n.node();
        volume = { n.resistor (in, wiper, 1.0), n.resistor (wiper, n.ground, 1.0) };                        // R17
        n.capacitor (in, bright, 0.01e-6);                          // C26
        highBoost = n.resistor (bright, wiper, 475.6e3);            // R29 and R28
        n.capacitor (wiper, x, 3.3e-6);                             // C21

        // The contour: a filter that leaves a hole in the middle and turns the signal upside down.
        const auto a = n.node(), b = n.node(), minus = n.node(), result = n.node(), d = n.node();
        n.resistor (x, a, 12.0e3);                                  // R12
        n.capacitor (a, b, 4700.0e-12);                             // C14
        n.resistor (b, result, 33.0e3);                             // R16
        n.capacitor (b, minus, 4700.0e-12);                         // C15
        n.resistor (a, minus, 120.0e3);                             // R13
        n.capacitor (minus, result, 560.0e-12);                     // C20
        n.resistor (minus, result, 220.0e3);                        // R19
        n.opAmp (n.ground, minus, result, opAmpHertz);              // U1B
        n.capacitor (result, d, 0.22e-6);                           // C23
        n.resistor (d, n.ground, 220.0e3);                          // R22

        const auto plus = n.node(), feedback = n.node(), out = n.node();
        straight = n.resistor (x, plus, closed);                    // S3
        contoured = n.resistor (d, plus, open);
        n.resistor (plus, n.ground, 33.0e3);                        // R27
        n.opAmp (plus, feedback, out, opAmpHertz);                  // U2A
        n.resistor (feedback, out, 22.0e3);                         // R32
        n.capacitor (feedback, out, 100.0e-12);                     // C31
        n.resistor (feedback, n.ground, 4.7e3);                     // R30
        n.output (out);
    }

    {
        auto& n = highMid.net;
        const auto in = n.input(), a = n.node(), wiper = n.node(), b = n.node(), minus = n.node(), out = n.node();
        n.resistor (in, a, 12.0e3);                                 // R35
        highMidPot = { n.resistor (a, wiper, 1.0), n.resistor (wiper, b, 1.0) };                            // R41, R53
        n.capacitor (a, b, 2200.0e-12);                             // C37
        n.capacitor (wiper, minus, 2200.0e-12);                     // C40
        n.resistor (b, out, 12.0e3);                                // R39
        n.resistor (in, minus, 470.0e3);                            // R33
        n.resistor (minus, out, 470.0e3);                           // R38
        n.opAmp (n.ground, minus, out, opAmpHertz);                 // U2B
        n.output (out);
    }

    {
        auto& n = lowMid.net;
        const auto in = n.input(), s = n.node(), a = n.node(), wiper = n.node(), b = n.node(), minus = n.node(), out = n.node();
        n.capacitor (in, s, 0.1e-6);                                // C42
        n.resistor (s, a, 12.0e3);                                  // R43
        lowMidPot = { n.resistor (a, wiper, 1.0), n.resistor (wiper, b, 1.0) };                             // R48, R64
        n.capacitor (a, b, 0.01e-6);                                // C46
        n.capacitor (wiper, minus, 0.01e-6);                        // C54
        n.resistor (b, out, 12.0e3);                                // R47
        n.resistor (s, minus, 470.0e3);                             // R44
        n.resistor (minus, out, 470.0e3);                           // R50
        n.capacitor (minus, out, 47.0e-12);                         // C49
        n.opAmp (n.ground, minus, out, opAmpHertz);                 // U3A
        n.output (out);
    }

    {
        auto& n = tone.net;
        const auto in = n.input(), a = n.node(), wiper = n.node(), b = n.node(), minus = n.node(), bright = n.node(), out = n.node();
        n.resistor (in, a, 5.6e3);                                  // R51
        bass = { n.resistor (a, wiper, 1.0), n.resistor (wiper, b, 1.0) };                                  // R60, R68
        n.capacitor (a, b, 0.1e-6);                                 // C62
        n.resistor (b, out, 5.6e3);                                 // R59
        n.resistor (wiper, minus, 47.0e3);                          // R57
        treble = { n.resistor (in, bright, 1.0), n.resistor (bright, out, 1.0) };                           // R45, R36, R58
        n.capacitor (bright, minus, 2200.0e-12);                    // C56
        n.opAmp (n.ground, minus, out, opAmpHertz);                 // U3B
        n.output (out);
    }

    {
        auto& n = boost.net;
        const auto in = n.input(), a = n.node(), b = n.node(), gate = n.node(), drain = n.node(), source = n.node(), top = n.node(), foot = n.node(), line = n.node();
        n.capacitor (in, a, 0.22e-6 * 0.1e-6 / 0.32e-6);            // C61 and C70, on both sides of the effects loop
        n.resistor (a, b, 16.7e3);                                  // R63, R73
        boostPot = { n.resistor (b, gate, 1.0), n.resistor (gate, n.ground, 1.0) };                         // R82, R81
        n.resistor (gate, n.ground, 220.0e3);                       // R92
        n.resistor (n.supply (14.5), top, 1.0e3);                   // R90
        n.capacitor (top, n.ground, 10.0e-6);                       // C92
        n.resistor (top, drain, 4.7e3);                             // R91
        n.resistor (source, n.supply (-14.5), 12.0e3);              // R88
        n.capacitor (source, foot, 10.0e-6);                        // C93
        n.resistor (foot, n.ground, 100.0);                         // R94
        n.capacitor (drain, line, 0.22e-6);                         // C95
        n.port (b, n.ground);
        n.port (gate, source);
        n.port (drain, source);

        // The crossover: two integrators and an amplifier that adds what they give back. Too quiet to reach its supply.
        const auto plus = n.node(), minus = n.node(), highOut = n.node(), one = n.node(), minusOne = n.node(), middle = n.node(), two = n.node(), minusTwo = n.node(), lowOut = n.node();
        n.resistor (line, plus, 22.0e3);                            // R101
        n.resistor (plus, middle, 22.0e3);                          // R106
        n.idealOpAmp (plus, minus, highOut);                        // U6A
        n.resistor (minus, highOut, 22.0e3);                        // R97
        n.resistor (minus, lowOut, 22.0e3);                         // R108
        frequencyOne = { n.resistor (highOut, one, 1.0), n.resistor (one, n.ground, 1.0) };                 // R100, R98
        n.resistor (one, minusOne, 33.0e3);                         // R103
        n.capacitor (minusOne, middle, 4700.0e-12);                 // C104
        n.idealOpAmp (n.ground, minusOne, middle);                  // U6B
        frequencyTwo = { n.resistor (middle, two, 1.0), n.resistor (two, n.ground, 1.0) };                  // R101, R96
        n.resistor (two, minusTwo, 33.0e3);                         // R111
        n.capacitor (minusTwo, lowOut, 4700.0e-12);                 // C113
        n.idealOpAmp (n.ground, minusTwo, lowOut);                  // U7

        // S5. C99 and C112 hold back only what is below 2 Hz. The masters are drawn with the power amplifiers, so here is their load.
        const auto highTop = n.node(), lowTop = n.node();
        whole = { n.resistor (line, highTop, closed), n.resistor (line, lowTop, closed) };
        split = { n.resistor (highOut, highTop, open), n.resistor (lowOut, lowTop, open) };
        loads = { n.resistor (highTop, n.ground, potOhms), n.resistor (lowTop, n.ground, potOhms) };
        n.output (lowTop);
        n.output (highTop);
    }
}

void Galego800Circuit::turn (const Controls& c)
{
    turnPot (contour, volume, audioTaper (c.volume));
    turnTone (highMid, highMidPot, 47.0e3, 0.0, c.highMid);
    turnTone (lowMid, lowMidPot, 47.0e3, 0.0, c.lowMid);
    turnTone (tone, bass, 22.0e3, 0.0, c.bass);
    turnTone (tone, treble, 5.6e3, 5.6e3, c.treble);
    boost.setOhms (boostPot.top, potOhms * (1.0 - c.boost));
    boost.setOhms (boostPot.bottom, potOhms * c.boost + 5.6e3);

    for (const auto& pot : { frequencyOne, frequencyTwo })
    {
        boost.setOhms (pot.top, potOhms * (1.0 - c.frequency));
        boost.setOhms (pot.bottom, potOhms * c.frequency + 4.7e3);
    }

    boost.setOhms (loads[0], loadOf (c.highMaster));
    boost.setOhms (loads[1], loadOf (c.lowMaster));
    high.turn (c.highMaster);
    low.turn (c.lowMaster);
    glides.aim ({ c.pad ? 33.0e3 * 4.7e3 / 37.7e3 : 33.0e3, c.lowCut ? open : closed, c.highBoost ? 5.6e3 : 475.6e3, c.contour ? open : closed, c.biamp ? open : closed });
    biamp = c.biamp;
}

void Galego800Circuit::setSwitches()
{
    input.setOhms (pad, glides[0]);
    input.setOhms (lowCut, glides[1]);
    contour.setOhms (highBoost, glides[2]);
    contour.setOhms (straight, glides[3]);
    contour.setOhms (contoured, closed * open / glides[3]);

    for (size_t i = 0; i < 2; ++i)
    {
        boost.setOhms (whole[i], glides[4]);
        boost.setOhms (split[i], closed * open / glides[4]);
    }

    share = std::log (glides[4] / closed) / std::log (open / closed);

    // From the transistor to an op amp of the crossover. The amplifier for the high notes only sounds with the latter.
    low.setSource (sourceOhms * std::pow (sourceOhms, -share), sourceLeak * std::pow (sourceLeak, -share));
    high.setSource (closed, closed);
}

void Galego800Circuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void Galego800Circuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

void Galego800Circuit::prepare (double sampleRate, const Controls& c)
{
    rate = sampleRate;
    glides.prepare (rate);
    turn (c);
    glides.jump();
    setSwitches();

    // Nothing flows back, so one pass from the input to the speaker finds all resting voltages.
    const auto a = contour.prepare (rate, input.prepare (rate, { Pair (0.0) }));
    boost.prepare (rate, tone.prepare (rate, lowMid.prepare (rate, highMid.prepare (rate, a))));
    low.prepare (rate);
    high.prepare (rate);
    rest = { boost.getDrain(), low.above.largest(), high.above.largest() };
    reset (c);
}

void Galego800Circuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    input.reset();
    contour.reset();
    highMid.reset();
    lowMid.reset();
    tone.reset();
    boost.reset();
    low.reset();
    high.reset();
    plays = biamp;
}

Pair Galego800Circuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    const auto lines = boost.process (tone.process (lowMid.process (highMid.process (contour.process (input.process ({ in }))))));

    // The speaker is on the amplifier for the low notes, which gets everything as long as nothing is split. The other one starts again from its rest.
    const auto before = std::exchange (plays, biamp || share > 1.0e-6);
    if (plays && ! before)
        high.reset();

    // The two halves of the crossover are upside down to each other. In front of one cabinet they would cancel where they meet, so the
    // second amplifier has its speaker leads swapped.
    const auto out = low.process (lines[0]);
    return plays ? out - high.process (lines[1]) * Pair (share) : out;
}
}
