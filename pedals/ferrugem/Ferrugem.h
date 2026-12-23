#pragma once

#include "CircuitPedal.h"
#include "FerrugemCircuit.h"

namespace barulheira
{
/** Distortion after the ProCo RAT. See FerrugemCircuit. */
class Ferrugem final : public CircuitPedal<FerrugemCircuit>
{
public:
    explicit Ferrugem (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    FerrugemCircuit::Controls getControls() const override      { return { knob (0), knob (1), knob (2) }; }
};
}
