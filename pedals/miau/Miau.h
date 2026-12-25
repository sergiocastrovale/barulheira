#pragma once

#include "CircuitStage.h"
#include "MiauCircuit.h"

namespace barulheira
{
/** Envelope filter after the Musitronics Mu-Tron III. See MiauCircuit. */
class Miau final : public CircuitPedal<MiauCircuit>
{
public:
    explicit Miau (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    MiauCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return juce::roundToInt (1000.0f * mode + 100.0f * range + 50.0f * drive + 10.0f * reach + source); }

    const std::atomic<float>& mode = raw ("mode");
    const std::atomic<float>& range = raw ("range");
    const std::atomic<float>& drive = raw ("drive");
    const std::atomic<float>& reach = raw ("reach");
    const std::atomic<float>& source = raw ("source");
};
}
