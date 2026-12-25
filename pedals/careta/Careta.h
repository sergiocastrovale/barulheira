#pragma once

#include "CaretaCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Fuzz after the Dallas Arbiter Fuzz Face. See CaretaCircuit. */
class Careta final : public CircuitPedal<CaretaCircuit>
{
public:
    explicit Careta (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CaretaCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return 10 * juce::roundToInt (version.load()) + juce::roundToInt (source.load()); }

    const std::atomic<float>& version = raw ("version");
    const std::atomic<float>& source = raw ("source");
};
}
