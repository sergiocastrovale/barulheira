#pragma once

#include "CircuitStage.h"
#include "QuimeraCircuit.h"

namespace barulheira
{
/** Overdrive after the Klon Centaur. See QuimeraCircuit. */
class Quimera final : public CircuitPedal<QuimeraCircuit>
{
public:
    explicit Quimera (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    QuimeraCircuit::Controls getControls() const override      { return { knob (0), knob (1), knob (2) }; }
};
}
