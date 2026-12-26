#pragma once

#include "Parameters.h"
#include "PedalLayout.h"
#include "dsp/SmoothedSwitch.h"

#include <juce_dsp/juce_dsp.h>

namespace barulheira
{
/** Where the DAW is in the song. */
struct Transport
{
    double beatsPerMinute = 0.0;            // 0: the DAW does not tell
    double beat = 0.0;                      // quarter notes since the start of the song
    bool playing = false;
};

/** Something with a power switch that the signal goes through.

    A stage implements prepareEffect(), processEffect() and resetEffect(). Switching it on and off,
    delay matching and recovery from broken input are done here.
*/
class Stage
{
public:
    virtual ~Stage() = default;

    /** Allocates everything. Call while no audio is running. */
    void prepare (double sampleRate, int maximumBlock, int channels);

    /** Processes at most maximumBlock samples in place. While switched off this only delays.
        The transport tells the position of the first sample. */
    void process (juce::AudioBuffer<float>&, const Transport& = {});

    /** Forgets the past and jumps to the present knob positions. Safe while audio is running. */
    void reset();

    /** Whether echoes go on when the stage is switched off. If not, they stop with it. */
    void setRingsOn (bool wanted)                               { ringsOn = wanted; }

    int getLatency() const                                      { return latency; }

    /** Whether something may go on for many seconds after the input has ended. */
    bool hasEchoes() const                                      { return power > 0.5f && secondsOfEchoes() >= 0.0; }

    /** For tests: how often any effect broke down and had to start over. */
    static inline std::atomic<int> breakdowns { 0 };

    /** Full parameter ID of one of the stage's own controls. */
    juce::String parameterID (const juce::String& control) const { return prefix + "_" + control; }

protected:
    enum class WhenOff { pass, mute };

    Stage (ParameterState&, juce::String prefix, const juce::String& powerID, WhenOff);

    /** Sizes from the last prepare(). */
    double sampleRate = 48000.0;
    int maximumBlock = 0, channels = 0;

    /** Valid in processEffect(). */
    Transport transport;

    virtual void prepareEffect() = 0;
    virtual void processEffect (juce::AudioBuffer<float>&) = 0;
    virtual void resetEffect() = 0;

    /** For echoes: so many seconds may they go on by themselves after the stage was switched off, before they are faded
        out. Negative: there are none. */
    virtual double secondsOfEchoes() const                      { return -1.0; }

    /** Call from prepareEffect() if the effect delays the signal. The clean signal is delayed to match. */
    void setEffectLatency (int samples)                         { latency = samples; }

    /** Real-time safe read of a control in its own units. */
    const std::atomic<float>& raw (const char* control) const   { return *params.getRawParameterValue (parameterID (control)); }

private:
    void processRinging (juce::AudioBuffer<float>&);
    bool startsOver (juce::AudioBuffer<float>&);
    /** Makes a clean signal as late as the effect is. */
    void delay (juce::AudioBuffer<float>&, int used, int length);

    ParameterState& params;
    const juce::String prefix;
    const std::atomic<float>& power;
    const WhenOff whenOff;

    dsp::SmoothedSwitch wetness;
    juce::AudioBuffer<float> dry;
    juce::AudioBuffer<float> onTheWay;          // what the delay has not given back yet
    int latency = 0;
    bool asleep = false;

    std::atomic<bool> ringsOn { false };
    bool ringing = false;                       // there may be echoes to hear
    float echoes = 1.0f;                        // their level
    int sinceOff = 0, quiet = 0;                // samples

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Stage)
};
}
