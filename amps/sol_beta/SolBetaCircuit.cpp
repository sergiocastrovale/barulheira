#include "SolBetaCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double switchedOn = 40.0, open = 1.0e9;                   // ohms of a TIS74, a field effect transistor
constexpr double opAmpHertz = 3.0e6;                                // RC4558
constexpr double loudestVolts = 34.5;                               // that the power transistors get out of 38
constexpr double chipOhms = 470.0, chipFarads = 680.0e-6, chipSource = 15.0;      // R122, C107
constexpr int lookInterval = 8, feedInterval = 40;                  // steps between two looks at what they draw, and between two moves of that supply. A divisor of 240: see CircuitStage

/** The values that give a 74C04 the gain of National's application note 88, and the 8 volts of the drawing. */
constexpr double threshold = 1.3, strength = 0.476e-3, perVolt = 0.0164;

/** The supply of that many inverters at rest, each with half of it at its input and output. */
double restingSupply (int inverters)
{
    auto low = 2.0 * threshold, high = chipSource;

    for (int i = 0; i < 60; ++i)
    {
        const auto volts = 0.5 * (low + high), above = volts / 2.0 - threshold;
        const auto drawn = inverters * strength * above * above * (1.0 + perVolt * volts / 2.0);
        (chipSource - volts > drawn * chipOhms ? low : high) = volts;
    }

    return low;
}

const double inputVolts = restingSupply (4), springVolts = restingSupply (6);

/** The pan is described by nothing but its number. So it is the one of the other amps with a first coil of 600 ohms, the usual one
    behind chips. That one takes 3.1 mA where the other one takes 28. */
constexpr double panOhms = 58.0, panHenries = 0.095, panGain = 28.0 / 3.1;

template <typename Section, typename Pot>
void turnPot (Section& section, const Pot& pot, double ohms, double share)
{
    section.setOhms (pot.top, ohms * (1.0 - share));
    section.setOhms (pot.bottom, ohms * share);
}

const OutputLimit chipLimit { -15.0, 15.0, 1.0 };
}

/** 100 watts into 4 ohms. Counted here as if the speaker had 16, like for all amps. */
const double SolBetaCircuit::fullScaleOutput = fullScaleFor (100.0) / 2.0;

//==============================================================================
SolBetaCircuit::Inverter::Inverter (double chips) : supply (inputVolts), channel { strength * chips, perVolt }, diodes (0.0, inputVolts)
{
}

void SolBetaCircuit::Inverter::evaluate (const Pair* v, Slopes<2>& s) const
{
    const auto down = channel.at (v[0] - Pair (threshold), v[1]), up = channel.at (supply - v[0] - Pair (threshold), supply - v[1]);
    Slopes<1> input;
    diodes.evaluate (v, input);
    s.current[0] = input.current[0];
    s.slope[0][0] = input.slope[0][0];
    s.slope[0][1] = Pair (0.0);
    s.current[1] = down.current - up.current;
    s.slope[1][0] = down.perGate + up.perGate;
    s.slope[1][1] = down.perDrain + up.perDrain;
}

/** The gain of several in a row would throw the solver far beyond the supply. */
void SolBetaCircuit::Inverter::limit (Pair* next, const Pair* last) const
{
    diodes.limit (next, last);
    next[1] = max (min (next[1], supply + Pair (0.5)), Pair (-0.5));
}

Pair SolBetaCircuit::Inverter::draw (Pair in, Pair out) const
{
    return channel.at (supply - in - Pair (threshold), supply - out).current;
}

