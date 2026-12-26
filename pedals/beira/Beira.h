#pragma once

#include "BeiraCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Digital delay after the Korg SDD-3000. See BeiraCircuit. */
class Beira final : public CircuitPedal<BeiraCircuit>
{
public:
    explicit Beira (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    BeiraCircuit::Controls getControls() const override;
    int getSwitches() const override;
    double secondsOfEchoes() const override;
    void observe (BeiraCircuit&) override;

    static bool isOn (const std::atomic<float>& control)        { return control > 0.5f; }
    static int chosen (const std::atomic<float>& control)       { return juce::roundToInt (control.load()); }
    bool follows() const                                        { return isOn (sync) && transport.beatsPerMinute > 0.0; }
    /** Of the knob at this position, or of the closest note of the song. */
    double secondsAt (double position) const;

    const std::atomic<float> &feedbackInverted = raw ("feedback_inv"), &low = raw ("low"), &high = raw ("high"), &waveform = raw ("waveform"),
                             &delay = raw ("delay"), &outputInverted = raw ("output_inv"), &attenuator = raw ("attenuator"), &sync = raw ("sync"), &hold = raw ("hold"), &stereo = raw ("stereo");
    std::atomic<float> peak { 0.0f };                           // what the lamps show
    std::atomic<bool> swing { false };
    std::atomic<int> timed { 0 };                               // milliseconds of the note, while the delay follows the song
};
}
