#pragma once

#include "CircuitStage.h"
#include "CouteiroCircuit.h"

namespace barulheira
{
/** Treble booster after the Dallas Rangemaster. See CouteiroCircuit. */
class Couteiro final : public CircuitPedal<CouteiroCircuit>
{
public:
    explicit Couteiro (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CouteiroCircuit::Controls getControls() const override      { return { knob (0), (CouteiroCircuit::Source) getSwitches() }; }
    int getSwitches() const override                            { return juce::roundToInt (source.load()); }

    const std::atomic<float>& source = raw ("source");
};
}
