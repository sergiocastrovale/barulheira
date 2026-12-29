#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Champ-Amp 5F1, after Fender's drawing (docs/amps/fenda_campea.md).

    Two halves of a 12AX7 with the only knob between them, and one 6V6GT that carries both halves of the wave alone. A wire leads
    from the speaker back to the cathode of the second half. Everything from there to the speaker is solved together, so this
    feedback needs no prediction. It is cut once, at the grid of the second half.
*/
class FendaCampeaCircuit
{
public:
    enum Input { loud, quiet };                                             // jack 1 and jack 2

    struct Controls
    {
        double volume;                                                      // 0 to 1
        int input;
        const circuit::SpeakerLoad* speaker;                                // nullptr: the one it was built with
    };

    static constexpr double wantedRate = 192000.0;
    static constexpr double fullScaleOutput = circuit::fullScaleFor (5.0);

    FendaCampeaCircuit();

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Volts from the guitar in, volts at the speaker out. */
    circuit::Pair process (circuit::Pair);

    /** For tests: the supplies, the cathode of the power tube, and its current with its screen in amperes, all at rest. */
    struct Rest { std::array<double, 3> supply; double cathodes, amperesPerTube; };
    Rest getRest() const;

    /** For tests: visits every part of the circuit. */
    template <typename Function>
    void forAll (Function&& f)                          { f (first); f (second); }

private:
    using Pair = circuit::Pair;

    enum Supplies : size_t { anode, screen, early };                        // of the power tube, of its screen, and V1
    enum Outputs : size_t { terminal, cathode, plate, powerGrid, primary };

    using First = circuit::MultiSection<3, 4, 2, circuit::Triode, circuit::TriodeGrid>;             // the first half of V1 and the knob, up to the grid of the second
    using Second = circuit::MultiSection<11, 4, 5, circuit::Triode, circuit::SignalPentode>;        // from there to the speaker

    void draw();
    void turn (const Controls&);
    void connect (const circuit::SpeakerLoad&);
    void setJacks();
    void setTolerance (double signal, double power);

    First::Inputs toFirst (Pair in) const;
    Second::Inputs toSecond (Pair grid) const;
    void setScreen();
    void finish (const First::Outputs&, const Second::Outputs&);
    circuit::Supply<3>::Volts getDraws() const;
    Pair cathodeCurrent() const;

    First first;
    Second second;
    circuit::Supply<3> supply;
    circuit::CathodeBias bias;

    circuit::Glides<2, true> jacks;                     // conductances: from the guitar to the grid, and from there to ground
    int fromGuitar = 0, toGround = 0, volumeTop = 0, volumeBottom = 0;
    int coilOhms = 0, lossOhms = 0, coneOhms = 0, coneFarads = 0, coilHenries = 0, lossHenries = 0, coneHenries = 0;
    const circuit::SpeakerLoad* speaker = nullptr;

    struct Tube { Pair cathode, plate; };
    Tube v2Now, v2Resting;                              // what one step hands over to the next one, as NextGrid makes it
    Pair plates { 0.0 }, platesResting { 0.0 };         // volts of both anodes of V1 together
    Pair screenAmperes { 0.0 }, screenResting { 0.0 };
};
}
