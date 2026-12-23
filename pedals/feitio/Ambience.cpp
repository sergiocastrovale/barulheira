#include "Ambience.h"

namespace barulheira
{
namespace
{
constexpr int taps = 8;
constexpr std::array<float, taps> tapGain { 0.42f, -0.35f, 0.32f, 0.29f, -0.25f, 0.23f, 0.21f, -0.19f };
constexpr std::array<std::array<float, taps>, 2> tapPlace { { { 0.11f, 0.19f, 0.29f, 0.41f, 0.53f, 0.67f, 0.83f, 1.0f },
                                                              { 0.14f, 0.23f, 0.33f, 0.46f, 0.59f, 0.73f, 0.89f, 1.0f } } };
constexpr std::array<std::array<int, 4>, 2> smearTicks { { { 739, 1117, 1693, 2467 }, { 797, 1051, 1753, 2383 } } };
constexpr std::array<int, 2> blurTicks { 1361, 1429 };

/** Leaves everything below 1 alone and never gets to 2, so that repeats can go on for ever. */
float bound (float x)                                   { return std::abs (x) <= 1.0f ? x : std::copysign (2.0f - 1.0f / std::abs (x), x); }
}

double Ambience::slipSpeed (float knob)
{
    const auto semitones = std::round (24.0 * std::abs (2.0 * knob - 1.0)) - 12.0;
    return (knob < 0.5f ? -1.0 : 1.0) * std::pow (2.0, semitones / 12.0);
}

void Ambience::prepare()
{
    for (size_t side = 0; side < 2; ++side)
    {
        ring[side].prepare (65000);
        blur[side].samples = blurTicks[side];
        blur[side].ring.prepare (blurTicks[side]);

        for (size_t i = 0; i < 4; ++i)
        {
            smear[side][i].samples = smearTicks[side][i];
            smear[side][i].ring.prepare (smearTicks[side][i]);
        }
    }
}

void Ambience::reset (const Settings& s)
{
    settings = active = s;
    level = s.on ? 1.0f : 0.0f;
    entry = 1.0f;
    frozen = s.freeze ? 1.0f : 0.0f;
    fading = inWindow = 0;
    size = oldSize = 0;
    age = oldAge = 2.0;
    writing = true;
    writeLevel = 1.0f;
    panPhase = 0.0;

    for (size_t side = 0; side < 2; ++side)
    {
        ring[side].reset();
        blur[side].ring.reset();
        for (auto& d : smear[side])
            d.ring.reset();
    }
}

void Ambience::setControls (const Settings& s, int fadeLength, double panPerTick)
{
    settings = s;
    fade = fadeLength;
    panStep = panPerTick;
}

/** Changes a delay without bending the pitch: the new one fades in while the old one fades out. */
void Ambience::setSize (int wanted)
{
    if (size == 0)
        size = oldSize = wanted;

    if (fading > 0)
        --fading;
    else if (wanted != size)
    {
        oldSize = std::exchange (size, wanted);
        fading = 4 * fade;
    }
}

//==============================================================================
Ambience::Frame Ambience::cluster (Frame in)
{
    setSize (1200 + juce::roundToInt (22000.0f * settings.time * settings.time));
    const auto old = (float) fading / (float) (4 * fade);
    const auto again = 0.25f + 0.6f * settings.time;
    const auto wet = std::sin (settings.modify * juce::MathConstants<float>::halfPi), clear = std::cos (settings.modify * juce::MathConstants<float>::halfPi);
    const auto now = readAt (size - 1), before = readAt (oldSize - 1);
    Frame out {};

    for (size_t side = 0; side < 2; ++side)
    {
        const auto places = active.spread ? tapPlace[side] : tapPlace[0];

        for (size_t i = 0; i < taps; ++i)
        {
            // Spread out, every other echo comes from the other side.
            const auto& from = ring[active.spread && (i & 1) != 0 ? 1 - side : side];
            const auto fresh = from.read ((int) (places[i] * (float) size));
            out[side] += tapGain[i] * (old > 0.0f ? fresh + old * (from.read ((int) (places[i] * (float) oldSize)) - fresh) : fresh);
        }

        // Around the loop: blurred more each time, or untouched for ever.
        const auto last = now[side] + old * (before[side] - now[side]);
        const auto blurred = last + settings.modify * (blur[side].process (last, 0.6f) - last);
        ring[side].push (bound ((1.0f - frozen) * (in[side] + again * blurred) + frozen * last));

        auto smooth = out[side];
        for (auto& d : smear[side])
            smooth = d.process (smooth, 0.65f);

        out[side] = 1.5f * (clear * out[side] + wet * smooth);
    }

    return out;
}

Ambience::Frame Ambience::echo (Frame in)
{
    setSize (delayTicks (settings.time));
    const auto old = (float) fading / (float) (4 * fade);
    const auto now = readAt (size - 1), before = readAt (oldSize - 1);
    const Frame out { now[0] + old * (before[0] - now[0]), now[1] + old * (before[1] - now[1]) };
    const auto again = settings.modify + frozen * (1.0f - settings.modify), fresh = 1.0f - frozen;

    if (active.spread)
    {
        // Left first, then to and fro.
        ring[0].push (bound (0.5f * fresh * (in[0] + in[1]) + again * out[1]));
        ring[1].push (again * out[0]);
    }
    else
    {
        for (size_t side = 0; side < 2; ++side)
            ring[side].push (bound (fresh * in[side] + again * out[side]));
    }

    return out;
}

Ambience::Frame Ambience::slipping (Frame in)
{
    // While frozen, nothing new comes in and the last window repeats.
    if (writing == settings.freeze)
    {
        writing = ! settings.freeze;
        writeLevel = 0.0f;

        if (settings.freeze)
            for (auto& side : ring)
                side.fadeEnd (fade);
    }

    if (writing)
    {
        writeLevel = juce::jmin (1.0f, writeLevel + 1.0f / (float) fade);
        for (size_t side = 0; side < 2; ++side)
            ring[side].push (writeLevel * in[side]);
    }

    const auto window = 400 + juce::roundToInt (15600.0f * settings.time * settings.time);
    const auto overlap = juce::jmin (fade, window / 3);
    const auto speed = slipSpeed (settings.modify);
    const auto older = (writing ? 1.0 : 0.0) - speed;       // how the age of the played sample changes

    if (++inWindow >= window)
    {
        inWindow = 0;
        oldAge = age;
        age = 2.0 + juce::jmax (0.0, -older * (window + overlap));
        fading = overlap;
    }

    age = juce::jlimit (1.0, 64900.0, age + older);
    oldAge = juce::jlimit (1.0, 64900.0, oldAge + older);
    const auto old = (float) fading / (float) overlap;
    Frame out { ring[0].read (age), ring[1].read (age) };

    if (fading > 0)
    {
        --fading;
        for (size_t side = 0; side < 2; ++side)
            out[side] += juce::jmin (1.0f, old) * (ring[side].read (oldAge) - out[side]);
    }

    panPhase += panStep;
    panPhase -= std::floor (panPhase);
    const auto pan = active.spread ? 0.8f * (float) std::sin (juce::MathConstants<double>::twoPi * panPhase) : 0.0f;
    return { juce::jmin (1.0f, 1.0f - pan) * out[0], juce::jmin (1.0f, 1.0f + pan) * out[1] };
}

Ambience::Frame Ambience::tick (Frame in)
{
    // Another mode, or a pause: fade out, forget everything, fade in.
    const auto same = settings.mode == active.mode && settings.spread == active.spread;
    const auto step = 1.0f / (float) fade;
    level = juce::jlimit (0.0f, 1.0f, level + (settings.on && same ? step : -step));

    if (level <= 0.0f)
    {
        if (! std::exchange (asleep, true) || ! same)
            reset (settings);

        level = entry = 0.0f;
        return {};
    }

    asleep = false;

    frozen = juce::jlimit (0.0f, 1.0f, frozen + (settings.freeze ? step : -step));
    entry = juce::jmin (1.0f, entry + step);
    in = { entry * in[0], entry * in[1] };
    const auto out = active.mode == reverb ? cluster (in) : active.mode == delay ? echo (in) : slipping (in);
    return { level * out[0], level * out[1] };
}
}
