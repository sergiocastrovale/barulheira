#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of an Electro-Harmonix Micro Synthesizer: four voices, a filter that sweeps with every note, and an attack.

    A note goes through a preamp and a filter that leaves its fundamental. From that come an octave above (a full-wave
    rectifier), a square wave, and an octave below: a divider lets the guitar through during every second cycle, and holds its
    voltage during the others. The detectors that find the beginning and the end of a note move slowly, so they are calculated
    less often than the sound. Part numbers are those of New Sensor's drawing EC6000. Volts in, volts out.
    tests/spice/microbio.py holds the same circuit for ngspice.
*/
class MicrobioCircuit
{
    using Pair = dsp::circuit::Pair;
    using Sides = std::array<double, Pair::size>;

public:
    static constexpr bool neverRests = true;            // parts of it go on settling for longer than that

    using Source = dsp::circuit::GuitarSource::Kind;

    /** Sliders 0...1. gain: of the preamp, 1.6...30, which is a trimmer inside the pedal. */
    struct Controls { double trigger, sub, guitar, octave, square, delay, resonance, start, stop, rate, gain; bool bass; Source source; };

    static constexpr double wantedRate = 192.0e3;

    MicrobioCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = preamp.net;
            const auto in = n.input(), plug = guitar.add (n, in), plus = n.node(), minus = n.node(), out = n.node();
            n.resistor (plug, ground, 68.0e3);              // R2
            n.resistor (plug, plus, 4.7e3);                 // R1
            n.opAmp (plus, minus, out, bandwidth);          // U2A
            gainTop = n.resistor (out, minus, 80.0e3);      // TRIM1, R3
            gainBottom = n.resistor (minus, ground, 20.0e3);
            n.output (out);
        }
        {
            auto& n = fundamental.net;
            const auto in = n.input(), a = n.node(), b = n.node(), c = n.node(), out = n.node();
            const auto d = n.node(), e = n.node(), f = n.node(), g = n.node();
            n.resistor (in, a, 2.2e3);                      // R4
            n.capacitor (a, ground, 100.0e-9);              // C1
            n.resistor (a, b, 33.0e3);                      // R5
            n.capacitor (b, out, 22.0e-9);                  // C2
            n.resistor (b, c, 33.0e3);                      // R6
            n.capacitor (c, ground, 2.2e-9);                // C3
            n.idealOpAmp (c, out, out);                     // U2B
            n.resistor (out, d, 3.3e3);                     // R70
            n.capacitor (d, ground, 3.3e-9);                // C14
            n.resistor (d, e, 3.3e3);                       // R71
            n.capacitor (e, f, 100.0e-9);                   // C15
            n.resistor (f, ground, 6.8e3);                  // R72
            n.capacitor (out, g, 470.0e-9);                 // C4
            n.resistor (g, ground, 6.0e3);                  // R7 and R8, which end at the inputs of op amps
            n.output (out);
            n.output (d);
            n.output (e);
            n.output (g);
        }
        {
            auto& n = squarer.net;
            const auto in = n.input(), a = n.node(), minus = n.node(), out = n.node(), b = n.node(), c = n.node();
            n.resistor (in, a, 2.7e3);                      // R37
            n.capacitor (a, minus, 1.0e-6);                 // C18
            n.opAmp (ground, minus, out, bandwidth);        // U6A
            n.resistor (minus, out, 27.0e3);                // R38
            n.capacitor (out, b, 1.0e-6);                   // C13
            n.resistor (b, c, 2.7e3);                       // R39
            n.resistor (c, ground, 10.0e3);                 // R40
            n.capacitor (c, ground, 47.0e-9);               // C19
            n.output (c);
        }
        {
            auto& n = mixer.net;
            const auto direct = n.input(), above = n.input(), squared = n.input(), held = n.input();
            const auto a = n.node(), b = n.node(), c = n.node(), d = n.node(), e = n.node(), f = n.node();
            const auto buffered = n.node(), g = n.node(), h = n.node(), i = n.node(), sum = n.node(), negative = n.supply (lowest);
            n.capacitor (above, a, 470.0e-9);           // C11
            n.resistor (a, ground, 820.0);                  // R21
            n.capacitor (a, b, 82.0e-9);                    // C12
            n.resistor (b, ground, 4.7e3);                  // R22
            levels[octave] = fader (n, b, c, ground);       // P4
            n.resistor (c, sum, 8.2e3);                     // R23
            n.resistor (squared, d, 10.0e3);                // R41, whose current comes from U8
            levels[square] = fader (n, d, e, ground);       // P5
            n.resistor (e, sum, 13.0e3);                    // R42
            n.resistor (held, buffered, followerOhms);      // Q6
            n.resistor (buffered, negative, 12.0e3);        // R86
            n.resistor (buffered, ground, 27.47e3);         // R85, R84
            n.capacitor (buffered, g, 1.0e-6);              // C28
            levels[sub] = fader (n, g, h, ground);          // P2
            n.resistor (h, i, 10.0e3);                      // R89
            n.capacitor (i, ground, 82.0e-9);               // C33
            n.resistor (i, sum, 10.0e3);                    // R99
            levels[direct_] = fader (n, direct, f, ground); // P3
            n.resistor (f, sum, 13.0e3);                    // R93
            n.resistor (sum, ground, 470.0);                // R44
            n.output (sum);
            n.output (buffered);
        }
        {
            auto& n = filter.net;
            const auto in = n.input(), negative = n.supply (lowest);
            const auto minus = n.node(), first = n.node(), out1 = n.node(), wiper = n.node(), plus = n.node(), second = n.node(), out2 = n.node();
            amplifier (n, in, minus, first, out1, negative);        // U10, C21, R48
            n.resistor (minus, ground, 1.0e3);              // R45
            n.resistor (out1, minus, 330.0e3);              // R47
            damping = fader (n, out1, wiper, ground);       // P7
            n.resistor (wiper, minus, 47.0e3);              // R92
            n.resistor (out1, plus, 47.0e3);                // R49
            n.resistor (plus, ground, 1.0e3);               // R50
            amplifier (n, plus, ground, second, out2, negative);    // U11, C22, R52
            n.resistor (out2, minus, 47.0e3);               // R54
            n.output (out2);
        }
        {
            auto& n = lastPole.net;
            const auto in = n.input(), negative = n.supply (lowest), minus = n.node(), within = n.node(), out = n.node(), a = n.node(), b = n.node();
            n.resistor (in, minus, 47.0e3);                 // R53
            n.resistor (minus, ground, 1.0e3);              // R55
            n.resistor (out, minus, 47.0e3);                // R57
            amplifier (n, ground, minus, within, out, negative);    // U12, C23, R58
            n.capacitor (out, a, 1.0e-6);                   // C25
            n.resistor (a, b, 47.0e3);                      // R100
            n.resistor (b, ground, 1.0e3);                  // R101
            n.output (b);
        }
        {
            auto& n = detector.net;
            const auto in = n.input(), a = n.node(), b = n.node(), c = n.node(), d = n.node(), smooth = n.node();
            const auto minus = n.node(), within = n.node(), logarithm = n.node(), e = n.node(), wiper = n.node(), negative = n.supply (lowest);
            n.resistor (in, a, 560.0);                      // R11
            n.capacitor (a, ground, 4.7e-6);                // C10
            n.resistor (a, b, 3.3e3);                       // R14
            smoothing[0] = n.capacitor (b, ground, 1.0e-6); // C6
            n.resistor (b, c, 22.0e3);                      // R15
            smoothing[1] = n.capacitor (c, smooth, 470.0e-9);       // C7
            n.resistor (c, d, 22.0e3);                      // R16
            smoothing[2] = n.capacitor (d, ground, 56.0e-9);        // C8
            n.idealOpAmp (d, smooth, smooth);               // U4B
            n.resistor (smooth, minus, 1.0e3);              // R17
            n.resistor (minus, negative, 22.0e3);           // R18
            n.port (logarithm, within);                     // D4...D7
            n.resistor (within, minus, 2.3);
            n.resistor (logarithm, minus, 10.0e6);          // only for the solver, which starts without any current
            n.idealOpAmp (ground, minus, logarithm);        // U4A
            n.capacitor (logarithm, e, 1.0e-6);             // C9
            n.resistor (e, ground, 2.2e3);                  // R36
            sensitivity = fader (n, e, wiper, ground);      // P1
            n.output (a);
            n.output (smooth);
            n.output (wiper);
        }
        {
            auto& n = envelope.net;
            const auto silence = n.input(), negative = n.supply (lowest), positive = n.supply (highest);
            const auto base = n.node(), top = n.node(), charge = n.node(), collector = n.node(), emitter = n.node();
            n.resistor (silence, base, 8.2e3);              // R96
            n.resistor (base, negative, 820.0);             // R97
            transistor (n, top, base, negative);            // Q4
            n.resistor (positive, top, 22.0e3);             // R98
            n.port (charge, top);                           // D15
            n.capacitor (charge, negative, 10.0e-6);        // C29
            n.resistor (positive, collector, 47.0);         // R94
            transistor (n, collector, top, emitter);        // Q3
            slowness = n.resistor (emitter, charge, 1.0);   // P6
            n.resistor (charge, negative, 47.0e3 * 401.0);  // the base of Q5
            n.output (charge);
        }
        {
            auto& n = sweep.net;
            const auto start = n.input(), attack = n.input(), positive = n.supply (highest), negative = n.supply (lowest);
            const auto target = n.node(), back = n.node(), charge = n.node(), middle = n.node(), line = n.node(), filters = n.node(), program = n.node(), zener = n.node(), wiper = n.node();
            n.resistor (back, ground, 1.0e3);               // R60
            n.resistor (positive, back, 680.0e3);           // R61
            startResistance = n.resistor (start, target, 5.0e3);    // P8, R64, R66, R67
            n.port (back, target, ground, charge);          // U13
            n.port (back, target);                          // the difference of its input currents
            n.port (target, ground);                        // Q2
            n.capacitor (charge, negative, 10.0e-6);        // C24
            n.port (charge, middle, positive, middle);      // Q12 inside of U13
            n.resistor (middle, line, 47.0e3);
            n.port (middle, line, back, line);              // Q13
            n.port (charge, negative);                      // D14
            n.resistor (line, filters, 1.1e3);              // R46, R51, R56
            n.port (filters, negative);                     // the program inputs of U10, U11, U12
            n.resistor (line, wiper, 2.2e3);                // R59
            slowSweep = n.resistor (wiper, program, 1.0);   // P10
            n.port (program, negative);                     // the program input of U13
            n.resistor (positive, program, 22.0e6);         // R63
            kick = n.resistor (program, zener, 2.2e3);      // R62
            n.port (attack, zener);                         // D12
            n.output (line);
        }
    }

    void prepare (double sampleRate, const Controls& c)
    {
        step = 1.0 / sampleRate;
        interval = juce::jmax (1, juce::roundToInt (sampleRate / controlRate));
        slowStep = step * interval;
        rectifierShare = 1.0 - std::exp (-step / (27.0e3 * 1.8e-9));
        chargeShare = 1.0 - std::exp (-step / (220.0 * 4.7e-6));
        leakShare = 1.0 - std::exp (-step / (10.22e3 * 4.7e-6));
        followShare = 1.0 - std::exp (-slowStep / (220.0 * 4.7e-6));

        set (c);
        const Pair zero (0.0);
        preamp.prepare (sampleRate, { zero });
        fundamental.prepare (sampleRate, { zero });
        squarer.prepare (sampleRate, { zero });

        // The follower rests where the divided voltage at its output is zero.
        const auto load = 1.0 / followerOhms + 1.0 / 12.0e3 + 1.0 / 27.47e3;
        restingHold = -lowest / 12.0e3 * followerOhms;
        restingFollower = mixer.prepare (sampleRate, { zero, zero, zero, Pair (restingHold) })[1].largest();
        followerGain = 1.0 / followerOhms / load;

        detector.prepare (1.0 / slowStep, { zero });
        envelope.prepare (1.0 / slowStep, { Pair (silent - diodeDrop) });

        setProgram (Pair (1.0e-5));
        std::get<2> (sweep.devices) = { Pair (resting()), Pair (1.0 / switchOhms) };
        // The solver cannot find a point where such a steep amplifier rests. One that is less steep rests at the same.
        std::get<0> (sweep.devices).wide = 100.0;
        sweep.prepare (1.0 / slowStep, { Pair (startVolts), Pair (quietOutput) });
        std::get<0> (sweep.devices).wide = 1.0;

        for (int i = 0; i < 2000; ++i)
        {
            setProgram (max (sweep.portCurrent (programPort), Pair (0.0)));
            sweep.deviceChanged();
            sweep.process ({ Pair (startVolts), Pair (quietOutput) });
        }

        sweep.settle();
        restingCurrent = sweep.portCurrent (filterPort) * Pair (1.0 / 3.0);
        restingProgram = sweep.portCurrent (programPort);
        setFilterCurrent (restingCurrent);
        filter.prepare (sampleRate, { zero });
        lastPole.prepare (sampleRate, { zero });
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.reset(); });
        setProgram (restingProgram);
        std::get<2> (sweep.devices) = { Pair (resting()), Pair (1.0 / switchOhms) };
        sweep.deviceChanged();

        filterCurrent = nextFilterCurrent = restingCurrent;
        setFilterCurrent (filterCurrent);
        filter.deviceChanged();
        lastPole.deviceChanged();

        outputCurrent = nextOutputCurrent = squareCurrent = nextSquareCurrent = filterStep = outputStep = squareStep = Pair (0.0);
        rectified = rectifiedSum = beforeRectifier = beforeSquare = beforeOutput = beforeSignal = Pair (0.0);
        follower = Pair (restingFollower);
        hold = Pair (restingHold);
        holdSlope = Pair (0.0);
        peakHeld = Pair (0.0);
        quiet = Comparator (highOutput);
        ended = begun = Comparator (quietOutput);
        halves.fill ({});
        untilSlow = interval;
    }

    void setControls (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.refresh(); });
    }

    Pair process (Pair volts)
    {
        const auto signal = preamp.process ({ volts })[0];
        const auto [low, comparing, following, toRectifier] = fundamental.process ({ signal });

        // The exact mean of the rectified voltage during the step, so its corners do not alias.
        const auto mean = meanOfAbsolute (beforeRectifier, toRectifier);
        beforeRectifier = toRectifier;
        rectified = max (rectified + (mean * Pair (-1.8) - rectified) * Pair (rectifierShare), Pair (quietOutput));
        rectifiedSum = rectifiedSum + rectified;

        if (--untilSlow == 0)
        {
            untilSlow = interval;
            updateSlowParts();
        }

        filterCurrent = filterCurrent + filterStep;
        outputCurrent = outputCurrent + outputStep;
        squareCurrent = squareCurrent + squareStep;
        setFilterCurrent (filterCurrent);

        const auto shaped = squarer.process ({ low })[0];
        const auto squared = squareCurrent * saturate (beforeSquare, shaped) * Pair (10.0e3);
        const auto mixed = mixer.process ({ signal, rectified, squared, trackAndHold (signal, comparing, following) });
        follower = mixed[1];

        filter.deviceChanged();
        lastPole.deviceChanged();
        const auto filtered = lastPole.process ({ filter.process ({ mixed[0] })[0] })[0];
        return outputCurrent * saturate (beforeOutput, filtered) * Pair (1.0e3);        // U14, R28
    }

    /** For tests: the current that sets the frequency of the filter, in amperes. */
    double getFilterCurrent() const                         { return filterCurrent.largest(); }

    template <typename Function>
    void forAll (Function&& f)
    {
        f (preamp); f (fundamental); f (squarer); f (mixer); f (filter); f (lastPole); f (detector); f (envelope); f (sweep);
    }

