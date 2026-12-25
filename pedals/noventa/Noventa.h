#pragma once

#include "CircuitStage.h"
#include "NoventaCircuit.h"

namespace barulheira
{
/** Phaser after the MXR Phase 90. See NoventaCircuit. */
class Noventa final : public CircuitPedal<NoventaCircuit>
{
public:
    explicit Noventa (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    NoventaCircuit::Controls getControls() const override       { return { knob (0), (NoventaCircuit::Version) getSwitches() }; }
    int getSwitches() const override                            { return juce::roundToInt (version.load()); }

    const std::atomic<float>& version = raw ("version");
};
}
