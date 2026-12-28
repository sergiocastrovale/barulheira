#pragma once

#include "CircuitStage.h"
#include "DemaisCircuit.h"

namespace barulheira
{
/** Two-knob distortion after the MXR Distortion+. See DemaisCircuit. */
class Demais final : public CircuitPedal<DemaisCircuit>
{
public:
    explicit Demais (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    DemaisCircuit::Controls getControls() const override       { return { knob (0), knob (1) }; }
};
}
