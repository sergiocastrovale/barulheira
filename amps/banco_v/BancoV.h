#pragma once

#include "BancoVCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** American 90 watt head with three channels of three modes each and a graphic equalizer, after the Mesa/Boogie Mark V. See BancoVCircuit. */
class BancoV final : public CircuitAmp<dsp::BancoVCircuit>
{
public:
    BancoV (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BancoVCircuit::Controls getControls() const override;
    int getSwitches() const override;

    using Three = std::array<const std::atomic<float>*, 3>;
    Three threeOf (const juce::String& name) const;

    const Three modes, voices, halves, equalizers, curves;
    const std::atomic<float> &channel, &triode;
};
}
