#pragma once

#include "BisturiCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Parametric equalizer and preamp after the Furman PQ-3. See BisturiCircuit. */
class Bisturi final : public CircuitPedal<BisturiCircuit>
{
public:
    explicit Bisturi (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    BisturiCircuit::Controls getControls() const override;
    void observe (BisturiCircuit&) override;

    std::atomic<float> loudest { 0.0f };        // of the amplifiers that the lamp watches, 1 is the end of the supply
};
}
