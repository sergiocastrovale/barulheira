#pragma once

#include "CircuitStage.h"
#include "DezenaCircuit.h"

namespace barulheira
{
/** Equalizer with ten bands after the MXR Ten Band EQ. See DezenaCircuit. */
class Dezena final : public CircuitPedal<DezenaCircuit>
{
public:
    explicit Dezena (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    DezenaCircuit::Controls getControls() const override;
};
}
