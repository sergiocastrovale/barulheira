#pragma once

#include "CircuitStage.h"
#include "Voz30Circuit.h"

namespace barulheira
{
/** British 30 watt combo after the Vox AC30 with Top Boost. See Voz30Circuit. */
class Voz30 final : public CircuitAmp<dsp::Voz30Circuit>
{
public:
    Voz30 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Voz30Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& channel;
};
}
