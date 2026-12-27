#pragma once

#include "dsp/Section.h"
#include "dsp/Tape.h"

namespace barulheira
{
/** The circuit of a Maestro Echoplex EP-3, serial numbers 12961 to 28591, as the drawing in its service manual shows it.

    A field effect transistor amplifies the guitar. From there one way goes to the output and one to the recording head. What the
    playback head feels is amplified and straightened by two transistors, and goes to the output and back onto the tape. The tape
    always runs at the same speed. It is the recording head that slides, and with it the time between a note and its echo.
    Volts in, volts out. tests/spice/vaivem.py holds the same circuit for ngspice.

    Where the two sections pull at the same point, the first one gets the voltage at the other end of the resistor from the steps before.
*/
class VaivemCircuit
{
public:
    static constexpr bool neverRests = true;            // the tape never runs quite steadily

    static constexpr double wantedRate = 192000.0;

    struct Controls
    {
        double sustain, record, volume, delay;          // knobs 0...1
    };

    /** 8 inches per second, and the shortest and longest echo that go with it. */
    static constexpr double metresPerSecond = 0.2032, shortest = 0.060, longest = 0.600;
    static constexpr double seconds (double delay)      { return shortest + (longest - shortest) * delay; }

    VaivemCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = recording.net;
            const auto in = n.input(), mixer = n.input(), echoes = n.input(), rail = n.supply (supplyVolts), quiet = n.supply (quietVolts);
            const auto a = n.node(), gate = n.node(), source = n.node(), drain = n.node(), preamp = n.node(), wiper = n.node(), sum = n.node();
            const auto b = n.node(), base = n.node(), collector = n.node(), emitter = n.node(), c = n.node(), base2 = n.node(), d = n.node();
            const auto collector2 = n.node(), emitter2 = n.node(), e = n.node(), f = n.node(), head = n.node();
            n.capacitor (in, a, 47.0e-9);
            n.resistor (a, gate, 100.0e3);
            n.capacitor (gate, ground, 100.0e-12);
            n.resistor (gate, ground, 1.0e6);
            n.port (gate, source, drain, source);       // Q5
            n.resistor (source, ground, 3.3e3);
            n.resistor (quiet, drain, 22.0e3);
            n.capacitor (drain, preamp, 0.1e-6);
            n.resistor (preamp, mixer, 100.0e3);
            recordTop = n.resistor (preamp, wiper, 250.0e3);
            recordBottom = n.resistor (wiper, ground, 250.0e3);
            n.resistor (wiper, sum, 47.0e3);
            n.capacitor (preamp, sum, 2.0e-9);
            n.capacitor (echoes, b, 1.5e-9);
            n.resistor (b, sum, 470.0e3);

