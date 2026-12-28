#pragma once

#include "CircuitStage.h"
#include "EmpurraoCircuit.h"

namespace barulheira
{
/** Booster and overdrive with tone controls after the Colorsound Power Boost. See EmpurraoCircuit. */
class Empurrao final : public CircuitPedal<EmpurraoCircuit>
{
public:
    explicit Empurrao (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    EmpurraoCircuit::Controls getControls() const override      { return { knob (0), knob (1), knob (2), (EmpurraoCircuit::Source) getSwitches() }; }
    int getSwitches() const override                            { return juce::roundToInt (source.load()); }

    const std::atomic<float>& source = raw ("source");
};
}
