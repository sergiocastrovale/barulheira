#pragma once

#include "CataventoCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Fuzz and wah in one treadle after the Fender Fuzz-Wah. See CataventoCircuit. */
class Catavento final : public CircuitPedal<CataventoCircuit>
{
public:
    explicit Catavento (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CataventoCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return 4 * juce::roundToInt (source.load()) + (fuzz > 0.5f ? 2 : 0) + (wah > 0.5f ? 1 : 0); }

    const std::atomic<float>& fuzz = raw ("fuzz");
    const std::atomic<float>& wah = raw ("wah");
    const std::atomic<float>& source = raw ("source");
};
}
