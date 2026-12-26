#pragma once

#include "CircuitStage.h"
#include "ValvulaCircuit.h"

namespace barulheira
{
/** Overdrive with a tube, after the Chandler Tube Driver. See ValvulaCircuit. */
class Valvula final : public CircuitPedal<ValvulaCircuit>
{
public:
    explicit Valvula (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    ValvulaCircuit::Controls getControls() const override   { return { knob (0), knob (1), knob (2), knob (3) }; }
};
}
