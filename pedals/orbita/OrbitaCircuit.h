#pragma once

#include "dsp/Glides.h"
#include "dsp/Section.h"
#include "dsp/Springs.h"
#include "dsp/Tape.h"

namespace barulheira
{
/** The circuit of a Roland RE-201 Space Echo from serial number 587250 on, part numbers as in the service notes of 1978.

    One amplifier for the instrument and the two microphones. Then the tape: a recording head, three playback heads, and an amplifier
    that straightens what they feel. Its echoes go back onto the tape, and through the tone controls to the output. A second branch
    runs through a spring reverb. Everything meets at the base of the last transistor.
    Volts in, volts out. tests/spice/orbita.py holds the same circuit for ngspice, without the springs.

    Where two sections pull at the same point, each gets the voltage at the other end of the resistor between them from the step before.
*/
class OrbitaCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;
    static constexpr int modes = 12, levels = 3;

    struct Controls
    {
        double instrument, mic1, mic2, bass, treble, reverb, rate, intensity, echo;     // knobs 0...1
        int mode;                                   // 0...11, the numbers on the panel less one
        bool normal;                                // the switch next to the instrument jack: past the echo
        int level;                                  // 0 H, 1 M, 2 L
    };

    OrbitaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = input.net;
            const auto in = n.input(), toTape = n.input(), mixing = n.input(), rail = n.supply (supplyVolts);
            const auto pot = n.node(), sum = n.node(), mic1 = n.node(), mic2 = n.node(), a = n.node(), base = n.node(), bias = n.node();
            const auto v15 = n.node(), v12 = n.node(), collector = n.node(), emitter = n.node(), back = n.node(), second = n.node();
            const auto third = n.node(), below = n.node(), above = n.node(), out = n.node(), wiper = n.node();
            n.resistor (in, wiper, 8.2e3);              // R13
            n.capacitor (in, wiper, 1.0e-9);            // C91
            instrumentTop = n.resistor (wiper, pot, 5.0e3);     // VR3
            instrumentBottom = n.resistor (wiper, ground, 5.0e3);
            toEcho = n.resistor (pot, sum, 47.0e3);     // SW3, R3
            mic1Top = n.resistor (in, mic1, 1.0e3);     // VR1
            mic1Bottom = n.resistor (mic1, ground, 1.0);
            n.resistor (mic1, sum, 4.7e3);              // R1
            mic2Top = n.resistor (in, mic2, 1.0e3);     // VR2
            mic2Bottom = n.resistor (mic2, ground, 1.0);
            n.resistor (mic2, sum, 4.7e3);              // R2

