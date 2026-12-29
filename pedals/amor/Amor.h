#pragma once

#include "AmorCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Flanger after the Electro-Harmonix Electric Mistress of 1976. See AmorCircuit. */
class Amor final : public CircuitPedal<AmorCircuit>
{
public:
    explicit Amor (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    AmorCircuit::Controls getControls() const override    { return { knob (0), knob (1), knob (2), matrix > 0.5f }; }
    int getSwitches() const override                        { return matrix > 0.5f; }

    const std::atomic<float>& matrix;
};
}
