#pragma once

#include "CircuitStage.h"
#include "DadoCircuit.h"

namespace barulheira
{
/** Two-knob overdrive after the grey DOD Overdrive Preamp 250. See DadoCircuit. */
class Dado final : public CircuitPedal<DadoCircuit>
{
public:
    explicit Dado (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    DadoCircuit::Controls getControls() const override         { return { knob (0), knob (1) }; }
};
}
