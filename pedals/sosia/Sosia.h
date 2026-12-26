#pragma once

#include "Pedal.h"
#include "PitchChanger.h"

namespace barulheira
{
/** Digital pitch changer with the controls of the Eventide H949. See PitchChanger. */
class Sosia final : public Pedal
{
public:
    explicit Sosia (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    void prepareEffect() override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;
    double secondsOfEchoes() const override;

    static bool isOn (const std::atomic<float>& control)        { return control > 0.5f; }
    PitchChanger::Settings settings() const;
    /** What the four buttons do depends on the one beside them. */
    int chosenFunction() const                                  { return juce::roundToInt (function.load()) + (isOn (pitch) ? 4 : 0); }
    void setMix (bool atOnce);
    /** In thousandths. */
    int shownRatio() const;

    const std::atomic<float> &input = raw ("input"), &mainFeedback = raw ("main_feedback"), &delayFeedback = raw ("delay_feedback"), &low = raw ("low"), &high = raw ("high"),
                             &manual = raw ("manual"), &mix = raw ("mix"), &stereo = raw ("stereo"), &pitch = raw ("pitch"), &function = raw ("function"),
                             &soft = raw ("soft"), &repeat = raw ("repeat"), &deglitch = raw ("deglitch");
    std::array<const std::atomic<float>*, 6> mainSteps {}, delaySteps {};

    PitchChanger changer;
    juce::AudioBuffer<float> in, main, delayed;
    juce::SmoothedValue<float> dryGain, wetGain, apart;         // apart: 1 with the main output at the left and the other at the right
    std::atomic<float> peak { 0.0f };                           // what the lamps show
    std::atomic<int> swing { 1000 };                            // the ratio of RANDOM and FLANGE in thousandths
};
}
