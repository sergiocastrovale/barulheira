#pragma once

#include "CircuitStage.h"
#include "SaudadeCircuit.h"

namespace barulheira
{
/** Analog echo after the Electro-Harmonix Memory Toy. See SaudadeCircuit. */
class Saudade final : public CircuitPedal<SaudadeCircuit>
{
public:
    explicit Saudade (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    SaudadeCircuit::Controls getControls() const override       { return { delayInTime(), knob (1), knob (2), modulation > 0.5f }; }
    /** A new tempo moves the delay like a switch. */
    int getSwitches() const override                            { return (modulation > 0.5f ? 1 : 0) + (follows() ? 2 * juce::roundToInt (1000.0 * transport.beatsPerMinute) : 0); }

    /** Near the end of the knob the echoes grow by themselves, and would never end. */
    double secondsOfEchoes() const override                     { return knob (2) > 0.85 ? 0.0 : 15.0; }

    bool follows() const                                        { return sync > 0.5f && transport.beatsPerMinute > 0.0; }
    /** Position of the delay knob, or the closest one that makes a note of the song. */
    double delayInTime() const;

    const std::atomic<float> &modulation = raw ("mod"), &sync = raw ("sync");
};
}
