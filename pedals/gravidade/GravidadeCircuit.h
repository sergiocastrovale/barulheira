#pragma once

#include "amps/fenda_baixista/FendaBaixistaCircuit.h"

namespace barulheira
{
/** A Fender Bassman 5F6-A in a pedal, like the Boss FBM-1. Boss calculates the amp inside it, and has not published how. So this
    is the amp that we already have, with its power amp and its own four speakers as the load, and a level knob behind it.
    Volts in, volts out. See FendaBaixistaCircuit. */
class GravidadeCircuit
{
public:
    /** Which jack the cable is in. */
    enum Input { bright, normal };

    struct Controls
    {
        double level, gain, middle, presence, bass, treble;     // knobs 0...1
        int input;
    };

    static constexpr double wantedRate = dsp::FendaBaixistaCircuit::wantedRate;

    void prepare (double rate, const Controls& c)       { set (c); amp.prepare (rate, forAmp (c)); }
    void reset (const Controls& c)                      { set (c); amp.reset (forAmp (c)); }
    void setControls (const Controls& c)                { set (c); amp.setControls (forAmp (c)); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)   { return amp.process (volts) * dsp::circuit::Pair (share); }

    template <typename Function>
    void forAll (Function&& f)                          { amp.forAll (f); }

    /** Of the volts at the speakers, what leaves the pedal. */
    static double shareAt (double level)                { return 4.0 * dsp::circuit::audioTaper (level) / dsp::FendaBaixistaCircuit::fullScaleOutput; }

    /** The knobs of the amp. The volume of the empty channel is closed. */
    static dsp::FendaBaixistaCircuit::Controls forAmp (const Controls& c)
    {
        using Jack = dsp::FendaBaixistaCircuit::Input;
        const auto isBright = c.input == bright;
        return { isBright ? c.gain : 0.0, isBright ? 0.0 : c.gain, c.treble, c.bass, c.middle, c.presence, isBright ? Jack::high1 : Jack::high2, nullptr };
    }

private:
    void set (const Controls& c)                        { share = shareAt (c.level); }

    dsp::FendaBaixistaCircuit amp;
    double share = 1.0;
};
}
