#pragma once

#include "LesmaCabinet.h"
#include "LesmaPower.h"

namespace barulheira::dsp
{
/** A Leslie 147 with a microphone or two, see LesmaPower and LesmaCabinet. In front of it a clean gain of our own, because it expects an
    organ: some 6 volts for full power, where a guitar has a tenth of a volt. */
class Lesma147Circuit
{
public:
    struct Controls { double volume; bool fast, oneMicrophone; };

    static constexpr double wantedRate = LesmaPower::wantedRate;
    static constexpr bool neverRests = true;                                // the rotors turn
    static constexpr double fullScaleOutput = LesmaPower::fullScaleOutput;
    static constexpr double preampGain = 10.0;

    void prepare (double rate, const Controls& c)                           { power.prepare (rate, { c.volume }); cabinet.prepare (rate, { c.fast, c.oneMicrophone }); }
    void reset (const Controls& c)                                          { power.reset ({ c.volume }); cabinet.reset ({ c.fast, c.oneMicrophone }); }
    void setControls (const Controls& c)                                    { power.setControls ({ c.volume }); cabinet.setControls ({ c.fast, c.oneMicrophone }); }

    /** Volts from the guitar in, volts of the amplifier as the microphones hear them out. */
    circuit::Pair process (circuit::Pair volts)                             { return cabinet.process (power.process (volts * circuit::Pair (preampGain))); }

    /** For tests. */
    const LesmaPower& getPower() const                                      { return power; }
    const LesmaCabinet& getCabinet() const                                  { return cabinet; }

    template <typename Function>
    void forAll (Function&& f)                                              { power.forAll (f); }

private:
    LesmaPower power;
    LesmaCabinet cabinet;
};
}