//==============================================================================
SolBetaCircuit::Strip::Strip() : boost (chipLimit), clip (Inverter(), Inverter(), Inverter()), last (Inverter()), tone (chipLimit)
{
    {
        // The knob lowers the feedback of the first amplifier and the input resistor of the second one at the same time.
        auto& n = boost.net;
        const auto in = n.input(), c = n.node(), d = n.node(), minus = n.node(), first = n.node(), top = n.node(), wiper = n.node(), next = n.node(), minus2 = n.node(), out = n.node();
        n.resistor (in, c, 47.0e3);                                 // R101
        n.capacitor (c, n.ground, 200.0e-12);                       // C101
        n.resistor (c, d, 47.0e3);                                  // R102
        n.capacitor (d, minus, 2.0e-6);                             // C102
        n.idealOpAmp (n.ground, minus, first);
        n.resistor (minus, first, 2.2e6);                           // R116
        n.capacitor (minus, first, 33.0e-12);                       // C144
        n.resistor (minus, top, 100.0e3);                           // R112
        driveBefore = { n.resistor (wiper, next, 1.0e6), n.resistor (top, wiper, 1.0e6) };      // R113
        n.capacitor (wiper, first, 2.0e-6);                         // C103
        n.resistor (next, minus2, 120.0e3);                         // R114
        n.capacitor (minus2, out, 5.0e-12);                         // C104
        n.resistor (minus2, out, 1.0e6);                            // R115
        n.opAmp (n.ground, minus2, out, opAmpHertz);
        n.output (out);
    }

    {
        // Three inverters work as one operational amplifier.
        auto& n = clip.net;
        const auto in = n.input(), c = n.node(), d = n.node(), one = n.node(), two = n.node(), three = n.node();
        const auto out1 = n.node(), out2 = n.node(), out3 = n.node(), e = n.node(), wiper = n.node(), f = n.node(), load = n.node();
        n.capacitor (in, c, 2.2e-9);                                // C105
        n.resistor (c, one, 47.0e3);                                // R117
        n.resistor (in, d, 100.0e3);                                // R118
        n.capacitor (d, one, 0.047e-6);                             // C106
        n.resistor (one, out1, 330.0e3);                            // R119
        n.resistor (out1, two, 22.0e3);                             // R120
        n.resistor (two, out2, 68.0e3);                             // R121
        n.resistor (out2, three, 22.0e3);                           // R124
        n.resistor (three, out3, 68.0e3);                           // R125
        n.resistor (three, e, 10.0e3);                              // R126
        n.capacitor (e, out3, 82.0e-12);                            // C108
        n.capacitor (out3, wiper, 2.2e-6);                          // C109
        n.resistor (one, f, 100.0e3);                               // R123
        driveWithin = n.resistor (f, wiper, 1.0e6);                 // R127
        n.capacitor (wiper, load, 2.0e-6);                          // C110
        driveLoad = n.resistor (load, n.ground, 1.1e6);             // the rest of R127, and what follows
        n.port (one, n.ground);
        n.port (out1, n.ground);
        n.port (two, n.ground);
        n.port (out2, n.ground);
        n.port (three, n.ground);
        n.port (out3, n.ground);
        n.output (wiper);
    }

    {
        auto& n = last.net;
        const auto in = n.input(), c = n.node(), four = n.node(), out4 = n.node(), d = n.node(), gate = n.node(), minus = n.node(), out = n.node();
        n.capacitor (in, c, 2.0e-6);                                // C110
        driveAfter = n.resistor (c, four, 1.1e6);                   // R127, R128
        n.resistor (four, out4, 470.0e3);                           // R129
        n.capacitor (out4, d, 10.0e-6);                             // C111
        n.resistor (d, gate, 100.0e3);                              // R130
        on = n.resistor (gate, minus, switchedOn);                  // Q104
        off = n.resistor (gate, n.ground, open);                    // Q103 shorts what is left while the channel is off
        n.resistor (minus, out, 120.0e3);                           // R131
        n.capacitor (minus, out, 33.0e-12);                         // C136
        n.idealOpAmp (n.ground, minus, out);
        n.port (four, n.ground);
        n.port (out4, n.ground);
        n.output (out);
    }

    {
        auto& n = tone.net;
        const auto in = n.input(), s = n.node(), mix = n.node(), low = n.node(), bassWiper = n.node();
        n.capacitor (in, s, 2.2e-6);                                // C137
        n.resistor (s, low, 10.0e3);                                // R194
        n.capacitor (low, n.ground, 0.1e-6);                        // C139
        n.resistor (low, n.ground, 12.0e3);                         // R195
        n.resistor (low, bassWiper, 22.0e3);                        // R196
        bass = { n.resistor (bassWiper, mix, 100.0e3), n.resistor (bassWiper, n.ground, 100.0e3) };         // R197

        const auto high = n.node(), buffered = n.copy (high, 1.0);
        n.resistor (s, high, 15.0e3);                               // R182
        n.capacitor (s, high, 0.022e-6);                            // C138
        n.resistor (high, n.ground, 4.7e3);                         // R183

        // An amplifier makes a coil of C141, and the knob moves from the signal to the feedback of the next one.
        const auto resonant = n.node(), inside = n.node(), coil = n.copy (inside, 1.0), plus = n.node(), midWiper = n.node(), foot = n.node(), minus = n.node(), lifted = n.node(), bypass = n.node();
        n.resistor (buffered, resonant, 330.0e3);                   // R184
        n.capacitor (resonant, n.ground, 5.0e-9);                   // C140
        n.capacitor (resonant, inside, 8.2e-9);                     // C141
        n.resistor (inside, n.ground, 1.0e6);                       // R185
        n.resistor (coil, resonant, 1.5e3);                         // R186
        n.capacitor (resonant, plus, 2.2e-6);                       // C142
        n.resistor (plus, n.ground, 1.0e6);                         // R235
        mid = { n.resistor (midWiper, foot, 100.0e3), n.resistor (plus, midWiper, 100.0e3) };               // R187
        n.capacitor (midWiper, bypass, 2.2e-6);                     // C162
        n.resistor (bypass, n.ground, 1.0);
        n.resistor (foot, minus, 12.0e3);                           // R188
        n.resistor (minus, lifted, 33.0e3);                         // R189
        n.idealOpAmp (plus, minus, lifted);
        n.resistor (lifted, mix, 12.0e3);                           // R190

        const auto bright = n.node(), trebleWiper = n.node();
        n.capacitor (buffered, bright, 0.027e-6);                   // C143
        n.resistor (bright, n.ground, 3.3e3);                       // R191
        n.resistor (bright, trebleWiper, 15.0e3);                   // R192
        treble = { n.resistor (trebleWiper, mix, 100.0e3), n.resistor (trebleWiper, n.ground, 100.0e3) };   // R193

        const auto result = n.node(), c = n.node(), out = n.node();
        n.resistor (mix, result, 220.0e3);                          // R198
        n.resistor (result, c, 150.0);                              // R199
        n.capacitor (c, out, 2.0e-6);                               // C145
        level = n.resistor (mix, out, 100.0e3);                     // R200
        n.resistor (out, n.ground, 27.0e3);                         // R201 as a load
        n.opAmp (n.ground, mix, result, opAmpHertz);
        n.output (out);
        n.output (buffered);
    }
}

