#pragma once

#include "AbismoCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** One and two octaves down after the Boss OC-2. See AbismoCircuit. */
class Abismo final : public CircuitPedal<AbismoCircuit>
{
public:
    explicit Abismo (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    AbismoCircuit::Controls getControls() const override        { return { knob (0), knob (1), knob (2) }; }
};
}
