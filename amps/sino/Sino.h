#pragma once

#include "CircuitStage.h"
#include "SinoCircuit.h"

namespace barulheira
{
/** British 30 watt combo after the Vox AC30 with Top Boost. See SinoCircuit. */
class Sino final : public CircuitAmp<dsp::SinoCircuit>
{
public:
    Sino (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::SinoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& channel;
};
}
