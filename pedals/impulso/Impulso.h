#pragma once

#include "CircuitStage.h"
#include "ImpulsoCircuit.h"

namespace barulheira
{
/** Clean boost after the Seymour Duncan Pickup Booster. See ImpulsoCircuit. */
class Impulso final : public CircuitPedal<ImpulsoCircuit>
{
public:
    explicit Impulso (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    ImpulsoCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return 10 * juce::roundToInt (resonance.load()) + juce::roundToInt (source.load()); }

    const std::atomic<float>& resonance = raw ("resonance");
    const std::atomic<float>& source = raw ("source");
};
}
