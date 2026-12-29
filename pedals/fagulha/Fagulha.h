#pragma once

#include "CircuitStage.h"
#include "FagulhaCircuit.h"

namespace barulheira
{
/** Overdrive after the Boss OD-1 Over Drive. See FagulhaCircuit. */
class Fagulha final : public CircuitPedal<FagulhaCircuit>
{
public:
    explicit Fagulha (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    FagulhaCircuit::Controls getControls() const override    { return { knob (0), knob (1) }; }
};
}
