#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The input of an EarthQuaker Devices Data Corrupter: three inverters of a logic chip amplify the guitar until
    only the supply is left. Its output goes to a switch with two thresholds, see Voices.

    Part numbers are those of the Madbean Tone Virus. tests/spice/enxame.py holds the same circuit for ngspice.
*/
class Squarer
{
public:
    static constexpr double supply = 9.0;
    struct Controls {};

    Squarer()
    {
        using namespace dsp::circuit;
        constexpr auto ground = Netlist::ground;
        auto& n = amplifier.net;
        const auto in = n.input(), plus = n.node(), follower = n.node();
        const auto in1 = n.node(), out1 = n.node(), in2 = n.node(), out2 = n.node(), in3 = n.node(), out3 = n.node();
        n.capacitor (in, plus, 100.0e-9);               // C14
        n.resistor (plus, ground, 1.0e6);               // R3
        n.idealOpAmp (plus, follower, follower);        // IC1A
        n.capacitor (follower, in1, 1.0e-6);            // C2
        n.port (in1, ground);                           // IC2D
        n.port (out1, ground);
        n.resistor (in1, out1, 470.0e3);                // R4
        n.capacitor (out1, in2, 100.0e-9);              // C4
        n.port (in2, ground);                           // IC2E
        n.port (out2, ground);
        n.resistor (in2, out2, 1.0e6);                  // R5
        n.capacitor (in2, out2, 22.0e-9);               // C3
        n.capacitor (out2, in3, 100.0e-9);              // C5
        n.port (in3, ground);                           // IC2F
        n.port (out3, ground);
        n.resistor (in3, out3, 470.0e3);                // R6
        n.output (out3);
        n.output (in3);
    }

    void prepare (double sampleRate, const Controls& = {})
    {
        std::array<double, 2> volts;
        amplifier.prepare (sampleRate, { dsp::circuit::Pair (0.0) })[1].store (volts.data());
        rest = volts[0];
    }

    void reset (const Controls& = {})                               { amplifier.reset(); }

    /** Returns the output of the last inverter. */
    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto out = amplifier.process ({ volts });
        beforeLast = out[1];
        return out[0];
    }

    /** The input of the last inverter. Its output crosses the whole supply within one step, which says little about the
        moment when it passed a threshold. The input is 20 times slower and tells it far better, see inputFor(). */
    dsp::circuit::Pair getLastInput() const                         { return beforeLast; }
    double getRestingInput() const                                  { return rest; }

    /** The input at which an inverter gives this output, while both of its transistors carry the same current. */
    static double inputFor (double output)
    {
        const auto ratio = std::sqrt ((1.0 + cd4069.perVolt * (supply - output)) / (1.0 + cd4069.perVolt * output));
        return (cd4069.threshold + (supply - cd4069.threshold) * ratio) / (1.0 + ratio);
    }

    template <typename Function>
    void forAll (Function&& f)                                      { f (amplifier); }

private:
    static constexpr dsp::circuit::CmosInverter cd4069 { supply, 0.44e-3, 1.7, 0.03 };

    dsp::circuit::MultiSection<5, 1, 2, dsp::circuit::CmosInverter, dsp::circuit::CmosInverter, dsp::circuit::CmosInverter> amplifier { cd4069, cd4069, cd4069 };
    dsp::circuit::Pair beforeLast { 0.0 };
    double rest = 0.0;
};
}
