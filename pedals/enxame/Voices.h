#pragma once

#include "Squarer.h"

namespace barulheira
{
/** The logic of an EarthQuaker Devices Data Corrupter, for one side: square, oscillator and subharmonic.

    The oscillator is a phase locked loop. A comparator looks at which wave rises first, the guitar's or the
    oscillator's divided by the interval, and pushes the oscillator up or down until they rise together. How
    fast, and whether it swings around the goal or settles on it, depends on one resistor and one capacitor.

    Everything here happens at certain moments, which lie between the steps of the program. So this goes from
    event to event. What it gives is the average of each voice over two steps, weighted with a triangle: that
    keeps the overtones of these sharp edges from folding back.
*/
class Voices
{
public:
    struct Controls
    {
        int root;                   // 0...2: octaves down on the way into the oscillator
        int times, divide;          // 1...8 and 2...9
        bool subFromOscillator, vibrato;
        double rate;                // knob, 0...1
    };

    struct Output { double square, oscillator, sub; };          // volts

    void prepare (double sampleRate)            { stepSeconds = 1.0 / sampleRate; }

    void set (const Controls& c)
    {
        controls = c;
        pumpOhms = 500.0e3 * (1.0 - dsp::circuit::audioTaper (c.rate)) + 400.0;         // RATE and the output of the comparator
        damping = c.vibrato ? 100.0 : 10.0e3;                                           // R13, R14
    }

    /** Takes the voltage in front of the last inverter, see Squarer::getLastInput(). */
    void reset (double restingVolts)
    {
        last = restingVolts;
        square = restingVolts > falls;
        half = quarter = wave = false;
        pump = beats = subBeats = 0;
        charge = phase = 0.0;
        falling = { square ? 0.5 : 0.0, 0.5, 0.5 };
    }

    Output process (double volts)
    {
        // The CD40106 switches when its input passes one of two thresholds, and turns the signal upside down.
        const auto threshold = square ? falls : rises;
        const auto switches = square ? volts < threshold : volts > threshold;
        const auto moment = switches && ! juce::exactlyEqual (volts, last) ? juce::jlimit (0.0, 1.0, (threshold - last) / (volts - last)) : 2.0;
        last = volts;

        auto sum = std::exchange (falling, {}), after = Output {};
        auto now = 0.0, edge = moment;

        while (now < 1.0)
        {
            const auto goal = pump > 0 ? Squarer::supply : 0.0;
            const auto amps = pump == 0 ? 0.0 : (goal - charge) / (pumpOhms + damping);
            const auto perStep = 2.0 * hertz (charge + amps * damping) * stepSeconds;           // half waves

            const auto turn = perStep > 1.0e-9 ? now + (1.0 - phase) / perStep : 2.0;
            const auto next = juce::jmin (1.0, edge, turn), span = next - now;

            // Two more parts of the CD40106 turn the oscillator and the sub upside down.
            const auto late = 0.5 * (next * next - now * now), early = span - late;
            const auto add = [&] (double& before, double& later, bool high) { if (high) { before += early; later += late; } };
            add (sum.square, after.square, square);
            add (sum.oscillator, after.oscillator, ! wave);
            add (sum.sub, after.sub, subBeats != 1);
            charge += amps * span * stepSeconds / 2.2e-6;       // C7, C8
            phase += perStep * span;
            now = next;

            if (now >= edge)
            {
                edge = 2.0;
                squareSwitches();
            }
            else if (now >= turn)
            {
                phase = 0.0;
                wave = ! wave;
                if (wave)
                    oscillatorRises();
            }
        }

        falling = after;
        return { Squarer::supply * sum.square, Squarer::supply * sum.oscillator, Squarer::supply * sum.sub };
    }

    /** The voltages that the CD40106 waits for, with 9 V, seen from the input of the inverter in front of it. */
    const double falls = Squarer::inputFor (5.3), rises = Squarer::inputFor (3.25);

    /** The oscillator of a CD4046 with 100 nF and 100 ohms. The resistor is so small that the transistor inside sets
        the current, so the frequency rises with the square of the voltage. */
    static double hertz (double volts)
    {
        constexpr auto beta = 0.5e-3, ohms = 100.0, start = 1.3;
        const auto across = (std::sqrt (1.0 + 4.0 * beta * ohms * juce::jmax (0.0, volts - start)) - 1.0) / (2.0 * beta * ohms);
        return juce::jmin (8000.0, beta * across * across / (100.0e-9 * 7.0));
    }

private:
    void squareSwitches()
    {
        square = ! square;

        if (square)
        {
            if (controls.root == 0)
                guitarRises();
            if (! controls.subFromOscillator)
                subCounts();
        }
        else
        {
            // The CD4024 counts when its input falls.
            half = ! half;
            if (half && controls.root == 1)
                guitarRises();

            if (! half)
            {
                quarter = ! quarter;
                if (quarter && controls.root == 2)
                    guitarRises();
            }
        }
    }

    void oscillatorRises()
    {
        if (++beats >= controls.times)
        {
            beats = 0;
            pump = juce::jmax (pump - 1, -1);
        }

        if (controls.subFromOscillator)
            subCounts();
    }

    void guitarRises()                          { pump = juce::jmin (pump + 1, 1); }
    void subCounts()                            { subBeats = subBeats + 1 >= controls.divide ? 0 : subBeats + 1; }

    Controls controls { 0, 1, 2, false, false, 1.0 };
    double stepSeconds = 1.0 / 192000.0, pumpOhms = 400.0, damping = 10.0e3;
    double last = 0.0, charge = 0.0, phase = 0.0;
    Output falling {};                                          // the share of this step that belongs to the next value
    int pump = 0, beats = 0, subBeats = 0;                      // -1 pulls down, 0 waits, 1 pulls up; the two CD4017
    bool square = false, half = false, quarter = false, wave = false;
};
}