void SolBetaCircuit::Strip::turn (const Channel& c)
{
    turnPot (boost, driveBefore, 1.0e6, c.drive);
    clip.setOhms (driveWithin, 1.0e6 * c.drive);
    clip.setOhms (driveLoad, 1.0e6 * (1.0 - c.drive) + 113.0e3);         // R128, and 470k divided by the gain of the fourth
    last.setOhms (driveAfter, 1.0e6 * (1.0 - c.drive) + 100.0e3);
    turnPot (tone, bass, 100.0e3, c.bass);
    turnPot (tone, mid, 100.0e3, c.mid);
    turnPot (tone, treble, 100.0e3, c.treble);
    tone.setOhms (level, 100.0e3 * c.level);
}

void SolBetaCircuit::Strip::setSupply (Pair volts)
{
    supply = volts;
    clip.setSupply (volts);
    last.setSupply (volts);
}

void SolBetaCircuit::Strip::feed()
{
    const auto amperes = drawn * Pair ((double) lookInterval / feedInterval);
    drawn = Pair (0.0);
    setSupply (supply + ((Pair (chipSource) - supply) * Pair (1.0 / chipOhms) - amperes) * Pair (seconds / chipFarads));
    clip.deviceChanged();
    last.deviceChanged();
}

void SolBetaCircuit::Strip::reset()
{
    setSupply (Pair (inputVolts));
    boost.reset();
    clip.reset();
    last.reset();
    tone.reset();
    drawn = Pair (0.0);
    phase = 0;
}

forcedinline Pair SolBetaCircuit::Strip::process (Pair in, Pair& toReverb)
{
    const auto driven = last.process ({ clip.process ({ boost.process ({ in })[0] })[0] })[0];
    const auto out = tone.process ({ driven });

    if (++phase % lookInterval == 0)
        drawn = drawn + clip.draw() + last.draw();

    if (phase == feedInterval)
    {
        phase = 0;
        feed();
    }

    toReverb = out[1];
    return out[0];
}

//==============================================================================
SolBetaCircuit::SolBetaCircuit()
    : toSprings (Inverter(), Inverter (2.0)), fromSprings (chipLimit), mixer (chipLimit), power (OutputLimit (-loudestVolts, loudestVolts, 0.0))
{
    draw();
}

