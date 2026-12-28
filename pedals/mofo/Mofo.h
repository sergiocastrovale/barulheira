#pragma once

#include "CircuitStage.h"
#include "MofoCircuit.h"

namespace barulheira
{
/** Fuzz after the Big Muff with op amps of 1978. See MofoCircuit. */
class Mofo final : public CircuitPedal<MofoCircuit>
{
public:
    explicit Mofo (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    MofoCircuit::Controls getControls() const override       { return { knob (0), knob (1), knob (2) }; }
};
}
