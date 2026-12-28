#pragma once

#include "CircuitStage.h"
#include "LembraCircuit.h"

namespace barulheira
{
/** Digital delay after the TC Electronic Flashback. See LembraCircuit. */
class Lembra final : public CircuitPedal<LembraCircuit>
{
public:
    explicit Lembra (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    LembraCircuit::Controls getControls() const override;
    int getSwitches() const override;
    double secondsOfEchoes() const override;

    static int chosen (const std::atomic<float>& control)       { return juce::roundToInt (control.load()); }
    bool follows() const                                        { return sync > 0.5f && transport.beatsPerMinute > 0.0; }

    const std::atomic<float> &character = raw ("type"), &notes = raw ("notes"), &sync = raw ("sync");
};
}
