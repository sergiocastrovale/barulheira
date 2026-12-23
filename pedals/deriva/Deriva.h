#pragma once

#include "CircuitPedal.h"
#include "DerivaCircuit.h"

namespace barulheira
{
/** Random vibrato and chorus after the Fairfield Shallow Water. See DerivaCircuit. */
class Deriva final : public CircuitPedal<DerivaCircuit>
{
public:
    explicit Deriva (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    DerivaCircuit::Controls getControls() const override        { return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5) }; }
};
}
