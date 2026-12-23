#pragma once

#include "CircuitStage.h"
#include "SaudadeCircuit.h"

namespace barulheira
{
/** Analog echo after the Electro-Harmonix Memory Toy. See SaudadeCircuit. */
class Saudade final : public CircuitPedal<SaudadeCircuit>
{
public:
    explicit Saudade (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    SaudadeCircuit::Controls getControls() const override       { return { knob (0), knob (1), knob (2), getSwitches() == 1 }; }
    int getSwitches() const override                            { return juce::roundToInt (modulation.load()); }

    const std::atomic<float>& modulation = raw ("mod");
};
}
