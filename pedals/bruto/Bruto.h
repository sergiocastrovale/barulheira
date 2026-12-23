#pragma once

#include "CircuitStage.h"
#include "BrutoCircuit.h"

namespace barulheira
{
/** High-gain distortion after the Friedman BE-OD. See BrutoCircuit. */
class Bruto final : public CircuitPedal<BrutoCircuit>
{
public:
    explicit Bruto (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    BrutoCircuit::Controls getControls() const override;
};
}
