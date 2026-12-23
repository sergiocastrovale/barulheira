#include "Phaser.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace barulheira
{
namespace
{
struct Design
{
    int stages, sections;       // of each section
    double centre, reach;       // of the sweep in Hz, and octaves to both sides at full Depth
};

Design designOf (int mode)
{
    switch (mode)
    {
        case Phaser::four:      return { 4, 1, 610.0, 3.2 };
        case Phaser::ten:       return { 10, 1, 2640.0, 2.4 };
        case Phaser::twelve:    return { 6, 2, 1170.0, 2.9 };
        case Phaser::fall:
        case Phaser::rise:      return { 12, 1, 0.0, 0.0 };
        default:                return { 8, 1, 1850.0, 2.6 };
    }
}

bool isEndless (int mode)       { return mode == Phaser::fall || mode == Phaser::rise; }

constexpr int stepsPerCycle = 4;
constexpr double lowestCorner = 9.2;            // Hz, of a pair that begins or ends its way in Fall and Rise
constexpr double lowCutHz = 150.0;              // notes below this keep their weight in Fall and Rise
constexpr double returnCutHz = 90.0;            // resonance leaves the lowest notes alone
constexpr double swapSeconds = 0.005;

/** Share of the distance that a value with this time constant covers in "seconds". */
double share (double seconds, double constant)  { return 1.0 - std::exp (-seconds / constant); }

/** -1 at whole cycles, 1 in between. */
double triangle (double cycles)                 { return 1.0 - 4.0 * std::abs (cycles - std::floor (cycles) - 0.5); }

/** Always the same number from -1 to 1 for the same step, so a song sounds the same every time. */
double randomPosition (std::int64_t step)
{
    auto x = (std::uint64_t) step + 0x9e3779b97f4a7c15u;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9u;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebu;
    return 2.0 * (double) ((x ^ (x >> 31)) >> 11) / 9007199254740992.0 - 1.0;
}
}

double Phaser::cycleSeconds (float knob)        { return 16.0 * std::pow (0.2 / 16.0, (double) knob); }
double Phaser::feedback (float knob)            { return 0.93 * std::pow ((double) knob, 2.1); }

double Phaser::corner (int mode, double depth, double position)
{
    const auto design = designOf (mode);
    // Between a straight line in octaves and one in Hz: the sweep hurries through the lows and lingers above.
    constexpr auto bend = 0.3;
    const auto bent = (2.0 * std::log1p (bend * position) - std::log (1.0 - bend * bend)) / std::log ((1.0 + bend) / (1.0 - bend));
    return design.centre * std::exp2 (design.reach * depth * bent);
}

//==============================================================================
void Phaser::prepare (double newSampleRate)
{
    sampleRate = newSampleRate;
    tickLength = std::max (1, (int) std::lround (sampleRate / 3000.0));
    lowCutCorner = std::tan (std::numbers::pi * lowCutHz / sampleRate);
    returnCutCorner = std::tan (std::numbers::pi * returnCutHz / sampleRate);
}

void Phaser::clear()
{
    for (auto& stage : stages)
        stage.state = stage.input = {};

    lowCut = {};
    returnCut = {};
}

void Phaser::reset (const Settings& settings)
{
    mode = settings.mode;
    depth = settings.depth;
    amount = feedback (settings.resonance);
    phase = settings.songCycles.value_or (0.0);
    position = randomPosition ((std::int64_t) std::floor (phase * stepsPerCycle));
    heard = 1.0;
    untilTick = 0;
    clear();

    // Twice: the first puts every pair in its place, the second leaves nothing to glide to.
    for (int i = 0; i < 2; ++i)
    {
        tick (settings, phase);
        advance (tickLength);
    }

    phase = settings.songCycles.value_or (0.0);
}

void Phaser::advance (int samples)
{
    for (auto& stage : stages)
    {
        stage.through.advance (samples);
        stage.kept.advance (samples);
    }

    for (auto* glide : { &back, &wet, &level })
        glide->advance (samples);
}

void Phaser::tick (const Settings& settings, double songCycles)
{
    const auto seconds = tickLength / sampleRate;
    const auto knobs = share (seconds, 0.020);
    depth += knobs * (settings.depth - depth);
    amount += knobs * (feedback (settings.resonance) - amount);

    // A song that jumps, or a knob, may put the phase elsewhere. Only the part of a cycle matters for the sound.
    std::int64_t ahead = 0;

    if (settings.seconds <= 0.0)
    {
        phase += knobs * (std::round (phase) - phase);
    }
    else
    {
        phase += seconds / settings.seconds;

        if (settings.songCycles.has_value())
        {
            const auto error = songCycles - phase;
            ahead = std::llround (error);
            phase += knobs * (error - (double) ahead);
        }
    }

    // Two sections in a row share the resonance, so its peaks are as high as those of one.
    const auto design = designOf (mode);
    const auto returned = design.sections == 1 ? amount : 1.0 - std::sqrt (1.0 - amount);
    // Without a sweep to scale, Depth sets how deep the notches of Fall and Rise are.
    const auto mixed = isEndless (mode) ? 0.4 + 0.6 * depth : 1.0;
    // A guitar stays as loud as it came in, and gets a little louder with much resonance.
    const auto volume = (design.sections == 1 ? std::pow (1.0 - returned, 0.35) : 0.903 * std::sqrt (1.0 - returned)) / std::sqrt (1.0 + mixed * mixed);
    back.aim (returned, tickLength);
    wet.aim (mixed, tickLength);
    level.aim (volume, tickLength);

    if (! isEndless (mode))
    {
        const auto wanted = mode == step ? randomPosition ((std::int64_t) std::floor (phase * stepsPerCycle) + ahead * stepsPerCycle)
                                         : triangle (phase);
        position += (mode == step ? share (seconds, 0.003) : 1.0) * (wanted - position);

        const auto hz = std::min (corner (mode, depth, position), 0.45 * sampleRate);
        const auto g = std::tan (std::numbers::pi * hz / sampleRate), lowPass = g / (1.0 + g);

        for (auto& stage : stages)
        {
            stage.through.aim (2.0 * lowPass - 1.0, tickLength);
            stage.kept.aim (2.0 * (1.0 - lowPass), tickLength);
        }

        return;
    }

    // Six pairs, evenly spread over eleven octaves, all on their way in the same direction. A pair that has
    // reached one end goes on at the other. Nobody hears that: a pair far below the sound turns it by a whole
    // circle, and a pair far above it not at all, which is the same.
    for (int i = 0; i < pairs; ++i)
    {
        const auto way = (phase + i) / pairs, rounds = std::floor (way);
        const auto place = mode == rise ? way - rounds : 1.0 - (way - rounds);

        // Close to the ends the corner runs away to nothing and to infinity.
        const auto fromBottom = std::min (1.0, 2.0 * pairs * place), fromTop = std::min (1.0, 2.0 * pairs * (1.0 - place));
        const auto hz = std::min (lowestCorner * std::exp2 (octavesApart * pairs * place), 0.49 * sampleRate);
        const auto g = std::tan (std::numbers::pi * hz / sampleRate) * fromBottom, lowPass = g / (fromTop + g);
        const auto through = 2.0 * lowPass - 1.0, kept = 2.0 * (1.0 - lowPass) * fromBottom;

        for (auto* stage : { &stages[(size_t) (2 * i)], &stages[(size_t) (2 * i + 1)] })
        {
            if (places[(size_t) i] != (int) rounds)
            {
                // As if it had been there for long: at the bottom it holds nothing, at the top the sound that
                // enters the pair, which now goes through both filters unchanged.
                stage->state = mode == rise ? Sides {} : stages[(size_t) (2 * i)].input;
                stage->through.jump (through);
                stage->kept.jump (kept);
            }

            stage->through.aim (through, tickLength);
            stage->kept.aim (kept, tickLength);
        }

        places[(size_t) i] = (int) rounds;
    }
}

//==============================================================================
/** Dry and shifted sound together. */
double Phaser::run (int section, int side, double in)
{
    const auto length = designOf (mode).stages;
    const auto first = stages.begin() + section * length, last = first + length;
    const auto s = (size_t) side;
    const auto endless = isEndless (mode);

    // What comes out for no input, and for each volt of input. With both, the loop needs no delay.
    auto rest = 0.0, gain = 1.0;

    for (auto stage = first; stage != last; ++stage)
    {
        rest = stage->through.now * rest + stage->kept.now * stage->state[s];
        gain *= stage->through.now;
    }

    const auto g = lowCutCorner, damping = std::numbers::sqrt2 + g, scale = 1.0 / (1.0 + g * damping);
    const auto highPass = [&] (double x) { return (x - damping * lowCut[0][s] - lowCut[1][s]) * scale; };

    if (endless)
    {
        rest = highPass (rest);
        gain *= scale;
    }

    auto& cut = returnCut[(size_t) section][s];
    const auto returnScale = 1.0 / (1.0 + returnCutCorner);
    const auto sum = endless ? (in + back.now * rest) / (1.0 - back.now * gain)
                             : (in + back.now * returnScale * (rest - cut)) / (1.0 - back.now * returnScale * gain);
    auto shifted = sum;

    for (auto stage = first; stage != last; ++stage)
    {
        const auto out = stage->through.now * shifted + stage->kept.now * stage->state[s];
        stage->state[s] += (stage->through.now + 1.0) * (shifted - stage->state[s]);
        stage->input[s] = shifted;
        shifted = out;
    }

    if (endless)
    {
        shifted = highPass (shifted);
        const auto band = g * shifted + lowCut[0][s], low = g * band + lowCut[1][s];
        lowCut[0][s] = 2.0 * band - lowCut[0][s];
        lowCut[1][s] = 2.0 * low - lowCut[1][s];
    }
    else
    {
        cut += 2.0 * returnCutCorner * returnScale * (shifted - cut);
    }

    return level.now * (sum + wet.now * shifted);
}

void Phaser::process (float* const* channels, int numChannels, int samples, const Settings& settings)
{
    const auto sides = std::min (numChannels, 2);
    const auto change = 1.0 / (swapSeconds * sampleRate);

    for (int i = 0; i < samples; ++i)
    {
        if (untilTick == 0)
        {
            untilTick = tickLength;

            if (mode != settings.mode && heard <= 0.0)
            {
                // Nothing of the effect is heard now. Jump to the new places instead of gliding there.
                mode = settings.mode;
                clear();
                tick (settings, phase);
                advance (tickLength);
            }

            tick (settings, settings.songCycles.value_or (0.0) + (settings.seconds > 0.0 ? (i + tickLength) / (sampleRate * settings.seconds) : 0.0));
        }

        --untilTick;
        heard = std::clamp (heard + (mode == settings.mode ? change : -change), 0.0, 1.0);

        for (int side = 0; side < sides; ++side)
        {
            const auto in = (double) channels[side][i];
            auto out = run (0, side, in);

            if (mode == twelve)
                out = run (1, side, out);

            channels[side][i] = (float) (in + heard * (out - in));
        }

        advance (1);
    }
}
}
