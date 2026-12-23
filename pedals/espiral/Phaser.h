#pragma once

#include <array>
#include <optional>

namespace barulheira
{
/** Phaser with the seven modes of the Boss PH-3.

    The original is digital and its program is not public. What is known comes from its manual and from
    fitting this very model to the recordings Boss made of it. docs/pedals/espiral.md tells which number is which.

    Up to twelve first-order all-pass filters turn the phase of the sound. Added to the sound itself, that
    leaves a notch wherever the turn is half a circle. The sum also goes back into the filters (resonance).
*/
class Phaser
{
public:
    enum Mode { four, eight, ten, twelve, fall, rise, step };

    struct Settings
    {
        float depth, resonance;             // 0...1
        int mode;
        double seconds;                     // one cycle. 0: stand still, at the lowest point
        std::optional<double> songCycles;   // cycles since the start of the song, to stay with it
    };

    void prepare (double sampleRate);
    void reset (const Settings&);
    void process (float* const* channels, int numChannels, int samples, const Settings&);

    /** Time of a cycle for a position of the Rate knob, 0...1. */
    static double cycleSeconds (float knob);
    /** Amount that goes back into the filters, for a position of the Res knob. */
    static double feedback (float knob);
    /** Where the filters turn the phase by a quarter circle, in Hz. position: -1 lowest, 1 highest. */
    static double corner (int mode, double depth, double position);

    /** Fall and Rise: distance between two notches, which is also how far they move in a cycle. */
    static constexpr double octavesApart = 1.85;

private:
    static constexpr int maximumStages = 12, pairs = maximumStages / 2;
    using Sides = std::array<double, 2>;

    /** A value that moves in a straight line from tick to tick. */
    struct Glide
    {
        double now = 0.0, change = 0.0;

        void jump (double to)               { now = to; change = 0.0; }
        void aim (double to, int samples)   { change = (to - now) / samples; }
        void advance (int samples = 1)      { now += change * samples; }
    };

    /** out = through * in + kept * state */
    struct Stage
    {
        Glide through, kept;
        Sides state {}, input {};
    };

    void tick (const Settings&, double songCycles);
    void advance (int samples);
    void clear();
    double run (int section, int side, double in);

    double sampleRate = 48000.0;
    int tickLength = 16, untilTick = 0;

    int mode = four;
    double phase = 0.0;                     // in cycles, never jumps
    double depth = 0.0, amount = 0.0;       // smoothed. amount: Res turned into feedback
    double position = 0.0;                  // of the Step mode
    double heard = 1.0;                     // falls to 0 and rises again while the mode changes

    std::array<Stage, maximumStages> stages;
    Glide back, wet, level;                 // feedback, share of the shifted sound, volume
    std::array<int, pairs> places {};       // Fall and Rise: how often each pair has gone round
    std::array<Sides, 2> lowCut {};         // of the shifted sound in Fall and Rise
    std::array<Sides, 2> returnCut {};      // of the resonance in the other modes, one for each section
    double lowCutCorner = 0.0, returnCutCorner = 0.0;
};
}