            n.capacitor (sum, base, 0.1e-6);
            n.resistor (base, ground, 47.0e3);
            n.resistor (collector, base, 470.0e3);
            transistor (n, collector, base, emitter);   // Q3
            n.resistor (quiet, collector, 22.0e3);
            n.resistor (emitter, ground, 1.0e3);
            n.capacitor (emitter, ground, 100.0e-6);
            n.capacitor (collector, c, 0.1e-6);
            n.resistor (c, base2, 22.0e3);
            n.capacitor (c, base2, 2.0e-9);
            n.resistor (rail, base2, 4.7e6);
            n.capacitor (base2, d, 0.33e-6);
            n.resistor (d, ground, 10.0e3);
            transistor (n, collector2, base2, emitter2);        // Q4
            n.resistor (rail, collector2, 10.0e3);
            n.resistor (emitter2, ground, 2.2e3);
            n.capacitor (emitter2, e, 3.0e-9);          // the more treble, the less is left at the emitter, up to 21 kHz
            n.inductor (e, ground, 18.0e-3);
            n.resistor (e, ground, 3.3e3);
            n.capacitor (collector2, f, 1.0e-6);
            n.inductor (f, head, 18.0e-3 + recordingHenries);   // the coil that keeps the bias of the head out of the amplifier, and the head
            n.resistor (head, ground, 70.0);
            n.output (head);
            n.output (preamp);
            n.output (sum);
        }
        {
            auto& n = playback.net;
            const auto in = n.input(), preamp = n.input(), sum = n.input(), rail = n.supply (supplyVolts);
            const auto a = n.node(), b = n.node(), base = n.node(), quiet = n.node(), collector = n.node(), emitter = n.node(), back = n.node();
            const auto collector2 = n.node(), emitter2 = n.node(), c = n.node(), played = n.node(), wiper = n.node(), d = n.node();
            const auto echoes = n.node(), direct = n.node(), out = n.node();
            n.resistor (in, a, 395.0);                  // the head
            n.inductor (a, b, playbackHenries);
            n.capacitor (b, base, 1.0e-6);
            n.resistor (base, emitter2, 470.0e3);
            n.resistor (rail, quiet, 10.0e3);
            n.capacitor (quiet, ground, 35.0e-6);
            n.resistor (quiet, collector, 22.0e3);
            transistor (n, collector, base, emitter);   // Q1
            n.resistor (emitter, back, 1.0e3);
            n.capacitor (emitter, back, 100.0e-6);
            n.resistor (back, ground, 100.0);
            transistor (n, collector2, collector, emitter2);    // Q2
            n.resistor (rail, collector2, 10.0e3);
            n.resistor (emitter2, ground, 3.3e3);
            n.capacitor (emitter2, ground, 100.0e-6);
            n.capacitor (collector2, c, 3.0e-9);        // turns the change of magnetism that a head feels back into the signal
            n.resistor (c, back, 18.0e3);

            n.capacitor (collector2, played, 20.0e-9);
            n.resistor (played, ground, 220.0e3);       // the trimmer for sound on sound
            sustainTop = n.resistor (played, wiper, 250.0e3);
            sustainBottom = n.resistor (wiper, ground, 250.0e3);
            n.capacitor (wiper, ground, 100.0e-12);
            n.capacitor (wiper, d, 1.5e-9);
            n.resistor (d, sum, 470.0e3);
            n.resistor (played, echoes, 220.0e3);
            n.resistor (echoes, ground, 100.0e3);
            n.capacitor (echoes, ground, 470.0e-12);
            volumeEchoes = n.resistor (echoes, ground, 250.0e3);        // one knob with its wiper at ground: it takes away the one or the other
            volumeDirect = n.resistor (direct, ground, 250.0e3);
            n.resistor (preamp, direct, 100.0e3);
            n.resistor (echoes, out, 100.0e3);
            n.resistor (direct, out, 100.0e3);
            n.resistor (out, ground, 1.0e6);            // what the machine is plugged into
            n.output (out);
            n.output (direct);
            n.output (wiper);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        const auto zero = Pair (0.0);
        stepsPerSecond = sampleRate;
        apply (c);
        recording.prepare (sampleRate, { zero, zero, zero });
        playback.prepare (sampleRate, { zero, zero, zero });
        tape.prepare (sampleRate);
        reset (c);
    }

    void reset (const Controls& c)
    {
        apply (c);
        forAll ([] (auto& s) { s.reset(); });
        tape.reset();
        directBack = wiperBack = {};
        place = wantedPlace;
        speed = nextSpeed = metresPerSecond;
        perStep = closer = nextCloser = closerPerStep = 0.0;
        roller = shaft = wander = 0.0;
        noise = 201;
        untilMotor = 0;
    }

    void setControls (const Controls& c)
    {
        apply (c);
        forAll ([] (auto& s) { s.refresh(); });
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        if (untilMotor-- == 0)
            moveMotor();

        speed += perStep;
        closer += closerPerStep;
        place -= closer / stepsPerSecond;

        const auto felt = tape.play (speed, place, closer);
        const auto recorded = recording.process ({ volts, directBack.next(), wiperBack.next() });
        tape.record (recorded[0] * Pair (1.0 / 70.0));
        const auto played = playback.process ({ felt, recorded[1], recorded[2] });
        directBack.take (played[1]);
        wiperBack.take (played[2]);
        return played[0];
    }

    /** For tests: the tape runs without any drift. */
    void holdSpeed()                                    { held = true; }
    /** For tests: metres per second. */
    double getSpeed() const                             { return speed; }

    template <typename Function>
    void forAll (Function&& f)                          { f (recording); f (playback); }

private:
    using Pair = dsp::circuit::Pair;
    using Bjt = dsp::circuit::Bjt;
    using Jfet = dsp::circuit::Jfet;