void SolBetaCircuit::draw()
{
    {
        // One inverter, and one of the two pairs that push and pull the coil. The other one does the same the other way round.
        auto& n = toSprings.net;
        const auto fromA = n.input(), fromB = n.input(), sum = n.node(), in = n.node(), out = n.node(), next = n.node(), result = n.node(), driven = n.node(), c = n.node(), sense = n.node();
        const auto middle = n.supply (springVolts / 2.0);

        for (size_t i = 0; i < 2; ++i)
        {
            const auto from = i == 0 ? fromA : fromB, top = n.node(), d = n.node();
            n.resistor (from, top, 8.2e3);                          // R205, R208
            sends[i] = n.resistor (top, n.ground, 30.0e3);             // R212, R213
            n.resistor (top, sum, 27.0e3);                          // R209, R210
            n.resistor (top, d, 4.7e3);                             // R206, R207
            n.capacitor (d, sum, 0.01e-6);                          // C148, C149
        }

        n.capacitor (sum, in, 10.0e-6);                             // C150
        n.resistor (in, out, 1.0e6);                                // R211
        n.resistor (out, middle, 10.0e3);                           // R217
        n.resistor (out, next, 8.2e3);                              // R216
        n.resistor (next, driven, 22.0e3);                          // R222
        n.resistor (result, driven, 50.0);                          // R221, R223
        n.resistor (driven, c, panOhms / 2.0);                     // half of the first coil
        n.inductor (c, sense, panHenries / 2.0);
        n.resistor (sense, middle, 1.0);
        n.port (in, n.ground);
        n.port (out, n.ground);
        n.port (next, n.ground);
        n.port (result, n.ground);
        n.output (sense, middle);
    }

    {
        // The more reverb, the less of the output comes back, so the gain rises.
        auto& n = fromSprings.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), c = n.node(), back = n.node(), d = n.node(), out = n.node();
        n.capacitor (in, plus, 0.047e-6);                           // C155
        n.resistor (plus, n.ground, 39.0e3);                        // R231
        n.resistor (minus, n.ground, 180.0e3);                      // R227
        n.resistor (minus, c, 4.7e3);                               // R228
        n.capacitor (c, n.ground, 6.8e-9);                          // C153
        n.resistor (minus, back, 56.0e3);                           // R229
        n.capacitor (minus, back, 750.0e-12);                       // C154
        n.resistor (back, out, 15.0e3);                             // R230
        n.capacitor (back, d, 2.2e-6);                              // C151
        reverbs = { n.resistor (d, n.ground, 30.68e3), n.resistor (d, n.ground, 30.68e3) };                 // R212 to R215
        n.opAmp (plus, minus, out, opAmpHertz);
        n.output (out);
    }

    {
        auto& n = mixer.net;
        const auto fromA = n.input(), fromB = n.input(), fromReverb = n.input(), minus = n.node(), c = n.node(), d = n.node(), e = n.node(), result = n.node(), f = n.node(), out = n.node();
        n.resistor (fromA, c, 27.0e3);                              // R201
        n.capacitor (c, minus, 2.2e-6);                             // C146
        n.resistor (fromB, d, 27.0e3);                              // R181
        n.capacitor (d, minus, 2.2e-6);                             // C135
        n.capacitor (fromReverb, e, 2.2e-6);                        // C156
        n.resistor (e, minus, 110.0e3);                             // R232, R233
        n.resistor (minus, result, 1.0e6);                          // R202
        n.capacitor (minus, result, 47.0e-12);                      // C163
        n.capacitor (result, f, 2.2e-6);                            // C147
        n.resistor (f, out, 150.0);                                 // R203
        master = n.resistor (minus, out, 100.0e3);                  // R204
        n.resistor (out, n.ground, 10.0e3);                         // the power amplifier
        n.opAmp (n.ground, minus, result, opAmpHertz);
        n.output (out);
    }

    {
        auto& n = power.net;
        const auto in = n.input(), c = n.node(), plus = n.node(), minus = n.node(), out = n.node(), servoIn = n.node(), servo = n.node();
        n.capacitor (in, c, 2.2e-6);                                // C1
        n.resistor (c, servo, 10.0e3);                              // R22
        n.resistor (c, plus, 4.7e3);                                // R2
        n.capacitor (plus, n.ground, 33.0e-12);                     // C4
        n.resistor (out, minus, 42.0e3);                            // R7 has 56k. But the amplifier has a gain of only 120 without it, so this is what counts
        n.resistor (minus, n.ground, 1.5e3);                        // R31
        n.opAmp (plus, minus, out, 5.0e6);                          // Q2 to Q19
        n.resistor (out, servoIn, 82.0e3);                          // R44
        n.capacitor (servoIn, servo, 10.0e-6);                      // C12
        n.idealOpAmp (n.ground, servoIn, servo);
        n.output (out);
    }
}

