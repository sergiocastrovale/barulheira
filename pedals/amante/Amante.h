#pragma once

#include "AmanteCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Flanger after the Electro-Harmonix Electric Mistress of 1976. See AmanteCircuit. */
class Amante final : public CircuitPedal<AmanteCircuit>
{
public:
    explicit Amante (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    AmanteCircuit::Controls getControls() const override    { return { knob (0), knob (1), knob (2), matrix > 0.5f }; }
    int getSwitches() const override                        { return matrix > 0.5f; }

    const std::atomic<float>& matrix;
};
}
