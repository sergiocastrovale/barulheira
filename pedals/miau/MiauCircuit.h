#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Musitronics Mu-Tron III, serial numbers above 02050.

    Three op amps make a filter that gives lows, middles and highs at once. Two photocells set its frequency. The guitar
    itself makes the light: one op amp straightens it, a capacitor keeps the peaks for a moment, and another op amp turns
    the voltage into current through an LED. The cells are quick in bright light and slow in dim light, which gives the vowels
    their shape. Volts in, volts out. tests/spice/miau.py holds the same circuit for ngspice.
*/
class MiauCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;
    enum Mode { lowPass, bandPass, highPass };

    /** Knobs 0...1. sense: the resistor that the maker chose for each photocell, in ohms. */
    struct Controls { double gain, peak; Mode mode; bool high, up; double sense; Source source; };

    MiauCircuit()
    {
        {
            auto& n = preamp.net;
            const auto plug = guitar.add (n, n.input()), a = n.node(), minus = n.node(), out = n.node();
            gain = n.resistor (plug, a, 1.0e5);             // the Gain pot and R1
            n.capacitor (a, minus, 4.7e-6);                 // C1
            n.opAmp (ground, minus, out, bandwidth);        // A1
            n.resistor (minus, out, 120.0e3);               // R4
            n.capacitor (minus, out, 10.0e-12);             // C3
            n.output (out);
        }
        {
            auto& n = filter.net;
            const auto in = n.input(), plus = n.node(), minus = n.node(), highs = n.node(), b = n.node(), middles = n.node(), c = n.node(), lows = n.node(), mode = n.node(), d = n.node(), out = n.node();
            n.resistor (in, plus, 4.7e3);                   // R5
            peak = n.resistor (plus, middles, 1.0e5);       // the Peak pot and R9
            n.opAmp (plus, minus, highs, bandwidth);        // A2
            n.resistor (minus, highs, 22.0e3);              // R7
            n.resistor (minus, lows, 22.0e3);               // R8
            n.resistor (highs, b, 220.0e3);                 // R10
            n.port (highs, b);                              // a photocell
            n.opAmp (ground, b, middles, bandwidth);        // A3
            range[0] = n.capacitor (b, middles, 1.8e-9);    // C5, and C4 in the low range
            n.resistor (middles, c, 220.0e3);               // R12
            n.port (middles, c);                            // the other photocell
            n.opAmp (ground, c, lows, bandwidth);           // A4
            range[1] = n.capacitor (c, lows, 1.8e-9);       // C7, and C6 in the low range
            modes[lowPass] = n.resistor (lows, mode, open);
            modes[bandPass] = n.resistor (middles, mode, closed);
            modes[highPass] = n.resistor (highs, mode, open);
            n.capacitor (mode, d, 15.0e-6);                 // C10
            n.resistor (d, out, 560.0);                     // R25
            n.resistor (out, ground, 1.0e6);                // the input of what comes next
            n.output (out);
        }
        {
            auto& n = detector.net;
            const auto in = n.input(), positive = n.supply (9.0), negative = n.supply (-9.0);
            const auto a = n.node(), minus = n.node(), out = n.node(), peaks = n.node(), stored = n.node(), divider = n.node(), plus = n.node(), sensed = n.node(), driver = n.node(), lamp = n.node();
            n.capacitor (in, a, 2.2e-6);                    // C8
            n.resistor (a, minus, 22.0e3);                  // R14
            down[0] = n.resistor (a, minus, open);          // R24, 12k when the filter sweeps down
            n.opAmp (ground, minus, out, bandwidth);        // A5
            n.port (minus, out);                            // D1
            n.port (out, peaks);                            // D2
            n.resistor (minus, peaks, 1.0e6);               // R16
            n.resistor (peaks, stored, 330.0);              // R17
            n.capacitor (stored, ground, 4.7e-6);           // C9
            n.resistor (stored, negative, 47.0e3);          // R18
            n.resistor (positive, divider, 180.0e3);        // R19
            n.resistor (divider, ground, 120.0e3);          // R20
            up = n.resistor (stored, plus, closed);
            down[1] = n.resistor (divider, plus, open);
            n.resistor (stored, sensed, 120.0e3);           // R21
            n.resistor (sensed, lamp, 120.0e3);             // R22
            n.opAmp (plus, sensed, driver, bandwidth);      // A6
            n.port (driver, lamp);                          // the LED
            sense = n.resistor (lamp, ground, 3.9e3);       // R23
            n.output (stored);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        seconds = 1.0 / rate;
        interval = juce::jmax (1, juce::roundToInt (rate / 48.0e3));
        preamp.prepare (rate, { Pair (0.0) });
        detector.prepare (rate, { Pair (0.0) });
        rest();
        filter.prepare (rate, { Pair (0.0) });
    }

    void reset (const Controls& c)
    {
        const auto sameWay = ! set (c);
        forAll ([] (auto& s) { s.reset(); });

        // The other way round, the light rests at another brightness.
        if (! sameWay)
            detector.prepare (1.0 / seconds, { Pair (0.0) });

        rest();
        filter.deviceChanged();
    }

    void setControls (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.refresh(); });
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto amplified = preamp.process ({ volts })[0];
        detector.process ({ amplified });

        if (untilAim-- == 0)
        {
            untilAim = interval - 1;
            aim();
        }

        light = light + (target * target - light * light) * Pair (speed * seconds);
        shine();
        filter.deviceChanged();
        return filter.process ({ amplified })[0];
    }

    /** For tests: what the photocells conduct now, in siemens. */
    double getLight() const                             { return light.largest(); }

    template <typename Function>
    void forAll (Function&& f)                          { f (preamp); f (detector); f (filter); }

