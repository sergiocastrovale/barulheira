#pragma once

#include "CircuitStage.h"
#include "BancoEstreladoCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Mesa/Boogie Lone Star. See BancoEstreladoCircuit. */
class BancoEstrelado final : public CircuitAmp<dsp::BancoEstreladoCircuit>
{
public:
    BancoEstrelado (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BancoEstreladoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &second, &driveOn, &thick, &half1, &half2;
};
}
