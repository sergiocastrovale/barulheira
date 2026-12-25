#pragma once

#include "BrasaCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Distortion after the Boss DS-1, as built from 1978 to 1994. See BrasaCircuit. */
class Brasa final : public CircuitPedal<BrasaCircuit>
{
public:
    explicit Brasa (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    BrasaCircuit::Controls getControls() const override     { return { knob (0), knob (1), knob (2) }; }
};
}
