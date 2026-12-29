#pragma once

#include "CircuitStage.h"
#include "PedrinhaCircuit.h"

namespace barulheira
{
/** Phaser after the Electro-Harmonix Small Stone. See PedrinhaCircuit. */
class Pedrinha final : public CircuitPedal<PedrinhaCircuit>
{
public:
    explicit Pedrinha (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    PedrinhaCircuit::Controls getControls() const override     { return { knob (0), getSwitches() == 1 }; }
    int getSwitches() const override                           { return juce::roundToInt (color.load()); }

    const std::atomic<float>& color = raw ("color");
};
}
