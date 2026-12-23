#pragma once

#include "CircuitStage.h"
#include "EnxameCircuit.h"

namespace barulheira
{
/** Fuzz, oscillator and subharmonics after the EarthQuaker Devices Data Corrupter. See EnxameCircuit. */
class Enxame final : public CircuitPedal<EnxameCircuit>
{
public:
    explicit Enxame (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    EnxameCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& oscInterval;
    const std::atomic<float>& subInterval;
    const std::atomic<float>& oscRoot;
    const std::atomic<float>& subRoot;
    const std::atomic<float>& vibrato;
};
}
