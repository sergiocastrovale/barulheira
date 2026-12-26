#pragma once

#include "amps/shared/FourJacks.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Deluxe 5E3, after Fender's drawing (docs/amps/fenda_tweed.md).

    Each half of V1 has a pair of jacks and a volume knob of its own. Both knobs are wired the wrong way round, with the signal
    at the wiper, and meet at the grid of V2 together with the only tone knob, so all three change each other. The second half of
    V2 has the same resistor above and below, and drives two 6V6GT that share one resistor under their cathodes. There is no
    feedback. It is cut in front of V2 and at the grids of the power tubes.
*/
class FendaTweedCircuit
{
public:
    /** Where the guitar is. Channel 1 is the one for instruments. */
    using Input = FourJacks::Input;

    struct Controls
    {
        double instrument, microphone, tone;                                // 0 to 1
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (15.0);

    FendaTweedCircuit();

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, the cathodes of the power tubes, and the current of one of them with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 3> supply; double cathodes, amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); f (output.section); }

private:
    using Pair = circuit::Pair;
    using Triode = circuit::Triode;

    enum Supplies : size_t { anodes, screens, early };                      // power tubes, their screens, V1 and V2
    enum Outputs : size_t { upper, lower, cathode, plate };

    void draw();
    void turn (const Controls&);
    void setTolerance (double signal, double power);
    circuit::Supply<3>::Volts getDraws() const;
    Pair cathodeCurrent() const;

    circuit::MultiSection<8, 4, 1, Triode, Triode, circuit::TriodeGrid> first;                              // V1 and all knobs, up to the grid of V2
    circuit::MultiSection<6, 3, 4, Triode, Triode, circuit::PentodeGrids, circuit::PentodeGrids> second;    // V2, up to the grids of the power tubes
    circuit::OutputStage output;
    circuit::Supply<3> supply;
    circuit::CathodeBias bias;

    FourJacks jacks;
    int instrumentTop = 0, instrumentBottom = 0, microphoneTop = 0, microphoneBottom = 0, toneTop = 0, toneBottom = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    struct Tube { Pair cathode, plate; };
    Tube v2Now, v2Resting;                              // what one step hands over to the next one, as NextGrid makes it
};
}
