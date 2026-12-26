#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <array>
#include <random>
#include <vector>

namespace barulheira
{
/** What a digital pitch changer of the seventies does with its memory of 400 ms: it writes at one speed and reads at another.

    The reader sooner or later meets the writer, or falls too far behind, and has to jump. How it jumps is the sound of such a
    unit: hard, softly between two readers, or at a place where both sides look alike. Follows the manual of the Eventide H949.
*/
class PitchChanger
{
public:
    enum Function { delay, random, flange, reverse, normal, extended, sharp, flat };

    struct Settings
    {
        double input, mainFeedback, delayFeedback, low, high, manual;       // knobs 0...1
        int function;
        int mainSteps, delaySteps;              // 0...63, each of them 6.25 ms
        bool soft;                              // algorithm 1, two readers. Otherwise algorithm 2
        bool deglitch;                          // the extra board, which finds the best place to jump to
        bool repeat;                            // the memory goes round and takes nothing new

        bool operator== (const Settings&) const = default;
    };

    static constexpr double stepSeconds = 0.00625, memorySeconds = 0.4, spanSeconds = 0.025, flangeSeconds = 0.010;

    /** What the display shows: how fast the main output reads. */
    static double ratioOf (int function, double knob);
    /** So many seconds of the memory do EXTEND and REVERSE use with these buttons for the delay. */
    static double segmentSeconds (int steps);

    void prepare (double sampleRate);
    void reset (const Settings&);

    /** Two channels each. The inputs are not changed. */
    void process (const float* const* input, float* const* main, float* const* delayed, int count, const Settings&);

    double getRatio() const                                     { return shownRatio; }
    /** The highest input since the last call, 1 is where the converters clip. */
    double takeLevel()                                          { return std::exchange (level, 0.0); }

private:
    static constexpr int sides = 2, taps = 24, phases = 128, octave = 12;
    using Pair = std::array<float, sides>;

    /** The last samples of both sides, always in one piece. */
    struct Memory
    {
        void prepare (int samples);
        void push (Pair);
        const float* ago (int side, int samples) const          { return data[(size_t) side].data() + at + size - samples; }

        std::array<std::vector<float>, sides> data;
        int size = 1, at = 0;
    };

    /** How the main output reads. A change of a switch starts another one, and the old one fades out. */
    struct Reader
    {
        int function = normal;
        bool soft = false, deglitch = false;
        double offset = 0.0, span = 0.0;        // samples: the fixed delay, and how far the reader may wander behind it
        double at = 0.0;                        // where it is in this span
        double other = 0.0, blend = 1.0;        // where it was before the last jump. 1: arrived
        double direction = 1.0, turn = 0.0;     // RANDOM and FLANGE go to and fro
    };

    Reader readerFor (const Settings&) const;
    Pair advance (Reader&);
    void jump (Reader&, double fadeSamples);
    double bestJump (double from, double shortest, double longest, bool closer) const;
    Pair read (double samplesAgo) const;
    Pair equalise (Pair);
    void designFilters();
    void makeKernels();

    double samplesOf (double seconds) const                     { return seconds * rate; }

    struct Second { double b0 = 1.0, b1 = 0.0, b2 = 0.0, a1 = 0.0, a2 = 0.0; std::array<double, sides> z1 {}, z2 {}; };
    static double run (Second&, int side, double x);

    double rate = 48000.0;
    Memory memory;
    std::vector<float> coarse;                                   // about 12 kHz, the sum of both sides, in which the extra board looks around
    int coarseSize = 1, coarseAt = 0, reduction = 4, phase = 0;
    double coarseSum = 0.0;

    using KernelSet = std::array<std::array<float, taps>, phases + 1>;
    std::vector<KernelSet> kernels = std::vector<KernelSet> (octave + 1);      // for 0, 1, 2... semitones up
    int kernel = 0;

    std::array<Second, 3> band;                                 // 15 kHz in front of the converters
    Second blocker, boost;                                      // no direct voltage in the loop, and the highs turned up
    std::array<double, sides> lowState {}, lowCut {}, highCut1 {}, highCut2 {};
    double lowCoefficient = 0.0, lowCutCoefficient = 0.0, highCutCoefficient = 0.0;

    Settings now {};
    Reader reader, before;
    double fade = 1.0, fadeStep = 0.0;                          // between the two
    int delayLength = 0, delayBefore = 0;
    double delayFade = 1.0;
    double round = 0.0;                                         // how much of what is written comes from the memory itself
    juce::SmoothedValue<double> ratio, gain, mainLevel, delayLevel, low, high;
    Pair returned {};
    double shownRatio = 1.0, level = 0.0;
    std::minstd_rand dice;
};
}
