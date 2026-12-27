#pragma once

#include "JoiaCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Wah after the Italian GEM Wah-Wah. See JoiaCircuit. */
class Joia final : public CircuitPedal<JoiaCircuit>
{
public:
    explicit Joia (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    JoiaCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return juce::roundToInt (source.load()); }

    const std::atomic<float>& source = raw ("source");
};
}
