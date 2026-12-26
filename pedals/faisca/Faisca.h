#pragma once

#include "CircuitStage.h"
#include "FaiscaCircuit.h"

namespace barulheira
{
/** Overdrive after the Boss SD-1 Super Overdrive. See FaiscaCircuit. */
class Faisca final : public CircuitPedal<FaiscaCircuit>
{
public:
    explicit Faisca (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    FaiscaCircuit::Controls getControls() const override    { return { knob (0), knob (1), knob (2) }; }
};
}
