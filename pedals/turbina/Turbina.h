#pragma once

#include "CircuitStage.h"
#include "TurbinaCircuit.h"

namespace barulheira
{
/** Flanger after the MXR M152 Micro Flanger. See TurbinaCircuit. */
class Turbina final : public CircuitPedal<TurbinaCircuit>
{
public:
    explicit Turbina (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    TurbinaCircuit::Controls getControls() const override       { return { knob (0), knob (1) }; }
};
}