            n.capacitor (sum, a, 1.0e-6);               // C22
            n.resistor (a, base, 1.0e3);                // R21
            n.resistor (rail, v15, 820.0);              // R34
            n.capacitor (v15, ground, 100.0e-6);        // C29
            n.resistor (v15, v12, 15.0e3);              // R25
            n.capacitor (v12, ground, 100.0e-6);        // C23
            n.resistor (v12, bias, 82.0e3);             // R22
            n.resistor (bias, ground, 56.0e3);          // R23
            n.resistor (bias, base, 47.0e3);            // R24
            transistor (n, collector, base, emitter);   // Q1
            n.resistor (v15, collector, 15.0e3);        // R27
            n.capacitor (collector, base, 100.0e-12);   // C24
            n.resistor (emitter, ground, 39.0e3);       // R26
            n.capacitor (emitter, back, 100.0e-6);      // C25
            n.resistor (back, ground, 270.0);           // R28
            n.resistor (out, back, 120.0e3);            // R33
            upsideDown (n, third, collector, second);   // Q12
            n.resistor (above, second, 180.0);          // R30
            n.resistor (v15, above, 1.5e3);             // R29
            n.capacitor (v15, above, 100.0e-6);         // C27
            n.resistor (third, ground, 10.0e3);         // R31
            n.capacitor (third, ground, 470.0e-12);     // C28
            n.capacitor (third, collector, 47.0e-12);   // C26
            transistor (n, v15, third, out);            // Q2
            n.resistor (out, ground, 5.6e3);            // R32
            n.capacitor (out, below, 10.0e-6);          // C30
            n.resistor (below, toTape, 27.0e3);      // R35
            n.resistor (below, mixing, 15.0e3);         // R10
            n.resistor (below, ground, 352.0e3);        // R50, R51
            n.output (below);
        }
        {
            auto& n = recording.net;
            const auto in = n.input(), echoes = n.input(), rail = n.supply (supplyVolts);
            const auto top = n.node(), wiper = n.node(), played = n.node(), a = n.node(), base = n.node(), collector = n.node(), emitter = n.node();
            const auto high = n.node(), adjusted = n.node(), vu = n.node(), b = n.node(), base2 = n.node(), collector2 = n.node(), emitter2 = n.node();
            const auto c = n.node(), d = n.node(), head = n.node(), volume = n.node(), e = n.node(), follower = n.node();
            n.resistor (in, top, 27.0e3);               // R35
            intensityTop = n.resistor (top, wiper, 10.0e3);     // VR5
            intensityBottom = n.resistor (wiper, ground, 10.0e3);
            n.capacitor (wiper, ground, 2.2e-9);        // C61
            n.capacitor (echoes, played, 100.0e-9);     // C58
            n.resistor (played, wiper, 10.0e3 + repeatsAdjustment);     // R73, VR12
            n.capacitor (top, a, 1.0e-6);               // C31
            n.resistor (a, base, 1.0e3);                // R36
            n.resistor (collector, base, 1.0e6);        // R38
            n.capacitor (collector, base, 100.0e-12);   // C32
            n.resistor (base, ground, 470.0e3);         // R37
            n.resistor (rail, collector, 10.0e3);       // R39
            transistor (n, collector, base, emitter);   // Q3
            n.resistor (emitter, ground, 1.0e3);        // R40
            n.capacitor (collector, high, 10.0e-6);     // C33
            n.resistor (high, adjusted, 20.0e3 * (1.0 - currentAdjustment));    // VR11
            n.resistor (adjusted, vu, 20.0e3 * currentAdjustment);
            n.resistor (vu, ground, 22.0e3);            // R41
            n.resistor (adjusted, b, 27.0e3);           // R42
            n.capacitor (b, base2, 1.0e-6);             // C34
            n.resistor (rail, base2, 150.0e3);          // R43
            n.resistor (base2, ground, 22.0e3);         // R44
            n.resistor (rail, collector2, 4.7e3);       // R45
            transistor (n, collector2, base2, emitter2);        // Q4
            n.resistor (emitter2, ground, 1.0e3);       // R47
            n.capacitor (emitter2, ground, 68.0e-9);    // C35
            n.capacitor (collector2, c, 1.0e-6);        // C36
            n.resistor (c, d, 6.8e3);                   // R48
            n.inductor (d, head, 14.0e-3);              // L21, tuned with C37 to keep the bias of the head out of the amplifier
            n.capacitor (d, head, 470.0e-12);           // C37
            n.resistor (head, ground, 1.0);             // the head

            echoTop = n.resistor (played, volume, 10.0e3);    // VR6
            echoBottom = n.resistor (volume, ground, 10.0e3);
            n.resistor (volume, e, 1.0e3);            // R74
            n.capacitor (e, follower, 470.0e-9);        // C62
            n.capacitor (follower, ground, 4.7e-9);     // C63
            n.resistor (rail, follower, 47.0e3);        // R75
            n.resistor (follower, ground, 100.0e3);     // R76
            n.resistor (follower, ground, 5.0e6);       // the base of Q7
            n.output (head);                            // volts across one ohm: amperes
            n.output (top);
            n.output (follower);
            n.output (vu);
        }
        {
            auto& n = playback.net;
            const auto in = n.input(), rail = n.supply (supplyVolts);
            const auto a = n.node(), base = n.node(), bias = n.node(), v15 = n.node(), v12 = n.node(), collector = n.node(), emitter = n.node(), back = n.node();
            const auto second = n.node(), third = n.node(), above = n.node(), out = n.node();
            n.capacitor (in, a, 1.0e-6);                // C51
            n.resistor (a, base, 1.0e3);                // R60
            n.resistor (rail, v15, 820.0);              // R72
            n.capacitor (v15, ground, 100.0e-6);        // C60
            n.resistor (v15, v12, 15.0e3);              // R63
            n.capacitor (v12, ground, 100.0e-6);        // C52
            n.resistor (v12, bias, 82.0e3);             // R61
            n.resistor (bias, ground, 56.0e3);          // R62
            n.resistor (bias, base, 47.0e3);            // R64
            n.capacitor (bias, emitter, 47.0e-6);       // C54
            transistor (n, collector, base, emitter);   // Q5
            n.resistor (v15, collector, 15.0e3);        // R66
            n.capacitor (collector, base, 100.0e-12);   // C53
            n.resistor (emitter, ground, 39.0e3);       // R65
            n.capacitor (emitter, back, 22.0e-6);       // C55
            n.resistor (back, ground, 270.0);           // R67
            n.capacitor (out, back, 6.8e-9);            // C59 turns the change of magnetism that a head feels back into the signal
            upsideDown (n, third, collector, second);   // Q13
            n.resistor (above, second, 180.0);          // R69
            n.resistor (v15, above, 1.5e3);             // R68
            n.capacitor (v15, above, 100.0e-6);         // C56
            n.resistor (third, ground, 10.0e3);         // R70
            n.capacitor (third, ground, 470.0e-12);     // C57
            transistor (n, v15, third, out);            // Q6
            n.resistor (out, ground, 5.6e3);            // R71
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto base = n.input(), next = n.input(), rail = n.supply (supplyVolts);
            const auto emitter = n.node(), left = n.node(), bassTop = n.node(), bassWiper = n.node(), bassEnd = n.node(), sum = n.node();
            const auto trebleWiper = n.node(), t = n.node(), right = n.node(), base2 = n.node(), collector = n.node(), emitter2 = n.node();
            transistor (n, rail, base, emitter);        // Q7
            n.resistor (emitter, ground, 39.0e3);       // R77
            n.capacitor (emitter, left, 1.0e-6);        // C64
            n.resistor (left, ground, 1.0e6);           // R79
            n.resistor (left, bassTop, 10.0e3);         // R78
            bassUp = n.resistor (bassTop, bassWiper, 50.0e3);   // VR7
            bassDown = n.resistor (bassWiper, bassEnd, 50.0e3);
            n.capacitor (bassTop, bassWiper, 39.0e-9);  // C65
            n.capacitor (bassWiper, bassEnd, 39.0e-9);  // C66
            n.resistor (bassWiper, sum, 10.0e3);        // R80
            trebleUp = n.resistor (left, trebleWiper, 50.0e3);  // VR8
            trebleDown = n.resistor (trebleWiper, right, 50.0e3);
            n.capacitor (trebleWiper, t, 3.9e-9);       // C67
            n.resistor (t, sum, 4.7e3);                 // R81
            n.resistor (bassEnd, right, 10.0e3);        // R82
            n.capacitor (collector, right, 4.7e-6);     // C69
            n.capacitor (sum, base2, 4.7e-6);           // C68
            n.resistor (rail, base2, 68.0e3);           // R84
            n.resistor (base2, ground, 27.0e3);         // R83
            transistor (n, collector, base2, emitter2); // Q8
            n.resistor (rail, collector, 3.9e3);        // R85
            n.resistor (emitter2, ground, 2.2e3);       // R87
            n.capacitor (emitter2, ground, 47.0e-6);    // C70
            n.resistor (collector, next, 22.0e3);       // R86
            n.output (collector);
        }
        {
            auto& n = toSprings.net;
            const auto in = n.input(), a = n.node(), b = n.node();
            n.resistor (in, a, 330.0e3);                // R50
            n.resistor (a, ground, 22.0e3);             // R51
            n.capacitor (a, b, 2.2e-9);                 // C40
            n.resistor (b, ground, 100.0e3);            // R52
            n.output (b);
        }
        {
            auto& n = coil.net;
            const auto in = n.input(), a = n.node(), b = n.node();
            n.resistor (in, a, 10.0);                   // R59
            n.resistor (a, b, 0.8);                     // the first coil of the springs, 10 ohms at 1 kHz
            n.inductor (b, ground, 1.45e-3);
            n.output (in, a);                           // volts across R59
        }
        {
            auto& n = fromSprings.net;
            const auto in = n.input(), next = n.input(), rail = n.supply (supplyVolts);
            const auto a = n.node(), b = n.node(), base = n.node(), collector = n.node(), emitter = n.node(), top = n.node(), wiper = n.node();
            n.resistor (in, a, 200.0);                  // the second coil, 2575 ohms at 1 kHz
            n.inductor (a, b, 0.4);
            n.capacitor (b, base, 470.0e-9);            // C48
            n.resistor (collector, base, 390.0e3);      // R56
            n.resistor (base, ground, 120.0e3);         // R55
            transistor (n, collector, base, emitter);   // Q10
            n.resistor (rail, collector, 10.0e3);       // R58
            n.resistor (emitter, ground, 1.0e3);        // R57
            n.capacitor (emitter, ground, 47.0e-6);     // C49
            n.capacitor (collector, top, 4.7e-6);       // C50
            n.resistor (top, wiper, 25.0e3);            // VR10, at the back of the machine
            n.resistor (wiper, ground, 25.0e3);
            n.capacitor (wiper, ground, 4.7e-9);        // C92
            springsOut = n.resistor (wiper, next, 100.0e3);     // SW1a, R11
            n.output (wiper);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), springs = n.input(), direct = n.input(), echoes = n.input(), rail = n.supply (supplyVolts);
            const auto wiper = n.node(), pot = n.node(), sum = n.node(), reverb = n.node(), base = n.node(), collector = n.node(), emitter = n.node();
            const auto a = n.node(), mix = n.node(), b = n.node(), follower = n.node(), c = n.node(), t1 = n.node(), t2 = n.node();
            const auto high = n.node();
            n.resistor (in, wiper, 8.2e3);              // R13 and VR3 once more: the switch SW3 leads them here or to the echo, never to both
            n.capacitor (in, wiper, 1.0e-9);            // C91
            normalTop = n.resistor (wiper, pot, 5.0e3);
            normalBottom = n.resistor (wiper, ground, 5.0e3);
            toNormal = n.resistor (pot, sum, open);     // SW3
            springsIn = n.resistor (springs, reverb, 100.0e3);  // SW1a, R11
            reverbTop = n.resistor (sum, reverb, 25.0e3);       // VR9
            reverbBottom = n.resistor (reverb, ground, 25.0e3);
            n.capacitor (sum, base, 1.0e-6);            // C1
            n.resistor (collector, base, 220.0e3);      // R5
            n.capacitor (collector, base, 47.0e-12);    // C2
            n.resistor (base, ground, 47.0e3);          // R6
            transistor (n, collector, base, emitter);   // Q11
            n.resistor (rail, collector, 27.0e3);       // R8
            n.resistor (emitter, ground, 560.0);        // R7
            n.capacitor (emitter, ground, 10.0e-6);     // C4
            n.capacitor (collector, a, 470.0e-9);       // C3
            n.resistor (a, mix, 27.0e3);                // R9
            n.resistor (direct, b, 15.0e3);             // R10
            n.capacitor (b, mix, 330.0e-9);             // C6
            n.resistor (echoes, mix, 22.0e3);           // R86
            transistor (n, rail, mix, follower);        // Q9
            n.resistor (follower, ground, 4.7e3);       // R88
            n.capacitor (follower, c, 10.0e-6);         // C72
            n.resistor (c, t2, 1.0e3);                  // the filter FL-7 takes away what is left of the bias, 60 kHz
            n.resistor (t2, high, 1.0e3);
            n.capacitor (t2, ground, 4.4e-9);
            n.capacitor (c, t1, 2.2e-9);
            n.capacitor (t1, high, 2.2e-9);
            n.resistor (t1, ground, 470.0);
            n.resistor (high, ground, 3.3e3 + 1.5e3 + 560.0);   // R92, R91, R90
            n.resistor (high, ground, 1.0e6);           // what the machine is plugged into
            n.output (high);
            n.output (reverb);
            n.output (b);
            n.output (mix);
        }
    }

    /** The first head comes 69 to 177 ms later, says the manual of Universal Audio's model, the others 131 to 337 and 189 to 489 ms. The service
        notes give 12 to 40 cm/s, "approx.". Both together put the heads where they are. */
    static constexpr double slowest = 0.124, fastest = 0.318;
    static constexpr double metresPerSecond (double rate)   { return slowest + (fastest - slowest) * rate; }
    /** How long after the recording head the tape passes a playback head (0...2). */
    static constexpr double seconds (int head, double rate) { return tapeType().places[(size_t) head] / metresPerSecond (rate); }

    static constexpr bool plays (int mode, int head)
    {
        constexpr std::array<int, modes> heads { 1, 2, 4, 2 + 4, 1, 2, 4, 1 + 2, 2 + 4, 1 + 4, 1 + 2 + 4, 0 };
        return (heads[(size_t) mode] >> head & 1) != 0;
    }

    static constexpr bool hasReverb (int mode)              { return mode > 3; }

    void prepare (double sampleRate, const Controls& c)
    {
        using dsp::circuit::Pair;
        stepsPerSecond = sampleRate;
        switches.prepare (sampleRate);
        fadeStep = 1.0 / (0.010 * sampleRate);
        averageStep = 1.0 / (0.075 * sampleRate);
        aim (c);
        switches.jump();
        apply (c);
        const auto zero = Pair (0.0);
        input.prepare (sampleRate, { zero, zero, zero });
        const auto recorded = recording.prepare (sampleRate, { zero, playback.prepare (sampleRate, { zero })[0] });
        toSprings.prepare (sampleRate, 0.0);
        coil.prepare (sampleRate, 0.0);
        fromSprings.prepare (sampleRate, { zero, zero });

        // The last two pull at each other also at rest.
        restingMix = Pair (9.7);
        for (int i = 0; i < 5; ++i)
            restingMix = output.prepare (sampleRate, { zero, zero, zero, tone.prepare (sampleRate, { recorded[2], restingMix })[0] })[3];

        tape.prepare (sampleRate);
        tank.prepare (sampleRate);
        reset (c);
    }

    void reset (const Controls& c)
    {
        using dsp::circuit::Pair;
        aim (c);
        switches.jump();
        apply (c);
        forAll ([] (auto& s) { s.reset(); });
        tape.reset();
        tank.reset();
        topBefore = directBefore = reverbBefore = Pair (0.0);
        mixBefore = restingMix;
        heads = wantedHeads;
        loudness = wantedLoudness;
        speed = nextSpeed = held > 0.0 ? held : wantedSpeed;
        perStep = 0.0;
        motor = wantedSpeed;
        roller = shaft = wander = 0.0;
        noise = 201;
        untilMotor = 0;
        meter = average = 0.0;
    }

    void setControls (const Controls& c)
    {
        aim (c);
        apply (c);
        forAll ([] (auto& s) { s.refresh(); });
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;

        if (switches.process())
        {
            switchOver();
            input.refresh();
            fromSprings.refresh();
            output.refresh();
        }

        if (untilMotor-- == 0)
            moveMotor();

        speed += perStep;
        for (size_t i = 0; i < 3; ++i)
            heads[i] += juce::jlimit (-fadeStep, fadeStep, wantedHeads[i] - heads[i]);

        loudness += juce::jlimit (-fadeStep, fadeStep, wantedLoudness - loudness);

        const auto direct = input.process ({ volts, topBefore, directBefore })[0];
        const auto played = playback.process ({ tape.play (speed, heads) })[0];
        const auto recorded = recording.process ({ direct, played });
        tape.record (recorded[0]);
        topBefore = recorded[1];
        const auto toned = tone.process ({ recorded[2], mixBefore })[0];

        const auto driven = tanh (toSprings.process (direct) * Pair (driverGain / driverVolts)) * Pair (driverVolts);
        const auto amperes = coil.process (driven) * Pair (1.0 / 10.0);
        const auto springs = plainSprings > 0.0 ? amperes * Pair (plainSprings) : tank.process (amperes);
        const auto returned = fromSprings.process ({ springs, reverbBefore })[0];

        const auto out = output.process ({ volts, returned, direct, toned });
        reverbBefore = out[1];
        directBefore = out[2];
        mixBefore = out[3];
        const auto level = abs (recorded[3]).largest();
        meter = juce::jmax (meter, level);
        average += (level - average) * averageStep;
        return out[0] * Pair (loudness);
    }

    /** The highest level at the meter since the last call. 1: a tone that brings its needle to 0. */
    double takeLevel()                                  { return std::exchange (meter, 0.0) / meterVolts; }
    /** Where that needle is now: 1 at 0 VU. */
    double getAverage() const                           { return average * 0.5 * juce::MathConstants<double>::pi / meterVolts; }

    /** For tests: the tape runs at this speed in metres per second, without any drift. 0: it is free again. */
    void holdSpeed (double metres)                      { held = metres; }
    /** For tests: a resistance in place of the springs, volts per ampere. 0: springs. */
    void replaceSprings (double ohms)                   { plainSprings = ohms; }
    /** For tests: metres per second. */
    double getSpeed() const                             { return speed; }

    template <typename Function>
    void forAll (Function&& f)                          { f (input); f (recording); f (playback); f (tone); f (toSprings); f (coil); f (fromSprings); f (output); }

