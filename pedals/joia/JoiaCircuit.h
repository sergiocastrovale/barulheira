#pragma once

#include "dsp/WahFilter.h"

namespace barulheira
{
/** The circuit of a GEM wah, which JEN built in Italy around 1970: that of the Vox V846 with smaller capacitors around the peak and
    a larger coil. Both lie further up than in Birra. Volts in, volts out. tests/spice/joia.py holds the same for ngspice.
*/
class JoiaCircuit
{
public:
    using Source = dsp::circuit::GuitarSource::Kind;

    struct Controls { double pedal; Source source; };       // pedal: 0 = heel down, 1 = toe down

    JoiaCircuit()
    {
        auto& n = filter.section.net;
        filter.build (n, filter.guitar.add (n, n.input()), { .emitter = 470.0, .bias = 100.0e3, .smoothing = 4.7e-6, .coil = 0.70, .coilOhms = 45.0, .entry = 3.9e-9, .sweep = 3.9e-9 });
    }

    void prepare (double rate, const Controls& c)   { set (c); filter.section.prepare (rate, 0.0); }
    void reset (const Controls& c)                  { set (c); filter.section.reset(); }
    void setControls (const Controls& c)            { set (c); filter.section.refresh(); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return filter.section.process (volts); }

    template <typename Function>
    void forAll (Function&& f)                      { f (filter.section); }

private:
    void set (const Controls& c)
    {
        filter.guitar.set (filter.section, c.source);
        filter.set (1.0 - c.pedal);
    }

    dsp::circuit::WahFilter<8> filter { dsp::circuit::Bjt { 5.0e-14, 400.0, 5.0, 80.0 } };      // BC170B
};
}
