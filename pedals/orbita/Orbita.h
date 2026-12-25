#pragma once

#include "CircuitStage.h"
#include "OrbitaCircuit.h"

namespace barulheira
{
/** Tape echo and spring reverb after the Roland RE-201 Space Echo. See OrbitaCircuit. */
class Orbita final : public CircuitPedal<OrbitaCircuit>
{
public:
    explicit Orbita (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    OrbitaCircuit::Controls getControls() const override;
    int getSwitches() const override;
    double secondsOfEchoes() const override;
    void observe (OrbitaCircuit&) override;

    int getMode() const                                         { return juce::roundToInt (mode.load()); }
    bool follows() const                                        { return sync > 0.5f && transport.beatsPerMinute > 0.0; }
    /** Position of the knob for the speed of the tape, or the closest one that makes the first head play a note of the song. */
    double rateInTime() const;

    const std::atomic<float> &mode = raw ("mode"), &normal = raw ("normal"), &level = raw ("level"), &sync = raw ("sync");
    std::atomic<float> peak { 0.0f }, average { 0.0f };         // what the lamp and the needle show
};
}
