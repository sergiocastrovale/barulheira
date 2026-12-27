#pragma once

#include "CircuitStage.h"
#include "Angulo530Circuit.h"

namespace barulheira
{
/** German rack preamp with four sounds after the Engl E530, with the power amp Mesa/Boogie 2:90. See Angulo530Circuit. */
class Angulo530 final : public CircuitAmp<dsp::Angulo530Circuit>
{
public:
    Angulo530 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Angulo530Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& bright, &sound;
};
}