    /** A voltage that is not known yet: straight on from the last two. */
    struct Guess
    {
        Pair last { 0.0 }, before { 0.0 };
        Pair next() const                               { return last + last - before; }
        void take (Pair volts)                          { before = last; last = volts; }
    };

    static void transistor (dsp::circuit::Netlist& n, int collector, int base, int emitter)
    {
        n.port (base, emitter, base, emitter);          // base current
        n.port (base, collector, collector, emitter);   // collector current
    }

    /** The knobs. */
    void apply (const Controls& c)
    {
        const auto turn = [] (auto& section, int top, int bottom, double position)
        {
            section.setOhms (top, 500.0e3 * (1.0 - position));
            section.setOhms (bottom, 500.0e3 * position);
        };

        turn (playback, sustainTop, sustainBottom, c.sustain);
        turn (recording, recordTop, recordBottom, c.record);
        turn (playback, volumeDirect, volumeEchoes, dsp::circuit::audioTaper (c.volume));
        wantedPlace = metresPerSecond * seconds (c.delay);
    }

    /** The shaft and the rubber roller are never quite round, and the loose tape in its cartridge rubs now more, now less. The hand that
        slides the head takes a moment. It is never as fast as the tape, or the head would run over what it has just written. */
    void moveMotor()
    {
        constexpr auto turn = juce::MathConstants<double>::twoPi;
        const auto seconds = motorInterval / stepsPerSecond;
        untilMotor = motorInterval - 1;
        speed = nextSpeed;
        closer = nextCloser;

        const auto wrap = [] (double x) { return x >= turn ? x - turn : x; };
        roller = wrap (roller + seconds * metresPerSecond / 0.0125);    // radius in metres
        shaft = wrap (shaft + seconds * metresPerSecond / 0.0025);
        const auto share = turn * 0.7 * seconds;                        // below 0.7 Hz
        noise = noise * 1664525u + 1013904223u;
        wander += share * (std::sqrt (24.0 / share) * (noise / 4294967296.0 - 0.5) - wander);   // 1 on average

        nextSpeed = held ? metresPerSecond : metresPerSecond * (1.0 + 0.0012 * std::sin (roller) + 0.0008 * std::sin (shaft) + 0.0015 * wander);
        const auto far = place - wantedPlace;
        nextCloser = std::abs (far) < 1.0e-9 ? 0.0 : juce::jlimit (-0.8, 0.8, far / (0.03 * metresPerSecond)) * metresPerSecond;
        nextCloser = closer + (nextCloser - closer) * juce::jmin (1.0, seconds / 0.005);
        perStep = (nextSpeed - speed) / motorInterval;
        closerPerStep = (nextCloser - closer) / motorInterval;
    }

    static constexpr double supplyVolts = 22.0, quietVolts = 21.3;      // behind 1 kilohm, which feeds the first two transistors
    static constexpr double recordingHenries = 47.0e-3, playbackHenries = 0.32;
    static constexpr int motorInterval = 32;

    static constexpr dsp::Tape::Type tapeType()
    {
        return { 0.6e-3, 8.0e-6, 13.335e-6, 4.2e-6, { metresPerSecond * longest, 0.0, 0.0 } };
    }

    static inline const Bjt npn { 1.0e-14, 200.0, 1.0, 100.0 };         // TIS98
    static constexpr Jfet fet { 1.69e-3, -1.54 };                       // TIS58: a typical 4 mA, and the 1.1 V of the drawing

    dsp::circuit::MultiSection<14, 3, 3, Jfet, Bjt, Bjt> recording { fet, npn, npn };
    dsp::circuit::MultiSection<10, 3, 3, Bjt, Bjt> playback { npn, npn };
    dsp::Tape tape { tapeType() };

    double stepsPerSecond = wantedRate;
    double speed = metresPerSecond, nextSpeed = metresPerSecond, perStep = 0.0, roller = 0.0, shaft = 0.0, wander = 0.0;
    double place = metresPerSecond * longest, wantedPlace = place, closer = 0.0, nextCloser = 0.0, closerPerStep = 0.0;
    Guess directBack, wiperBack;                               // what the recording section gets back from the playback section
    juce::uint32 noise = 201;
    int untilMotor = 0;
    bool held = false;
    int recordTop = 0, recordBottom = 0, sustainTop = 0, sustainBottom = 0, volumeEchoes = 0, volumeDirect = 0;
};
}
