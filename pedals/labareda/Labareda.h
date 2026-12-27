#pragma once

#include "CircuitStage.h"
#include "LabaredaCircuit.h"

namespace barulheira
{
/** Distortion with two characters after the Boss DS-2. See LabaredaCircuit. */
class Labareda final : public CircuitPedal<LabaredaCircuit>
{
public:
    explicit Labareda (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    LabaredaCircuit::Controls getControls() const override      { return { knob (0), knob (1), knob (2), (LabaredaCircuit::Turbo) getSwitches() }; }
    int getSwitches() const override                            { return juce::roundToInt (turbo.load()); }

    const std::atomic<float>& turbo = raw ("turbo");
};
}