void SolBetaCircuit::turn (const Controls& c)
{
    for (size_t i = 0; i < 2; ++i)
    {
        channels[i].turn (c.channels[i]);
        const auto reverb = 30.0e3 * sTaper (c.channels[i].reverb);
        toSprings.setOhms (sends[i], reverb);
        fromSprings.setOhms (reverbs[i], 30.0e3 - reverb + 680.0);
    }

    mixer.setOhms (master, 100.0e3 * c.master);
    glides.aim ({ c.input == b ? open : switchedOn, c.input == a ? open : switchedOn });
}

void SolBetaCircuit::setSwitches()
{
    for (size_t i = 0; i < 2; ++i)
    {
        channels[i].last.setOhms (channels[i].on, glides[i]);
        channels[i].last.setOhms (channels[i].off, switchedOn * open / glides[i]);
    }
}

void SolBetaCircuit::refresh()
{
    forAll ([] (auto& section) { section.refresh(); });
}

void SolBetaCircuit::setControls (const Controls& c)
{
    turn (c);
    refresh();
}

void SolBetaCircuit::prepare (double sampleRate, const Controls& c)
{
    rate = sampleRate;
    glides.prepare (rate);
    turn (c);
    glides.jump();
    setSwitches();

    // Nothing flows back, so one pass from the input to the speaker finds all resting voltages.
    const auto zero = Pair (0.0);
    for (auto& strip : channels)
    {
        strip.setSupply (Pair (inputVolts));
        strip.seconds = feedInterval / rate;
        const auto wiper = strip.clip.prepare (rate, strip.boost.prepare (rate, { zero }))[0];
        strip.tone.prepare (rate, strip.last.prepare (rate, { wiper }));
    }

    std::apply ([] (auto&... device) { ((device.setSupply (Pair (springVolts))), ...); }, toSprings.devices);
    toSprings.prepare (rate / slowdown, { zero, zero });
    fromSprings.prepare (rate / slowdown, { zero });
    mixer.prepare (rate, { zero, zero, zero });
    power.prepare (rate, { zero });
    tank.prepare (rate / slowdown);
    reset (c);

    rest = { inputVolts, channels[0].clip.getVolts (1).largest() };
}

void SolBetaCircuit::reset (const Controls& c)
{
    turn (c);
    glides.jump();
    setSwitches();
    for (auto& strip : channels)
        strip.reset();
    toSprings.reset();
    fromSprings.reset();
    mixer.reset();
    power.reset();
    tank.reset();
    plays = { glides[0] < open, glides[1] < open };
    collected = { Pair (0.0), Pair (0.0) };
    sprung = sprungStep = Pair (0.0);
    springPhase = 0;
}

/** The springs carry only low notes, so all around them runs at an eighth of the rate. */
Pair SolBetaCircuit::playSprings (Pair fromA, Pair fromB)
{
    collected = { collected[0] + fromA, collected[1] + fromB };

    if (++springPhase == slowdown)
    {
        springPhase = 0;
        const auto share = Pair (1.0 / slowdown);
        const auto amperes = toSprings.process ({ collected[0] * share, collected[1] * share })[0];
        const auto next = fromSprings.process ({ tank.process (amperes) * Pair (panGain) })[0];
        sprungStep = (next - sprung) * share;
        collected = { Pair (0.0), Pair (0.0) };
    }

    return sprung = sprung + sprungStep;
}

Pair SolBetaCircuit::process (Pair in)
{
    if (glides.process())
    {
        setSwitches();
        refresh();
    }

    std::array<Pair, 2> lines { Pair (0.0), Pair (0.0) }, toReverb { Pair (0.0), Pair (0.0) };

    for (size_t i = 0; i < 2; ++i)
    {
        // A channel without a plug hears nothing, and Q104 shuts it off. It starts again from its rest.
        const auto before = std::exchange (plays[i], glides[i] < open);
        if (plays[i] && ! before)
            channels[i].reset();
        if (plays[i])
            lines[i] = channels[i].process (in, toReverb[i]);
    }

    return power.process ({ mixer.process ({ lines[0], lines[1], playSprings (toReverb[0], toReverb[1]) })[0] })[0];
}
}
