#pragma once

#include "CircuitStage.h"
#include "ChefiaCircuit.h"

namespace barulheira
{
/** British distortion after the Marshall Guv'nor. See ChefiaCircuit. */
class Chefia final : public CircuitPedal<ChefiaCircuit>
{
public:
    explicit Chefia (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    ChefiaCircuit::Controls getControls() const override       { return { knob (0), knob (1), knob (2), knob (3), knob (4) }; }
};
}
