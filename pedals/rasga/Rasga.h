#pragma once

#include "CircuitStage.h"
#include "RasgaCircuit.h"

namespace barulheira
{
/** Overdrive with a tube, after the Chandler Tube Driver. See RasgaCircuit. */
class Rasga final : public CircuitPedal<RasgaCircuit>
{
public:
    explicit Rasga (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    RasgaCircuit::Controls getControls() const override   { return { knob (0), knob (1), knob (2), knob (3) }; }
};
}
