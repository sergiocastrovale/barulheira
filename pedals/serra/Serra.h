#pragma once

#include "SerraCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Distortion after the Boss HM-2, as made in Japan. See SerraCircuit. */
class Serra final : public CircuitPedal<SerraCircuit>
{
public:
    explicit Serra (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    SerraCircuit::Controls getControls() const override     { return { knob (0), knob (1), knob (2), knob (3) }; }
};
}