private:
    using Netlist = dsp::circuit::Netlist;
    template <size_t ports> using Slopes = dsp::circuit::Slopes<ports>;

    enum Level { octave, square, sub, direct_ };

    static constexpr double lowest = -10.0, highest = 9.0;                              // supplies
    static constexpr double bandwidth = 3.0e6, speed = 1.7e6;                           // RC4558
    static constexpr double highOutput = 7.07, quietOutput = -8.07;                     // of an op amp used as a switch
    static constexpr double silent = highOutput, diodeDrop = 0.6;
    static constexpr double mirrors = 1.04, inputShare = 1.0 / 500.0;                   // CA3094
    static constexpr double followerShare = 0.92, followerOhms = 600.0;                 // 2N4302
    static constexpr double outputOhms = 100.0;                                         // of the RC4558, which matters at 4 mA
    static constexpr double switchOhms = 0.5;                                           // Q2
    static constexpr double controlRate = 48.0e3;
    static constexpr size_t filterPort = 6, programPort = 7;

    struct Fader { int top = 0, bottom = 0; };

    static Fader fader (Netlist& n, int top, int wiper, int bottom)
    {
        const auto first = n.resistor (top, wiper, 50.0e3);
        return { first, n.resistor (wiper, bottom, 50.0e3) };
    }

    template <typename Section>
    static void setFader (Section& s, Fader f, double position)
    {
        s.setOhms (f.top, 100.0e3 * (1.0 - position));
        s.setOhms (f.bottom, 100.0e3 * position);
    }

    static void transistor (Netlist& n, int collector, int base, int emitter)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    /** A CA3094 that charges 3.3 nF, with its Darlington transistor as output. */
    static void amplifier (Netlist& n, int plus, int minus, int inside, int out, int negative)
    {
        n.port (plus, minus, Netlist::ground, inside);
        n.capacitor (inside, Netlist::ground, 3.3e-9);
        n.port (inside, Netlist::ground);
        n.port (inside, out, Netlist::ground, out);
        n.resistor (out, negative, 8.2e3);
    }

    /** The transconductance amplifier of a CA3094. Port: between its inputs. */
    struct Transconductance
    {
        static constexpr size_t ports = 1;

        void evaluate (const Pair* v, Slopes<1>& s) const
        {
            const auto perVolt = Pair (1.0 / (wide * dsp::circuit::thermalVoltage));
            const auto bend = Pair (2.0) / (dsp::circuit::junctionExp (abs (v[0]) * perVolt) + Pair (1.0));     // 1 - tanh
            const auto most = program * Pair (mirrors);
            s.current[0] = withSign (most * (Pair (1.0) - bend), v[0]);
            s.slope[0][0] = most * bend * (Pair (2.0) - bend) * Pair (0.5) * perVolt + Pair (1.0e-12);
        }

        void limit (Pair*, const Pair*) const {}

        Pair program { 0.0 };
        double wide = 1.0;                                          // how much further its inputs reach
    };

    /** A junction that only conducts beyond a certain voltage: a Zener diode, or two transistors in a row. */
    struct ShiftedDiode
    {
        static constexpr size_t ports = 1;

        ShiftedDiode (double volts, double amperes, double emission) : shift (volts), at (amperes), junction (emission, amperes) {}

        void evaluate (const Pair* v, Slopes<1>& s) const
        {
            const auto a = dsp::circuit::junctionExp ((v[0] - Pair (shift)) * Pair (1.0 / junction.vt)) * Pair (at);
            s.current[0] = a;
            s.slope[0][0] = a * Pair (1.0 / junction.vt) + Pair (1.0e-12);
        }

        void limit (Pair* next, const Pair* last) const
        {
            next[0] = limitJunction (junction, next[0] - Pair (shift), last[0] - Pair (shift)) + Pair (shift);
        }

        double shift, at;
        dsp::circuit::JunctionLimit junction;
    };

    /** A transistor used as switch: it holds a voltage, or does nothing. */
    struct Switch
    {
        static constexpr size_t ports = 1;

        void evaluate (const Pair* v, Slopes<1>& s) const
        {
            s.current[0] = (v[0] - volts) * siemens;
            s.slope[0][0] = siemens + Pair (1.0e-12);
        }

        void limit (Pair*, const Pair*) const {}

        Pair volts { 0.0 }, siemens { 0.0 };
    };

    /** An op amp without feedback: its output runs from one end to the other, faster the more its inputs differ. */
    struct Comparator
    {
        explicit Comparator (double volts = quietOutput) : output (volts) {}

        void process (Pair difference, double seconds)
        {
            const auto most = Pair (speed * seconds);
            const auto move = (difference + before) * Pair (juce::MathConstants<double>::pi * bandwidth * seconds);
            output = min (max (output + min (max (move, Pair (0.0) - most), most), Pair (quietOutput)), Pair (highOutput));
            before = difference;
        }

        Pair output, before { 0.0 };
    };

    //==============================================================================
    static Pair meanOfAbsolute (Pair a, Pair b)
    {
        const auto x = abs (a), y = abs (b), sum = x + y;
        const auto crossing = (x * x + y * y) / (Pair (2.0) * sum + Pair (1.0e-30));
        // Without a crossing the mean is half the sum, and larger than that of a line through zero.
        const auto together = abs (a + b);
        Sides t, s, c, out;
        together.store (t.data()); sum.store (s.data()); crossing.store (c.data());
        for (size_t i = 0; i < Pair::size; ++i)
            out[i] = t[i] >= s[i] * (1.0 - 1.0e-12) ? 0.5 * s[i] : c[i];
        return Pair::load (out.data());
    }

    /** tanh, as the input of a CA3094 bends a signal, as mean of one step around the present. The signal is smooth, so the
        half step that is still to come is a straight line. */
    static Pair saturate (Pair& before, Pair now)
    {
        const auto half = (now - before) * Pair (0.5);
        before = now;
        constexpr auto scale = mirrors, perVolt = 0.5 / dsp::circuit::thermalVoltage;
        Sides n, h, out;
        (now * Pair (perVolt)).store (n.data());
        (half * Pair (perVolt)).store (h.data());

        for (size_t i = 0; i < Pair::size; ++i)
        {
            const auto logCosh = [] (double x) { const auto a = std::abs (x); return a + std::log1p (std::exp (-2.0 * a)); };
            out[i] = scale * (std::abs (h[i]) < 1.0e-3 ? std::tanh (n[i]) : (logCosh (n[i] + h[i]) - logCosh (n[i] - h[i])) / (2.0 * h[i]));
        }

        return Pair::load (out.data());
    }

    /** The current that flows through a resistor into the program input of a CA3094, or first through a transistor. */
    static double programCurrent (double volts, double ohms, double saturation, double junctions)
    {
        // With w = current * ohms / slope the equation of resistor and junction becomes w + log (w) = z.
        const auto slope = junctions * dsp::circuit::thermalVoltage, z = std::log (saturation * ohms / slope) + volts / slope;
        auto w = z > 1.0 ? z - std::log (z) : std::exp (z - std::exp (z));
        for (int i = 0; i < 2; ++i)
            w *= (1.0 + z - std::log (w)) / (1.0 + w);
        return w * slope / ohms;
    }

    //==============================================================================
    /** One side of the octave below. */
    struct Half
    {
        double top = 0.0, bottom = 0.0;                             // C16, C17
        double reset = quietOutput, set = quietOutput;              // U15A, U16B
        double resetBefore = 0.0, setBefore = 0.0;
        bool high = true, passing = true;                           // the two halves of the CD4013
        double gate = passingVolts, current = passingCurrent;       // C26
    };

    static constexpr double passingVolts = 9.2516, passingCurrent = 0.18254e-3;         // at rest, above the negative supply

    /** Moves the output of an op amp without feedback, and returns at which part of the step it passed the threshold of the CD4013. */
    double compare (double& output, double& before, double now) const
    {
        // From the end of its range, the output only starts to move once the sign has changed.
        auto area = 0.5 * (before + now);
        if (before * now < 0.0 && ((now > 0.0 && output <= quietOutput) || (now < 0.0 && output >= highOutput)))
            area = 0.5 * now * std::abs (now) / (std::abs (now) + std::abs (before));

        before = now;
        const auto most = speed * step, last = output;
        output = juce::jlimit (quietOutput, highOutput, last + juce::jlimit (-most, most, area * step * juce::MathConstants<double>::twoPi * bandwidth));
        return last < threshold && output >= threshold ? (threshold - last) / (output - last) : -1.0;
    }

    static constexpr double threshold = 0.5 * lowest;

    Pair trackAndHold (Pair signal, Pair comparing, Pair following)
    {
        Sides j1, j2, amperes;
        comparing.store (j1.data());
        following.store (j2.data());

        for (size_t i = 0; i < Pair::size; ++i)
        {
            auto& h = halves[i];
            h.top += (j2[i] - h.top) * (j2[i] > h.top ? chargeShare : leakShare);
            h.bottom += (j2[i] - h.bottom) * (j2[i] < h.bottom ? chargeShare : leakShare);

            const auto resetAt = compare (h.reset, h.resetBefore, j1[i] - h.top);
            const auto setAt = compare (h.set, h.setBefore, h.bottom - j1[i]);
            auto from = 0.0;

            if (setAt >= 0.0)
                h.high = false;

            if (resetAt >= 0.0 && ! std::exchange (h.high, true))
            {
                moveGate (h, resetAt * step);
                from = resetAt;
                h.passing = ! h.passing;
            }

            moveGate (h, (1.0 - from) * step);
            h.current = programCurrent (h.gate, 47.0e3, 4.0e-16, 1.0);
            amperes[i] = h.current;
        }

        // C27 follows the guitar as fast as that current allows. The loop closes over the follower.
        const auto perStep = Pair::load (amperes.data()) * Pair (mirrors * 0.5 * step / 3.3e-9);
        const auto offset = follower - hold * Pair (followerGain * followerShare);
        const auto scale = Pair (470.0 / 27.47e3 * 0.5 / dsp::circuit::thermalVoltage);
        const auto start = hold + holdSlope;
        auto next = hold;

        for (int i = 0; i < 3; ++i)
        {
            const auto x = (signal - offset - next * Pair (followerGain * followerShare)) * scale;
            const auto bend = Pair (2.0) / (dsp::circuit::junctionExp (abs (x) * Pair (2.0)) + Pair (1.0));
            const auto move = withSign (perStep * (Pair (1.0) - bend), x);
            const auto slope = perStep * bend * (Pair (2.0) - bend) * scale * Pair (followerGain * followerShare);
            next = next - (next - start - move) / (Pair (1.0) + slope);
            holdSlope = move;
        }

        hold = next;
        return hold * Pair (followerShare);
    }

    static void moveGate (Half& h, double seconds)
    {
        // R79 with the output resistance of the CD4013, and the load of R80.
        const auto from = h.passing ? -lowest : 0.0, load = h.current;
        const auto target = from - load * 4.1e3;
        h.gate = target + (h.gate - target) * std::exp (-seconds / (4.1e3 * 100.0e-9));
    }

    //==============================================================================
    void updateSlowParts()
    {
        const auto mean = rectifiedSum * Pair (1.0 / interval);
        rectifiedSum = Pair (0.0);
        const auto [level, smooth, trigger] = detector.process ({ mean });

        quiet.process (smooth - Pair (lowest / 821.0), slowStep);                           // U5A
        ended.process (Pair (lowest * 330.0 / 390.33e3) - trigger, slowStep);               // U7A
        begun.process (trigger - Pair (highest * 470.0 / 330.47e3), slowStep);              // U7B

        // C20 holds the peak for the square wave, until one of the detectors lets it go.
        const auto zero = Pair (0.0), peak = peakHeld;
        const auto release = [&] (const Comparator& c, double ohms, double drop) { return max (c.output - Pair (drop) - peak, zero) * Pair (slowStep / (ohms * 4.7e-6)); };
        peakHeld = peak + release (quiet, 120.0e3, 0.45) + release (ended, 6.8e3, 0.57);
        peakHeld = peakHeld + min (level - peakHeld, zero) * Pair (followShare);
        nextSquareCurrent = max (zero - peakHeld, zero) * Pair (300.0 / 301.0 / 22.0e3);    // Q1

        const auto charge = envelope.process ({ max (quiet.output, ended.output) - Pair (diodeDrop) })[0];

        // Q2 holds the filter at the stop frequency, except when a note begins.
        Sides attack, holding, charged, out;
        begun.output.store (attack.data());
        charge.store (charged.data());

        for (size_t i = 0; i < Pair::size; ++i)
        {
            holding[i] = attack[i] < stopVolts - 1.2 ? 1.0 / switchOhms : 0.0;
            out[i] = programCurrent (charged[i] - lowest, 47.0e3, 1.536e-15, 2.0);          // Q5 and U14
        }

        nextOutputCurrent = Pair::load (out.data());
        const auto program = max (sweep.portCurrent (programPort), zero), input = program * Pair (inputShare);
        setProgram (program);
        std::get<2> (sweep.devices) = { Pair (resting()) + input * Pair (1.0e3), Pair::load (holding.data()) };
        sweep.deviceChanged();
        sweep.process ({ Pair (startVolts) - input * Pair (startOhms - 1.0e3), begun.output });
        nextFilterCurrent = sweep.portCurrent (filterPort) * Pair (1.0 / 3.0);

        const Pair share (1.0 / interval);
        filterStep = (nextFilterCurrent - filterCurrent) * share;
        outputStep = (nextOutputCurrent - outputCurrent) * share;
        squareStep = (nextSquareCurrent - squareCurrent) * share;
    }

    /** What Q2 passes on at rest. It is saturated, and carries the current of R64. */
    double resting() const
    {
        const auto base = (stopVolts - 1.15 - quietOutput) / 12.0e3, collector = (stopVolts - startVolts) / startOhms;
        const auto ratio = collector / base;
        return stopVolts - dsp::circuit::thermalVoltage * std::log ((1.2 + ratio / 5.0) / (1.0 - ratio / 300.0));
    }

    void setProgram (Pair amperes)
    {
        std::get<0> (sweep.devices).program = amperes;
        std::get<1> (sweep.devices).program = amperes * Pair (inputShare / mirrors);
    }

    void setFilterCurrent (Pair amperes)
    {
        std::get<0> (filter.devices).program = std::get<3> (filter.devices).program = std::get<0> (lastPole.devices).program = amperes;
    }

    void set (const Controls& c)
    {
        guitar.set (preamp, c.source);
        constexpr auto trimmer = 100.47e3;
        preamp.setOhms (gainTop, trimmer * (1.0 - 1.0 / c.gain));
        preamp.setOhms (gainBottom, trimmer / c.gain);

        setFader (mixer, levels[octave], c.octave);
        setFader (mixer, levels[square], c.square);
        setFader (mixer, levels[sub], c.sub);
        setFader (mixer, levels[direct_], c.guitar);
        setFader (filter, damping, 1.0 - c.resonance);
        setFader (detector, sensitivity, c.trigger);
        detector.setFarads (smoothing[0], c.bass ? 2.2e-6 : 1.0e-6);
        detector.setFarads (smoothing[1], c.bass ? 1.0e-6 : 470.0e-9);
        detector.setFarads (smoothing[2], c.bass ? 100.0e-9 : 56.0e-9);
        envelope.setOhms (slowness, 100.0e3 * c.delay);
        sweep.setOhms (slowSweep, 100.0e3 * c.rate);
        sweep.setOhms (kick, (c.bass ? 12.0e3 : 2.2e3) + outputOhms);

        // P8 and P9 with the resistors behind them.
        const auto divided = [] (double position) { return lowest * position * 820.0 / (4.12e3 + 100.0e3 * position * (1.0 - position)); };
        const auto behind = 3.3e3 + 100.0e3 * c.start * (1.0 - c.start);
        startVolts = divided (c.start);
        startOhms = 4.7e3 + 820.0 * behind / (820.0 + behind);
        stopVolts = divided (c.stop);
        sweep.setOhms (startResistance, startOhms);
    }

    //==============================================================================
    using Limit = dsp::circuit::OutputLimit;
    using Rails = dsp::circuit::Rails;
    static inline const Limit rails { lowest, highest, 2.09 };
    static inline const Rails inside { lowest + 0.6, highest - 1.5 };                               // CA3094
    static inline const ShiftedDiode darlington { 1.3, 1.6e-3, 1.04 };
    static inline const dsp::circuit::Bjt npn { 5.9e-15, 400.0, 2.0, 1.0e6 };                       // 2N5088
    static inline const dsp::circuit::DiodePair::Type signalDiode { 2.52e-9, 1.752 };               // 1N4148

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::MultiSection<3, 1, 1, Limit> preamp { rails };
    dsp::circuit::MultiSection<6, 1, 4> fundamental;
    dsp::circuit::MultiSection<4, 1, 1, Limit> squarer { rails };
    dsp::circuit::MultiSection<4, 4, 2> mixer;
    dsp::circuit::MultiSection<2, 1, 1, Transconductance, Rails, ShiftedDiode, Transconductance, Rails, ShiftedDiode> filter { {}, inside, darlington, {}, inside, darlington };
    dsp::circuit::MultiSection<2, 1, 1, Transconductance, Rails, ShiftedDiode> lastPole { {}, inside, darlington };
    dsp::circuit::MultiSection<5, 1, 3, dsp::circuit::Diode> detector { dsp::circuit::DiodePair::Type { 2.52e-9, 4.0 * 1.752 } };
    dsp::circuit::MultiSection<1, 1, 1, dsp::circuit::Bjt, dsp::circuit::Diode, dsp::circuit::Bjt> envelope { npn, signalDiode, npn };
    dsp::circuit::MultiSection<1, 2, 1, Transconductance, Transconductance, Switch, dsp::circuit::Diode, dsp::circuit::Diode, ShiftedDiode, dsp::circuit::Diode, dsp::circuit::Diode, ShiftedDiode> sweep
    {
        {}, {}, {}, dsp::circuit::DiodePair::Type { 4.0e-16, 1.0 }, dsp::circuit::DiodePair::Type { 4.0e-15, 1.0 }, ShiftedDiode { 6.8, 1.0e-3, 1.0 },
        dsp::circuit::DiodePair::Type { 1.2e-15, 1.0 }, dsp::circuit::DiodePair::Type { 4.0e-16, 1.0 }, ShiftedDiode { 6.8, 1.0e-3, 1.0 }
    };

    std::array<Fader, 4> levels;
    Fader damping, sensitivity;
    std::array<int, 3> smoothing {};
    int startResistance = 0, gainTop = 0, gainBottom = 0, slowness = 0, slowSweep = 0, kick = 0;

    double step = 0.0, slowStep = 0.0;
    double rectifierShare = 0.0, chargeShare = 0.0, leakShare = 0.0, followShare = 0.0;
    double startVolts = 0.0, startOhms = 0.0, stopVolts = 0.0;
    double restingHold = 0.0, restingFollower = 0.0, followerGain = 0.0;
    int interval = 1, untilSlow = 1;

    Pair restingCurrent { 0.0 }, restingProgram { 0.0 };
    Pair filterCurrent { 0.0 }, outputCurrent { 0.0 }, squareCurrent { 0.0 };
    Pair nextFilterCurrent { 0.0 }, nextOutputCurrent { 0.0 }, nextSquareCurrent { 0.0 };
    Pair filterStep { 0.0 }, outputStep { 0.0 }, squareStep { 0.0 };
    Pair rectified { 0.0 }, rectifiedSum { 0.0 }, beforeRectifier { 0.0 }, beforeSquare { 0.0 }, beforeOutput { 0.0 }, beforeSignal { 0.0 };
    Pair follower { 0.0 }, hold { 0.0 }, holdSlope { 0.0 }, peakHeld { 0.0 };
    Comparator quiet, ended, begun;
    std::array<Half, Pair::size> halves;
};
}
