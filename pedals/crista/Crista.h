#pragma once

#include "CircuitPedal.h"
#include "CristaCircuit.h"

namespace barulheira
{
/** Three-way overdrive after the EarthQuaker Devices Plumes. See CristaCircuit. */
class Crista final : public CircuitPedal<CristaCircuit>
{
public:
    explicit Crista (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CristaCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return juce::roundToInt (clipping.load()); }

    const std::atomic<float>& clipping = raw ("clipping");
};
}
