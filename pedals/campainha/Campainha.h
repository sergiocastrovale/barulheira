#pragma once

#include "CampainhaCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Ring modulator after the Maestro RM-1A. See CampainhaCircuit. */
class Campainha final : public CircuitPedal<CampainhaCircuit>
{
public:
    explicit Campainha (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    CampainhaCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return juce::roundToInt (1000.0f * range + 100.0f * squelch + 10.0f * leak + source); }

    const std::atomic<float>& range = raw ("range");
    const std::atomic<float>& squelch = raw ("squelch");
    const std::atomic<float>& leak = raw ("null");
    const std::atomic<float>& source = raw ("source");
};
}
