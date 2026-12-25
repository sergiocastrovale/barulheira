#pragma once

#include "CircuitStage.h"
#include "GritoCircuit.h"

namespace barulheira
{
/** Overdrive after the Ibanez TS808 Tube Screamer. See GritoCircuit. */
class Grito final : public CircuitPedal<GritoCircuit>
{
public:
    explicit Grito (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    GritoCircuit::Controls getControls() const override     { return { knob (0), knob (1), knob (2) }; }
};
}
