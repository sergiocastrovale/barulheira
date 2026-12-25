#pragma once

#include "Ambience.h"
#include "MicroLooper.h"
#include "Pedal.h"

namespace barulheira
{
/** Ambience and micro-looper after the Chase Bliss MOOD MKII.

    Both run on a clock of their own, which is the sample rate of everything they do. There is no filter
    against aliasing: a slow clock sounds rough, and stretches all times. The clean signal goes around it.
*/
class Feitio final : public Pedal
{
public:
    explicit Feitio (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

    /** In Hz, for a knob from 0 to 1. */
    static double clockRate (float knob);

private:
    enum Routing { input, inputAndLoop, loopOnly };
    using Frame = std::array<float, 2>;                 // left, right

    void prepareEffect() override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;
    /** What is frozen or in the loop would never end. */
    double secondsOfEchoes() const override                     { return freeze > 0.5f || loopOn > 0.5f ? 0.0 : 15.0; }

    Ambience::Settings wetSettings() const;
    MicroLooper::Settings loopSettings() const;
    void setClock();
    Frame tick (Frame clean, bool playing);

    const std::atomic<float>& time       = raw ("time");
    const std::atomic<float>& mix        = raw ("mix");
    const std::atomic<float>& length     = raw ("length");
    const std::atomic<float>& wetModify  = raw ("wet_modify");
    const std::atomic<float>& clock      = raw ("clock");
    const std::atomic<float>& loopModify = raw ("loop_modify");
    const std::atomic<float>& wetMode    = raw ("wet_mode");
    const std::atomic<float>& routing    = raw ("routing");
    const std::atomic<float>& loopMode   = raw ("loop_mode");
    const std::atomic<float>& freeze     = raw ("freeze");
    const std::atomic<float>& spread     = raw ("spread");
    const std::atomic<float>& overdub    = raw ("overdub");
    const std::atomic<float>& wetOn      = raw ("wet_on");
    const std::atomic<float>& loopOn     = raw ("loop_on");

    Ambience ambience;
    MicroLooper looper;

    double hertz = 64000.0, phase = 0.0;                // of the clock
    Frame result {}, lastResult {}, fromWet {}, fromLoop {};
    std::array<std::array<float, 4>, 2> history {};     // of the clean signal, newest first
    Frame rumble {};
    float envelope = 0.0f, toWet = 1.0f, direct = 1.0f, inWet = 0.0f;
    juce::SmoothedValue<float> dryGain, wetGain;
};
}
