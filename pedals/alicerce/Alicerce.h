#pragma once

#include "CircuitStage.h"
#include "AlicerceCircuit.h"

namespace barulheira
{
/** Bass preamp after the Tech 21 SansAmp Bass Driver DI. See AlicerceCircuit. */
class Alicerce final : public CircuitPedal<AlicerceCircuit>
{
public:
    explicit Alicerce (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    AlicerceCircuit::Controls getControls() const override;
    int getSwitches() const override                        { return juce::roundToInt (phantom.load()); }

    const std::atomic<float>& phantom = raw ("phantom");
};
}
