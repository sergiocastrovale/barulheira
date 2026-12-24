#pragma once

#include "CircuitStage.h"
#include "Blackfaces.h"

namespace barulheira
{
/** American 40 watt combo after the Fender Vibroverb. See FendaVibranteCircuit. */
class FendaVibrante final : public CircuitAmp<dsp::FendaVibranteCircuit>
{
public:
    FendaVibrante (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaVibranteCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& bright;
};
}
