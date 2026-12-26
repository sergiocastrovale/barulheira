#pragma once

#include "dsp/Limit.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Furman PQ-3 parametric equalizer and preamp, part numbers as in Furman's drawing of 1982. Volts in, volts out.

    Two amplifiers with the level between them, then three bands in a row. In each, three op amps make a filter whose output is
    turned around and exactly as large as the guitar at the frequency of the band, whatever the bandwidth. A fourth one takes more or
    less of it, and a fifth one adds that to the guitar. That of the last band is the output amplifier.
    The pots turn as the numbers on the panel say. docs/pedals/bisturi.md tells what comes from where. tests/spice/bisturi.py holds
    the same circuit for ngspice.
*/
class BisturiCircuit
{
public:
    using Pair = dsp::circuit::Pair;

    static constexpr size_t bands = 3;

    struct Band { double frequency, width, boost; };        // knobs 0...1

    struct Controls
    {
        double level;
        std::array<Band, bands> settings;
    };

    BisturiCircuit (const BisturiCircuit&) = delete;
    BisturiCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        for (size_t i = 0; i < bands; ++i)
        {
            auto& n = filters[i].net;
            const auto in = n.input(), plus = n.node(), minus = n.node(), high = n.node(), a = n.node(), middle = n.node(), b = n.node(), low = n.node();
            n.resistor (in, plus, 11.0e3);                              // R116
            n.resistor (middle, plus, 11.0e3);                          // R122
            pots[i].width = n.resistor (plus, ground, 1.0e3);           // R123, R124
            n.resistor (low, minus, 11.0e3);                            // R117
            n.resistor (high, minus, 11.0e3);                           // R118
            n.idealOpAmp (plus, minus, high);                           // A103a
            pots[i].first = n.resistor (high, a, 1.0e4);                // R120A, R119
            n.capacitor (a, middle, farads[i].first);                   // C119
            n.idealOpAmp (ground, a, middle);                           // A103b
            pots[i].second = n.resistor (middle, b, 1.0e4);             // R120B, R121
            n.capacitor (b, low, farads[i].second);                     // C121
            n.idealOpAmp (ground, b, low);                              // A104b
            n.output (middle);
        }
        {
            auto& n = output.net;
            const auto in = n.input(), taken = n.input(), sum = n.node(), minus = n.node(), out = n.node();
            n.resistor (in, sum, 11.0e3);                               // R331
            n.resistor (taken, sum, 9.1e3);                             // R330
            n.capacitor (sum, minus, 33.0e-6);                          // C330
            n.resistor (minus, out, 11.0e3);                            // R332
            n.idealOpAmp (ground, minus, out);                          // A110a
            n.output (out);
        }
        {
            auto& n = last.net;
            const auto in = n.input(), out = n.node();
            n.capacitor (in, out, 47.0e-6);                             // C334
            n.resistor (out, ground, 6.2e3);                            // R335, R336
            n.output (out);
        }
    }

    /** The frequency of a band. */
    static double hertz (size_t band, double knob)
    {
        return 1.0 / (juce::MathConstants<double>::twoPi * timing (knob) * std::sqrt (farads[band].first * farads[band].second));
    }

    /** Frequency divided by bandwidth in the bass. The other bands are up to 2 % sharper. */
    static double quality (double knob)
    {
        const auto share = 2.0 / 11.0e3 / (2.0 / 11.0e3 + 1.0 / spread (knob));
        return std::sqrt (farads[0].first / farads[0].second) / share;
    }

    /** What is left of a tone at the frequency of a band. Nothing at 0. */
    static double gain (double knob)                    { return most * wiper (knob); }

    void prepare (double sampleRate, const Controls& c)
    {
        for (auto& f : filters)
            f.prepare (sampleRate, 0.0);
        output.prepare (sampleRate, { Pair (0.0), Pair (0.0) });
        last.prepare (sampleRate, 0.0);
        reset (c);
    }

    void reset (const Controls& c)
    {
        setControls (c);
        for (auto& f : filters)
            f.reset();
        output.reset();
        last.reset();
        loudest = 0.0;
    }

    void setControls (const Controls& c)
    {
        // R111 with R112 behind its wiper
        const auto lower = 1.0e4 * dsp::circuit::audioTaper (c.level), loaded = lower * 11.0e3 / (lower + 11.0e3);
        level = 2.0 * loaded / (loaded + 1.0e4 - lower);                // R113 is twice R112

        for (size_t i = 0; i < bands; ++i)
        {
            const auto& b = c.settings[i];
            filters[i].setOhms (pots[i].width, spread (b.width));
            filters[i].setOhms (pots[i].first, timing (b.frequency));
            filters[i].setOhms (pots[i].second, timing (b.frequency));
            filters[i].refresh();
            shares[i] = 1.0 - (raised + 1.0) * (rest + (1.0 - rest) * wiper (b.boost));
        }
    }

    /** How close the loudest amplifier came to the end of its supply since the last call. 1: it is there. */
    double takeLevel()                                  { return std::exchange (loudest, 0.0); }

    Pair process (Pair volts)
    {
        auto x = watched (volts * Pair (first));                // A101a
        x = watched (x * Pair (-level));                        // A102b, behind the level pot

        for (size_t i = 0;; ++i)
        {
            const auto taken = dsp::circuit::limited (filters[i].process (x) * Pair (shares[i]), supply);       // A104a
            if (i + 1 == bands)
                return last.process (dsp::circuit::limited (output.process ({ x, taken })[0], supply));

            x = watched ((x + taken * Pair (mixed)) * Pair (-1.0));                                             // A107a, A107b
        }
    }

    /** The sections. */
    template <typename Function>
    void forAll (Function&& f)                          { for (auto& s : filters) f (s); f (output); f (last); }