private:
    static void transistor (dsp::circuit::Netlist& n, int collector, int base, int emitter)
    {
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, collector, collector, emitter);   // collector current
    }

    static void upsideDown (dsp::circuit::Netlist& n, int collector, int base, int emitter)
    {
        n.port (emitter, base, emitter, base);
        n.port (collector, base, emitter, collector);
    }

    static constexpr dsp::Tape::Type tapeType()
    {
        return { 0.3e-3, 3.2e-6, 13.335e-6, 3.12e-6, { 0.0219, 0.0418, 0.0606 } };
    }

    /** The knobs. */
    void apply (const Controls& c)
    {
        const auto turn = [] (auto& section, int top, int bottom, double ohms, double position)
        {
            section.setOhms (top, ohms * (1.0 - position));
            section.setOhms (bottom, ohms * position);
        };

        turn (input, instrumentTop, instrumentBottom, 10.0e3, c.instrument);
        turn (input, mic1Top, mic1Bottom, 1.0e3, c.mic1);
        turn (input, mic2Top, mic2Bottom, 1.0e3, c.mic2);
        turn (recording, intensityTop, intensityBottom, 20.0e3, c.intensity);
        turn (recording, echoTop, echoBottom, 20.0e3, c.echo);
        turn (tone, bassUp, bassDown, 100.0e3, c.bass);
        turn (tone, trebleUp, trebleDown, 100.0e3, c.treble);
        turn (output, normalTop, normalBottom, 10.0e3, c.instrument);
        turn (output, reverbTop, reverbBottom, 50.0e3, c.reverb);
        switchOver();
    }

    void switchOver()
    {
        input.setOhms (toEcho, 47.0e3 + switches[0]);
        output.setOhms (toNormal, switches[1]);
        fromSprings.setOhms (springsOut, 100.0e3 + switches[2]);
        output.setOhms (springsIn, 100.0e3 + switches[2]);
    }

    /** The switches and the motor. They take their time. */
    void aim (const Controls& c)
    {
        switches.aim ({ c.normal ? open : closed, c.normal ? closed : open, hasReverb (c.mode) ? closed : open });
        wantedSpeed = metresPerSecond (c.rate);

        wantedLoudness = c.level == 0 ? 1.0 : (c.level == 1 ? 1.5e3 + 560.0 : 560.0) / (3.3e3 + 1.5e3 + 560.0);     // SW4

        for (int i = 0; i < 3; ++i)
            wantedHeads[(size_t) i] = plays (c.mode, i) ? 1.0 : 0.0;
    }

    /** The motor is heavy: it takes seconds to reach a new speed. Its shaft and the rubber roller are never quite round, and the loose tape
        in its tank rubs now more, now less. */
    void moveMotor()
    {
        constexpr auto turn = juce::MathConstants<double>::twoPi;
        const auto seconds = motorInterval / stepsPerSecond;
        untilMotor = motorInterval - 1;
        speed = nextSpeed;
        motor += (wantedSpeed - motor) * (1.0 - std::exp (-seconds / (wantedSpeed < motor ? 1.34 : 1.75)));

        const auto wrap = [] (double x) { return x >= turn ? x - turn : x; };
        roller = wrap (roller + seconds * motor / 0.0170);      // radius in metres
        shaft = wrap (shaft + seconds * motor / 0.0025);
        const auto share = turn * 0.7 * seconds;                // below 0.7 Hz
        noise = noise * 1664525u + 1013904223u;
        wander += share * (std::sqrt (24.0 / share) * (noise / 4294967296.0 - 0.5) - wander);  // 1 on average

        nextSpeed = held > 0.0 ? held : motor * (1.0 + 0.0012 * std::sin (roller) + 0.0008 * std::sin (shaft) + 0.0015 * wander);
        perStep = (nextSpeed - speed) / motorInterval;
    }

    using Bjt = dsp::circuit::Bjt;

    static constexpr double supplyVolts = 17.0;
    static constexpr double currentAdjustment = 0.5, repeatsAdjustment = 12.0e3;    // VR11 and VR12, set as the service notes ask for
    static constexpr double driverGain = 122.0, driverVolts = 4.4;  // TA7200P with 100k and 820 ohms, on 11 V
    static constexpr double meterVolts = 0.614;                     // at pin 13 with a tone of -50 dBm at a microphone input
    static constexpr double closed = 1.0, open = 1.0e9;             // ohms of a switch
    static constexpr int motorInterval = 32;

    static inline const Bjt npn { 1.0e-14, 300.0, 1.0, 100.0 };     // 2SC828, 2SC1000
    static inline const Bjt pnp { 1.0e-14, 300.0, 4.0, 100.0 };     // 2SA493, 2SA733

    dsp::circuit::MultiSection<10, 3, 1, Bjt, Bjt, Bjt> input { npn, pnp, npn };
    dsp::circuit::MultiSection<12, 2, 4, Bjt, Bjt> recording { npn, npn };
    dsp::circuit::MultiSection<9, 1, 1, Bjt, Bjt, Bjt> playback { npn, pnp, npn };
    dsp::circuit::MultiSection<7, 2, 1, Bjt, Bjt> tone { npn, npn };
    dsp::circuit::Section<1> toSprings, coil;
    dsp::circuit::MultiSection<5, 2, 1, Bjt> fromSprings { npn };
    dsp::circuit::MultiSection<10, 4, 4, Bjt, Bjt> output { npn, npn };
    dsp::Tape tape { tapeType() };
    /** Accutronics 8AB2D1A, sold for this machine: 9 inches, "medium". The time through its springs is not published, so it is ours. */
    dsp::SpringTank tank { { { 0.0232, 0.0291 }, 3.2, 0.185 } };
    dsp::circuit::Glides<3> switches;

    double stepsPerSecond = wantedRate, fadeStep = 0.0, held = 0.0, plainSprings = 0.0, meter = 0.0, average = 0.0, averageStep = 0.0;
    double speed = fastest, nextSpeed = fastest, wantedSpeed = fastest, motor = fastest, perStep = 0.0, roller = 0.0, shaft = 0.0, wander = 0.0;
    std::array<double, 3> heads {}, wantedHeads {};
    double loudness = 1.0, wantedLoudness = 1.0;
    dsp::circuit::Pair topBefore { 0.0 }, directBefore { 0.0 }, reverbBefore { 0.0 }, mixBefore { 0.0 }, restingMix { 0.0 };
    juce::uint32 noise = 201;
    int untilMotor = 0;
    int instrumentTop = 0, instrumentBottom = 0, toEcho = 0, mic1Top = 0, mic1Bottom = 0, mic2Top = 0, mic2Bottom = 0;
    int intensityTop = 0, intensityBottom = 0, echoTop = 0, echoBottom = 0, bassUp = 0, bassDown = 0, trebleUp = 0, trebleDown = 0;
    int normalTop = 0, normalBottom = 0, toNormal = 0, springsOut = 0, springsIn = 0, reverbTop = 0, reverbBottom = 0;
};
}
