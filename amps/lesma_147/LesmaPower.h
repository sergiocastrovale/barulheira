#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The amplifier inside a Leslie 147, after the maker's drawing (docs/amps/lesma_147.md).

    The volume pot, a 12AU7 whose second half gets a part of what the first one gives to its power tube, and two 6550. Their
    cathodes hang on the ends of the speaker's winding, so each of them moves against its anode. There is no other feedback.
*/
class LesmaPower
{
public:
    struct Controls { double volume; };                                     // 0 to 1

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (40.0);

    LesmaPower();

    /** Works out the resting voltages. Slow. */
    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the organ or its preamp in, volts at the crossover out. */
    circuit::Pair process (circuit::Pair);

    /** For tests, all at rest: the supplies, the cathode and one plate of the 12AU7, the cathodes of the power tubes, and the current of one of them in amperes. */
    struct Rest { double anodes, screens, early, cathode, plate, cathodes, amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)                          { f (driver); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;
    using Grids = circuit::PentodeGrids;

    enum Supplies : size_t { reservoir, anodes, screens, early };
    enum Outputs : size_t { upper, lower, cathode, plate };

    void draw();
    void turn (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<4>::Volts getDraws() const;
    Pair cathodeCurrent() const;

    circuit::MultiSection<4, 6, 4, Triode, Triode, Grids, Grids> driver;    // up to the grids of the power tubes
    circuit::TappedOutputStage output;
    circuit::Supply<4> supply;
    circuit::CathodeBias bias;
    int volumeTop = 0, volumeBottom = 0;

    // What one step hands over to the next one: how far the winding has moved each cathode and each anode.
    Pair late { 0.0 }, anodeSwing { 0.0 };
    circuit::StrongFeedback::State last {};
    std::array<double, 2> rest {};
};
}
