#pragma once

#include "dsp/Ring.h"

#include <juce_dsp/juce_dsp.h>

#include <array>

namespace barulheira
{
/** The reverb of Neblina: only the wet signal, stereo in and out.

    It follows the manual of the Strymon blueSky V2 in what every control does. The algorithms of that
    pedal are not public, these are our own. docs/pedals/neblina.md has the numbers and where they come from.
*/
class Reverb
{
public:
    enum Verb { plate, room, spring };
    enum Mod { off, light, deep };

    struct Settings
    {
        float decay, preDelay, low, high, shimmer;      // knobs 0...1
        int verb, mod;
    };

    /** Seconds until middle frequencies have dropped by 60 dB. */
    static float decaySeconds (int verb, float knob)
    {
        const auto shortest = verb == plate ? 0.5f : verb == room ? 0.3f : 0.6f;
        const auto longest = verb == plate ? 20.0f : verb == room ? 12.0f : 7.0f;
        return shortest * std::pow (longest / shortest, knob);
    }

    static float preDelaySeconds (float knob)           { return longestPreDelay * knob * knob; }

    void prepare (double sampleRate);
    /** Safe while audio is running. */
    void reset (const Settings&);
    /** Replaces the clean signal by its reverb. */
    void process (float* left, float* right, int samples, const Settings&);

private:
    static constexpr int lines = 8, interval = 32;
    static constexpr float longestPreDelay = 0.300f, longestLine = 0.150f;

    using Frame = std::array<float, 2>;                 // left, right
    using Lines = std::array<float, lines>;

    /** Four channels of first-order allpass filters in a row, which delay high notes more than low ones. */
    template <int sections>
    struct Dispersion
    {
        std::array<std::array<float, 4>, (size_t) sections + 1> memory {};

        void reset()                                    { memory = {}; }

        void process (std::array<float, 4>& x, float a)
        {
            for (int s = 0; s < sections; ++s)
            {
                auto& before = memory[(size_t) s];
                const auto& after = memory[(size_t) s + 1];     // the last output of this section, still old

                for (size_t i = 0; i < 4; ++i)
                {
                    const auto y = a * (x[i] - after[i]) + before[i];
                    before[i] = x[i];
                    x[i] = y;
                }
            }

            memory[sections] = x;
        }
    };

    /** Two read heads that take turns, each running faster or slower than the signal comes in. */
    struct PitchShifter
    {
        std::array<dsp::Ring, 2> memory;
        std::array<std::array<float, 2>, 2> smooth {}, bass {};     // two poles per side: against aliasing, and against rumble
        float window = 1.0f, position = 0.0f, ratio = 2.0f, pole = 0.5f, lowPole = 0.0f;

        void prepare (double sampleRate);
        void reset();
        void setRatio (float newRatio, double sampleRate);
        Frame process (Frame);
    };

    void clear();
    void update();                                      // every few samples
    float settle (float samples) const;
    void updateTank (float seconds);
    void updateSprings (float seconds);
    Frame tank (Frame);
    Frame springs (Frame);
    Frame coils (Frame);                                // one step of the springs, at their own rate

    double rate = 48000.0;
    Settings target {}, now {};
    int active = plate, untilUpdate = 0;
    float fade = 0.0f, entry = 0.0f;                    // of the wet signal and of what goes in, for a change of the verb type
    float smoothing = 1.0f, fadeStep = 1.0f;

    std::array<dsp::Ring, 2> preDelay;
    float preDelaySamples = 0.0f, preDelayStep = 0.0f;

    // Plate and room: eight delays that feed each other
    std::array<std::array<dsp::Diffuser, 4>, 2> inputDiffusers;
    std::array<dsp::Diffuser, lines> lineDiffusers;
    std::array<dsp::Ring, lines> delays;
    std::array<dsp::Ring, 2> reflections;
    Lines length {}, lengthStep {}, gain {}, lowGain {}, highGain {}, lowState {}, highState {}, wobble {};
    float lowPole = 0.0f, highPole = 0.0f, injection = 1.0f;
    float inputLowPole = 0.0f, inputHighPole = 0.0f;
    Frame inputLowState {}, inputHighState {};

    // Spring: two tanks with two springs each, at a fraction of the sample rate
    std::array<std::array<juce::dsp::IIR::Filter<float>, 4>, 2> down, up;
    std::array<juce::dsp::IIR::Filter<float>, 2> brilliance;            // what is above the reach of the springs
    int ratio = 5, phase = 0;
    Dispersion<50> wayIn;
    Dispersion<100> roundTrip;
    std::array<dsp::Ring, 4> firstTrip, trip;
    std::array<float, 4> tripLength {}, tripStep {}, tripGain {}, springLowState {}, springHighState {};
    float springLowPole = 0.0f, springHighPole = 0.0f;
    std::array<std::array<dsp::Diffuser, 3>, 2> brillianceDiffusers;
    std::array<dsp::Ring, 2> brillianceTrip;
    Frame brillianceState {};
    float brillianceGain = 0.0f, brilliancePole = 0.0f;

    PitchShifter shifter;
    Frame shifted {};
    float shimmerGain = 0.0f, tremolo = 0.0f, tremoloStep = 0.0f, tremoloDepth = 0.0f;
};
}