private:
    using Pair = dsp::circuit::Pair;
    using Limit = dsp::circuit::OutputLimit;
    using Load = dsp::circuit::Load;
    using Diode = dsp::circuit::Diode;

    /** Returns true if the sweep goes the other way now. */
    bool set (const Controls& c)
    {
        guitar.set (preamp, c.source);
        preamp.setOhms (gain, 3.3e3 + 1.0e6 * dsp::circuit::audioTaper (1.0 - c.gain));
        filter.setOhms (peak, 12.0e3 + 150.0e3 * dsp::circuit::audioTaper (c.peak));

        for (const auto capacitor : range)
            filter.setFarads (capacitor, c.high ? 1.8e-9 : 4.0e-9);

        for (size_t m = 0; m < modes.size(); ++m)
            filter.setOhms (modes[m], m == (size_t) c.mode ? closed : open);

        detector.setOhms (up, c.up ? closed : open);
        detector.setOhms (down[0], c.up ? open : 12.0e3);
        detector.setOhms (down[1], c.up ? open : closed);
        detector.setOhms (sense, c.sense);
        return std::exchange (upwards, c.up) != c.up;
    }

    /** What the cells would conduct if the light stayed as it is. The curve is that of Hamamatsu's P873-13: 280k at 0.1 mA,
        21k at 1 mA, 2k at 20 mA. */
    void aim()
    {
        std::array<double, Pair::size> i;
        detector.portCurrent (ledPort).store (i.data());

        for (auto& amperes : i)
        {
            const auto decades = std::log10 (500.0 * (amperes + std::sqrt (amperes * amperes + 1.0e-12)));
            const auto kiloohms = decades < -1.0 ? 2.462 - 1.326 * (decades + 1.0) : 1.302 + decades * (0.166 * decades - 0.994);
            amperes = 1.0e-3 * std::pow (10.0, -kiloohms) + 1.0e-7;
        }

        target = Pair::load (i.data());
    }

    /** The light as it is when nobody plays. */
    void rest()
    {
        detector.process ({ Pair (0.0) });
        aim();
        light = target;
        shine();
        untilAim = 0;
    }

    void shine()                                        { std::get<1> (filter.devices).siemens = std::get<3> (filter.devices).siemens = light; }

    static constexpr int ground = dsp::circuit::Netlist::ground;
    static constexpr size_t ledPort = 4;
    static constexpr double open = 1.0e12, closed = 1.0, bandwidth = 3.0e6;             // RC4558
    static constexpr double speed = 454545.0;           // of the cells: 4.4 ms at 2k, the more light the faster
    static inline const Limit rails { -9.0, 9.0, 1.169 };                               // RC4558
    static inline const Diode silicon { dsp::circuit::DiodePair::silicon }, red { dsp::circuit::DiodePair::redLed };          // 1N914, and the LED

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::MultiSection<5, 1, 1, Limit> preamp { rails };
    dsp::circuit::MultiSection<4, 1, 1, Limit, Diode, Diode, Limit, Diode> detector { rails, silicon, silicon, rails, red };
    dsp::circuit::MultiSection<6, 1, 1, Limit, Load, Limit, Load, Limit> filter { rails, Load(), rails, Load(), rails };

    int gain = 0, peak = 0, up = 0, sense = 0, untilAim = 0, interval = 8;
    std::array<int, 2> range {}, down {};
    std::array<int, 3> modes {};
    bool upwards = true;
    double seconds = 1.0 / 384.0e3;
    Pair light { 0.0 }, target { 0.0 };
};
}
