#pragma once

#include "CircuitStage.h"
#include "EstopaCircuit.h"

namespace barulheira
{
/** An amp as a pedal, after the Boss FBM-1 Fender '59 Bassman. See EstopaCircuit. */
class Estopa final : public CircuitPedal<EstopaCircuit>
{
public:
    explicit Estopa (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    EstopaCircuit::Controls getControls() const override    { return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), getSwitches() }; }
    int getSwitches() const override                        { return juce::roundToInt (input.load()); }

    const std::atomic<float>& input = raw ("input");
};
}
