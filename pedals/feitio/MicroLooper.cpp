#include "MicroLooper.h"

namespace barulheira
{
namespace
{
struct Step { float last; double value; };              // last MIDI value of the range

template <size_t size>
double lookUp (const std::array<Step, size>& steps, float knob)
{
    for (const auto& s : steps)
        if (knob * 127.0f < s.last + 0.5f)
            return s.value;

    return steps.back().value;
}

/** Leaves everything below 1 alone and never gets to 2, however much is added up. */
float bound (float x)                                   { return std::abs (x) <= 1.0f ? x : std::copysign (2.0f - 1.0f / std::abs (x), x); }
}

double MicroLooper::tapeSpeed (float knob)
{
    static constexpr std::array<Step, 8> steps { { { 4, -4 }, { 23, -2 }, { 42, -1 }, { 61, -0.5 }, { 84, 0.5 }, { 97, 1 }, { 119, 2 }, { 127, 4 } } };
    return lookUp (steps, knob);
}

double MicroLooper::stretchRate (float knob)
{
    static constexpr std::array<Step, 9> steps { { { 15, -1 }, { 30, -1 / 1.5 }, { 46, -0.5 }, { 60, -0.25 }, { 80, 0 }, { 96, 0.25 }, { 111, 0.5 }, { 126, 1 / 1.5 }, { 127, 1 } } };
    return lookUp (steps, knob);
}

void MicroLooper::prepare()
{
    for (auto& side : memory)
        side.resize (memorySize);
}

void MicroLooper::reset()
{
    for (auto& side : memory)
        std::fill (side.begin(), side.end(), 0.0f);

    write = start = 0;
    looping = false;
    level = dubLevel = pan = panTarget = 0.0f;
    recordLevel = 1.0f;
    dubbed = {};
    position = old = {};
    speed = { 1.0, 1.0 };
    fading = 0;
    region = loopTicks;
    inSlice = anchor = panPhase = 0.0;
}

void MicroLooper::setControls (const Settings& s, int fadeLength, double panPerTick)
{
    if (s.mode != settings.mode)
    {
        inSlice = 0.0;
        anchor = position[0];
    }

    settings = s;
    fade = fadeLength;
    panStep = panPerTick;
}

//==============================================================================
float MicroLooper::at (size_t side, double p) const
{
    const auto whole = (int) std::floor (p);
    const auto& m = memory[side];
    const auto i = start + whole;
    return dsp::Ring::between (m[(size_t) ((i - 1) & mask)], m[(size_t) (i & mask)], m[(size_t) ((i + 1) & mask)], m[(size_t) ((i + 2) & mask)], (float) (p - whole));
}

/** The end of the loop fades into what came before its start, so it goes round without a click. */
float MicroLooper::loopAt (size_t side, double p) const
{
    const auto x = at (side, p);
    const auto beyond = (float) (p - (loopTicks - fade));
    return beyond <= 0.0f ? x : x + beyond / (float) fade * (at (side, p - region) - x);
}

double MicroLooper::wrap (double p) const
{
    while (p >= loopTicks)              p -= region;
    while (p < loopTicks - region)      p += region;
    return p;
}

void MicroLooper::jump (std::array<double, 2> to, int ticks)
{
    old = position;
    position = { wrap (to[0]), wrap (to[1]) };
    fading = fadeTicks = juce::jmax (1, ticks);
}

/** Adds the clean signal to every place that the head has passed in this tick. */
void MicroLooper::overdub (size_t side, double from, double to, float before, float now)
{
    const auto distance = to - from;
    const auto add = [&] (int cell, float x)
    {
        auto& place = memory[side][(size_t) ((start + cell) & mask)];
        place = bound (place + x);
    };

    for (auto cell = (int) std::floor (juce::jmin (from, to)) + 1; cell <= (int) std::floor (juce::jmax (from, to)); ++cell)
    {
        const auto x = before + (float) ((cell - from) / distance) * (now - before);
        add (cell, x);

        if (cell >= loopTicks - fade)
            add (cell - region, x);
    }
}

//==============================================================================
void MicroLooper::capture()
{
    looping = true;
    start = (write - loopTicks) & mask;
    region = loopTicks;
    fading = 0;
    inSlice = 0.0;

    const auto backwards = (settings.mode == tape && tapeSpeed (settings.modify) < 0.0) || (settings.mode == stretch && ! stretchForwards (settings.modify));
    anchor = backwards ? loopTicks - 1.0 : 0.0;
    position = { anchor, anchor };
    speed = { 0.0, 0.0 };
}

/** Recording goes on where the loop ended. Both sides of the cut fade, for the next loop may contain it. */
void MicroLooper::release()
{
    looping = false;
    recordLevel = 0.0f;

    for (auto& side : memory)
        for (int i = 0; i < fade; ++i)
            side[(size_t) ((write - 1 - i) & mask)] *= (float) i / (float) fade;
}

void MicroLooper::nextSlice (bool playing)
{
    const auto longest = settings.mode == env ? 32000.0 : 16000.0, shortest = settings.mode == env ? 640.0 : 400.0;
    const auto slice = std::round (shortest * std::pow (longest / shortest, (double) settings.length));
    const auto overlap = juce::jmin (fade, (int) slice / 3);
    inSlice += 1.0;

    if (settings.mode == env)
    {
        if (playing && inSlice >= slice - overlap && fading == 0)
        {
            // Not from the start, but from a little before it, so that the end can fade into it.
            const auto back = inSlice + overlap;
            jump ({ position[0] - back, position[1] - back }, overlap);
            inSlice = -overlap;
            panTarget = settings.spread ? (panTarget > 0.0f ? -0.9f : 0.9f) : 0.0f;
        }
        else if (inSlice >= slice)
        {
            inSlice = 0.0;
            panTarget = 0.0f;
        }
    }
    else if (inSlice >= slice)
    {
        anchor = wrap (anchor + stretchRate (settings.modify) * inSlice);
        inSlice = 0.0;

        const auto gap = std::abs (anchor - position[0]);
        if (gap > 0.5 && gap < loopTicks - 0.5)
            jump ({ anchor, anchor }, juce::jmin ((int) slice / 2, 4 * fade));
    }
}

MicroLooper::Frame MicroLooper::tick (Frame heard, Frame clean, bool playing)
{
    const auto step = 1.0f / (float) fade;

    if (settings.on && ! looping && level <= 0.0f)
        capture();
    else if (! settings.on && looping)
        release();

    if (! looping)
    {
        recordLevel = juce::jmin (1.0f, recordLevel + step);
        for (size_t side = 0; side < 2; ++side)
            memory[side][(size_t) (write & mask)] = bound (recordLevel * heard[side]);
        write = (write + 1) & mask;
    }

    level = juce::jlimit (0.0f, 1.0f, level + (looping ? step : -step));

    if (level <= 0.0f)
        return {};

    // The length of the tape may only change where nobody hears it.
    const auto wanted = settings.mode == tape ? juce::roundToInt (1000.0f + 63000.0f * settings.length * settings.length) : loopTicks;

    if (wanted != region && fading == 0 && juce::jmax (position[0], position[1]) < loopTicks - fade - 4)
    {
        const auto before = position;
        region = wanted;
        const std::array<double, 2> inside { wrap (before[0]), wrap (before[1]) };
        if (inside != before)
            jump (inside, fade);
    }

    const auto direction = settings.mode == tape ? tapeSpeed (settings.modify) : settings.mode == stretch && ! stretchForwards (settings.modify) ? -1.0 : 1.0;
    const auto apart = settings.mode == tape && settings.spread;
    const std::array<double, 2> target { apart ? -std::abs (direction) : direction, apart ? std::abs (direction) : direction };

    // Both sides meet again when spread is switched off.
    if (! apart && fading == 0 && std::abs (position[0] - position[1]) > 0.01)
        jump ({ position[1], position[1] }, fade);

    dubLevel = juce::jlimit (0.0f, 1.0f, dubLevel + (settings.overdub && looping ? step : -step));
    const Frame dub { dubLevel * clean[0], dubLevel * clean[1] };
    Frame out;

    for (size_t side = 0; side < 2; ++side)
    {
        out[side] = loopAt (side, position[side]);

        if (fading > 0)
        {
            out[side] += (float) fading / (float) fadeTicks * (loopAt (side, old[side]) - out[side]);
            old[side] = wrap (old[side] + speed[side]);
        }

        speed[side] += (target[side] - speed[side]) * juce::jmin (1.0, 4.0 * step);
        if (std::abs (target[side] - speed[side]) < 1.0e-4)
            speed[side] = target[side];

        const auto next = position[side] + speed[side];
        if (dubLevel > 0.0f)
            overdub (side, position[side], next, dubbed[side], dub[side]);
        position[side] = wrap (next);
    }

    dubbed = dub;

    if (fading > 0)
        --fading;

    if (settings.mode != tape)
        nextSlice (playing);

    if (settings.mode == stretch)
    {
        panPhase += panStep;
        panPhase -= std::floor (panPhase);
        panTarget = settings.spread ? 0.8f * (float) std::sin (juce::MathConstants<double>::twoPi * panPhase) : 0.0f;
    }
    else if (settings.mode == tape || ! settings.spread)
    {
        panTarget = 0.0f;
    }

    pan += juce::jlimit (-step, step, panTarget - pan);
    return { level * juce::jmin (1.0f, 1.0f - pan) * out[0], level * juce::jmin (1.0f, 1.0f + pan) * out[1] };
}
}
