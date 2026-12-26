#pragma once

#include "dsp/Section.h"
#include "dsp/Tube.h"

namespace barulheira
{
/** The circuit of the four-knob Tube Driver that B. K. Butler designed and Chandler sold. Volts in, volts out.

    An op amp with a lot of gain drives both halves of a 12AX7, which has only about 25 volts instead of 250 and distorts early.
    The tone controls behind it only take away. docs/pedals/valvula.md tells what comes from where. tests/spice/valvula.py holds
    the same circuit for ngspice.
*/
class ValvulaCircuit
{
public:
    struct Controls { double drive, high, low, level; };        // knobs 0...1

    ValvulaCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = driver.net;
            const auto in = n.input();
            const auto a = n.node(), plus = n.node(), b = n.node(), c = n.node(), d = n.node(), minus = n.node(), out = n.node();
            n.resistor (in, a, 10.0e3);
            n.capacitor (a, plus, 33.0e-9);
            n.resistor (plus, ground, 1.0e6);
            n.capacitor (plus, ground, 47.0e-12);
            n.capacitor (n.copy (plus, 1.0), b, 22.0e-6);       // the first half of the op amp only follows
            n.resistor (b, c, 680.0);
            n.resistor (c, ground, 1.0e6);
            n.capacitor (c, d, 22.0e-6);
            n.resistor (d, minus, 680.0);
            drive = n.resistor (minus, out, 500.0e3);
            n.capacitor (minus, out, 120.0e-12);
            const auto inside = n.node(), load = n.node();
            n.port (ground, minus, ground, inside);             // the second half, which cannot keep up with fast edges
            n.capacitor (inside, ground, insideFarads);
            n.resistor (inside, ground, 1.0e9);
            n.port (inside, ground);
            const auto stiff = n.copy (inside, 1.0);
            n.resistor (stiff, out, 100.0);
            n.capacitor (out, load, 10.0e-9);                   // what the tube takes from it
            n.resistor (load, ground, 20.0e3);
            n.output (out);
        }
        {
            auto& n = tube.net;
            const auto in = n.input(), up = n.supply (plusVolts), down = n.supply (minusVolts), high = n.node(), deep = n.node();
            n.resistor (up, high, 10.0e3);
            n.capacitor (high, ground, 22.0e-6);
            n.resistor (down, deep, 10.0e3);
            n.capacitor (deep, ground, 22.0e-6);

            const auto a = n.node(), grid1 = n.node(), plate1 = n.node(), b = n.node(), grid2 = n.node(), plate2 = n.node();
            n.capacitor (in, a, 10.0e-9);
            n.resistor (a, grid1, 10.0e3);
            n.resistor (grid1, deep, 10.0e3);
            n.resistor (high, plate1, 47.0e3);
            n.resistor (plate1, b, 10.0e3);
            n.capacitor (b, grid2, 47.0e-9);
            n.resistor (grid2, deep, 22.0e3);
            n.resistor (high, plate2, 47.0e3);

            const auto top = n.node(), middle = n.node(), join = n.node(), foot = n.node(), wiper = n.node(), out = n.node();
            n.capacitor (plate2, top, 330.0e-12);
            highTop = n.resistor (top, wiper, 250.0e3);
            highBottom = n.resistor (wiper, join, 250.0e3);
            n.resistor (wiper, join, 220.0e3);
            n.resistor (plate2, middle, 22.0e3);
            n.capacitor (middle, join, 100.0e-9);
            n.capacitor (middle, foot, 47.0e-9);
            low = n.resistor (join, foot, 100.0e3);
            n.capacitor (foot, ground, 47.0e-9);
            n.resistor (foot, ground, 2.2e3);
            levelTop = n.resistor (wiper, out, 50.0e3);
            levelBottom = n.resistor (out, ground, 50.0e3);

            n.capacitor (plate1, grid1, plateToGrid);
            n.capacitor (plate2, grid2, plateToGrid);

            n.port (grid1, deep);
            n.port (plate1, deep);
            n.port (grid2, deep);
            n.port (plate2, deep);
            n.output (out);
            tube.tolerance = 3.0e-3;                            // of volts: enough here, and it takes small steps less often
        }
    }

    void prepare (double rate, const Controls& c)       { set (c); tube.prepare (rate, driver.prepare (rate, 0.0)); }
    void reset (const Controls& c)                      { set (c); driver.reset(); tube.reset(); }
    void setControls (const Controls& c)                { set (c); driver.refresh(); tube.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)       { return tube.process (driver.process (volts)); }

    template <typename Function>
    void forAll (Function&& f)                          { f (driver); f (tube); }

private:
    void set (const Controls& c)
    {
        using namespace dsp::circuit;
        const auto share = audioTaper (c.level), treble = audioTaper (c.high);
        driver.setOhms (drive, juce::jmax (50.0, 500.0e3 * audioTaper (c.drive)));
        tube.setOhms (highTop, juce::jmax (1.0, 500.0e3 * (1.0 - treble)));
        tube.setOhms (highBottom, juce::jmax (1.0, 500.0e3 * treble));
        tube.setOhms (low, juce::jmax (1.0, 100.0e3 * audioTaper (c.low)));
        tube.setOhms (levelTop, juce::jmax (1.0, 100.0e3 * (1.0 - share)));
        tube.setOhms (levelBottom, juce::jmax (1.0, 100.0e3 * share));
    }

    static constexpr double plusVolts = 14.5, minusVolts = -14.0;       // calculated: 12 volts AC, rectified, less what the op amp draws
    static constexpr double plateToGrid = 2.3e-12;
    static constexpr double bandwidth = 3.0e6, speed = 1.0e6, insideFarads = 100.0e-12;         // 4558
    static inline const dsp::circuit::SlewLimit input { bandwidth, speed, speed, insideFarads };
    static inline const dsp::circuit::Rails rails { minusVolts + 1.7, plusVolts - 1.7 };        // the output bends some 0.7 V beyond these
    static inline const dsp::circuit::Triode triode { dsp::circuit::TriodeType::ecc83() };

    dsp::circuit::FineSection<7, dsp::circuit::SlewLimit, dsp::circuit::Rails> driver { input, rails };
    dsp::circuit::FineSection<10, dsp::circuit::Triode, dsp::circuit::Triode> tube { triode, triode };
    int drive = 0, highTop = 0, highBottom = 0, low = 0, levelTop = 0, levelBottom = 0;
};
}