private:
    struct Point { double turn, value; };

    /** Between points that were read from the panel. */
    template <size_t count>
    static double between (const std::array<Point, count>& points, double turn)
    {
        size_t i = 1;
        while (i + 1 < count && turn > points[i].turn)
            ++i;
        const auto &a = points[i - 1], &b = points[i];
        return a.value + (b.value - a.value) * (turn - a.turn) / (b.turn - a.turn);
    }

    /** Ohms of a frequency pot, R120, with R119 or R121. */
    static double timing (double knob)
    {
        constexpr std::array<Point, 10> curve { { { 0.0, 0.0 }, { 0.125, 0.02 }, { 0.175, 0.03 }, { 0.31, 0.10 }, { 0.375, 0.135 },
                                                  { 0.58, 0.285 }, { 0.63, 0.33 }, { 0.74, 0.60 }, { 0.80, 0.69 }, { 1.0, 1.0 } } };
        return 6.2e3 + 100.0e3 * between (curve, 1.0 - knob);
    }

    /** Ohms of a bandwidth pot, R124, with R123 and what is left of the pot at its end. */
    static double spread (double knob)                  { return 320.0 + 100.0e3 * dsp::circuit::audioTaper (knob); }

    /** Share of an equalization pot, R129, between its hot end and its wiper. The panel gives it in dB. */
    static double wiper (double knob)
    {
        constexpr std::array<Point, 12> decibels { { { 0.155, -15.0 }, { 0.188, -12.0 }, { 0.242, -9.0 }, { 0.302, -6.0 }, { 0.382, -3.0 }, { 0.5, 0.0 },
                                                     { 0.623, 3.0 }, { 0.698, 6.0 }, { 0.758, 9.0 }, { 0.811, 12.0 }, { 0.895, 18.0 }, { 1.0, 21.576 } } };
        const auto atTurn = [&] (double turn) { return juce::jmin (1.0, std::pow (10.0, between (decibels, turn) / 20.0) / most); };
        const auto first = decibels[0].turn;
        return knob < first ? atTurn (first) * knob / first : atTurn (knob);
    }

    /** An amplifier that the overload lamp keeps an eye on. It sees neither those that boost nor the last one. */
    Pair watched (Pair x)
    {
        loudest = juce::jmax (loudest, abs (x).largest() * (1.0 / supply));
        return dsp::circuit::limited (x, supply);
    }

    struct Capacitors { double first, second; };
    static constexpr std::array<Capacitors, bands> farads { { { 10.0e-9, 220.0e-9 }, { 2.2e-9, 47.0e-9 }, { 470.0e-12, 10.0e-9 } } };

    static constexpr double supply = 13.5;              // what the amplifiers reach with 15 V
    static constexpr double first = 11.0 * 100.0 / 102.2;       // R104 and R103, R101 and R102
    static constexpr double raised = 20.0 / 2.2;        // R126 and R125
    static constexpr double mixed = 11.0 / 9.1;         // R132 and R130
    // The trimmer R127 is set so that nothing is left at the frequency of the band when the knob stands at the left.
    static constexpr double rest = (mixed - 1.0) / (mixed * (raised + 1.0));
    static constexpr double most = mixed * (raised + 1.0) * (1.0 - rest);

    struct Pots { int width, first, second; };

    std::array<dsp::circuit::Section<2>, bands> filters;
    dsp::circuit::MultiSection<1, 2, 1> output;
    dsp::circuit::Section<1> last;
    std::array<Pots, bands> pots {};
    std::array<double, bands> shares {};
    double level = 1.0, loudest = 0.0;
};
}
