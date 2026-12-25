#pragma once

#include "CircuitStage.h"
#include "CoroCircuit.h"

namespace barulheira
{
/** Chorus after the Boss CE-2 with an MN3007. See CoroCircuit. */
class Coro final : public CircuitPedal<CoroCircuit>
{
public:
    explicit Coro (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CoroCircuit::Controls getControls() const override      { return { knob (0), knob (1) }; }
};
}
