#pragma once

#include "CicloneCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Flanger after the MXR 117, the big one with four knobs. See CicloneCircuit. */
class Ciclone final : public CircuitPedal<CicloneCircuit>
{
public:
    explicit Ciclone (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CicloneCircuit::Controls getControls() const override      { return { knob (0), knob (1), knob (2), knob (3) }; }
};
}
