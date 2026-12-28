#pragma once

#include "CircuitStage.h"
#include "PeluciaCircuit.h"

namespace barulheira
{
/** Fuzz after the Big Muff with op amps of 1978. See PeluciaCircuit. */
class Pelucia final : public CircuitPedal<PeluciaCircuit>
{
public:
    explicit Pelucia (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    PeluciaCircuit::Controls getControls() const override       { return { knob (0), knob (1), knob (2) }; }
};
}
