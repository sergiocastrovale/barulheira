#pragma once

#include "CircuitStage.h"
#include "FadoCircuit.h"

namespace barulheira
{
/** Overdrive with discrete FET amplifiers after the Boss BD-2. See FadoCircuit. */
class Fado final : public CircuitPedal<FadoCircuit>
{
public:
    explicit Fado (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    FadoCircuit::Controls getControls() const override;
};
}
