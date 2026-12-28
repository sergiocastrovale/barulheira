#pragma once

#include "CircuitStage.h"
#include "FabricaCircuit.h"

namespace barulheira
{
/** Germanium fuzz that can squeal, after the ZVEX Fuzz Factory. See FabricaCircuit. */
class Fabrica final : public CircuitPedal<FabricaCircuit>
{
public:
    explicit Fabrica (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    FabricaCircuit::Controls getControls() const override
    {
        return { knob (0), knob (1), knob (2), knob (3), knob (4), (FabricaCircuit::Source) getSwitches() };
    }
    int getSwitches() const override                            { return juce::roundToInt (source.load()); }

    const std::atomic<float>& source = raw ("source");
};
}
