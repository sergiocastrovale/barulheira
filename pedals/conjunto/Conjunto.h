#pragma once

#include "CircuitStage.h"
#include "ConjuntoCircuit.h"

namespace barulheira
{
/** Chorus and vibrato after the Boss CE-1 Chorus Ensemble. See ConjuntoCircuit. */
class Conjunto final : public CircuitPedal<ConjuntoCircuit>
{
public:
    explicit Conjunto (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    ConjuntoCircuit::Controls getControls() const override;
    int getSwitches() const override;
    void observe (ConjuntoCircuit&) override;

    static bool isOn (const std::atomic<float>& control)        { return control > 0.5f; }
    /** On a mono track there is only one place to go. */
    bool hasTwoCables() const                                   { return isOn (output) && channels > 1; }

    const std::atomic<float> &high = raw ("high"), &effect = raw ("effect"), &vibrato = raw ("vibrato"), &output = raw ("output"), &source = raw ("source");
    std::atomic<float> peak { 0.0f };           // volts at the delay chip
    std::atomic<bool> pulse { false };          // of the oscillator
};
}
