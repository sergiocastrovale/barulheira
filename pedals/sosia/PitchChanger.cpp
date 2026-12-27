#include "PitchChanger.h"

#include "dsp/Netlist.h"

namespace barulheira
{
namespace
{
constexpr double pi = juce::MathConstants<double>::pi;
constexpr double switchSeconds = 0.010, hardSeconds = 0.001, alikeSeconds = 0.005;     // how long a switch, a hard jump and one between places that look alike take
constexpr double shortestJump = 0.004, comparedSeconds = 0.010;
constexpr double nearest = 13.0;                                                       // samples that the interpolation needs

/** The converters: clean until shortly before their end. */
double converted (double x)
{
    const auto x2 = x * x, x4 = x2 * x2, x8 = x4 * x4;
    return x / std::sqrt (std::sqrt (std::sqrt (1.0 + x8 * x8 / (1.0 + x8))));
}
}

double PitchChanger::ratioOf (int function, double knob)
{
    switch (function)
    {
        case sharp:     return 1.0 + 0.07 * knob * knob;
        case flat:      return 1.0 - 0.07 * knob * knob;
        case random:
        case flange:    return 1.0 + 0.01 * knob * knob;
        default:        return 0.25 * std::exp2 (3.0 * knob);
    }
}

double PitchChanger::segmentSeconds (int steps)
{
    // 200 ms takes away half, then 100 ms half of the rest, then 50 ms. Each only counts with those before it.
    if ((steps & 32) == 0) return memorySeconds;
    if ((steps & 16) == 0) return 0.2;
    return (steps & 8) == 0 ? 0.1 : 0.05;
}

//==============================================================================
void PitchChanger::Memory::prepare (int samples)
{
    size = juce::nextPowerOfTwo (samples);
    for (auto& side : data)
        side.assign ((size_t) (2 * size), 0.0f);
    at = 0;
}

void PitchChanger::Memory::push (Pair x)
{
    at = (at + 1) & (size - 1);
    for (size_t s = 0; s < sides; ++s)
        data[s][(size_t) at] = data[s][(size_t) (at + size)] = x[s];
}

void PitchChanger::prepare (double sampleRate)
{
    rate = sampleRate;
    memory.prepare ((int) samplesOf (2.0 * memorySeconds + 0.05) + 2 * taps);
    reduction = juce::jmax (1, juce::roundToInt (rate / 12000.0));
    coarseSize = juce::nextPowerOfTwo ((int) (rate / reduction * (memorySeconds + 0.05)));
    coarse.assign ((size_t) (2 * coarseSize), 0.0f);
    fadeStep = 1.0 / samplesOf (switchSeconds);

    ratio.reset (rate, 0.050);
    for (auto* value : { &gain, &mainLevel, &delayLevel, &low, &high })
        value->reset (rate, 0.030);

    makeKernels();
    designFilters();
}

void PitchChanger::reset (const Settings& s)
{
    for (auto& side : memory.data)
        std::fill (side.begin(), side.end(), 0.0f);
    std::fill (coarse.begin(), coarse.end(), 0.0f);
    designFilters();
    lowState = lowCut = highCut1 = highCut2 = {};
    returned = {};
    coarseSum = level = 0.0;
    phase = 0;
    dice.seed (949);

    now = s;
    reader = before = readerFor (s);
    fade = delayFade = 1.0;
    delayLength = delayBefore = juce::roundToInt (samplesOf (stepSeconds * s.delaySteps));
    round = s.repeat ? 1.0 : 0.0;

    ratio.setCurrentAndTargetValue (ratioOf (s.function, s.manual));
    gain.setCurrentAndTargetValue (dsp::circuit::audioTaper (s.input) / dsp::circuit::audioTaper (0.5));
    mainLevel.setCurrentAndTargetValue (s.mainFeedback);
    delayLevel.setCurrentAndTargetValue (s.delayFeedback);
    low.setCurrentAndTargetValue (s.low);
    high.setCurrentAndTargetValue (s.high);
    shownRatio = ratio.getCurrentValue();
}

//==============================================================================
PitchChanger::Reader PitchChanger::readerFor (const Settings& s) const
{
    Reader r;
    r.function = s.function;
    r.soft = s.soft && s.function != delay;
    r.deglitch = s.deglitch && ! s.soft && (s.function == normal || s.function == sharp || s.function == flat);

    if (s.function == delay)
    {
        r.offset = juce::roundToInt (samplesOf (stepSeconds * s.mainSteps));
        return r;
    }

    const auto usesAll = s.function == extended || s.function == reverse;
    r.offset = nearest + (usesAll ? 0.0 : samplesOf (stepSeconds * (s.mainSteps & 56)));
    r.span = samplesOf (usesAll ? segmentSeconds (s.mainSteps) : s.function == flange ? flangeSeconds : spanSeconds);
    r.turn = r.span;

    if (s.function == normal || s.function == extended || s.function == sharp || s.function == flat)
        r.at = ratioOf (s.function, s.manual) > 1.0 ? r.span : 0.0;

    return r;
}

/** Of the places that a reader can jump to, the one where the sound looks most like here. In samples. */
double PitchChanger::bestJump (double from, double shortest, double longest, bool closer) const
{
    const auto length = (int) (comparedSeconds * rate / reduction) / 8 * 8;
    const auto first = juce::jmax (1, (int) std::ceil (shortest / reduction)), last = (int) (longest / reduction);
    const auto here = juce::jmax (0, (int) (from / reduction));

    if (last < first + 2)
        return longest;

    // From here into the past.
    const auto* mine = coarse.data() + coarseAt + coarseSize - (here + length - 1);
    const auto product = [length] (const float* a, const float* b)
    {
        std::array<float, 8> sums {};
        for (int i = 0; i < length; i += 8)
            for (int k = 0; k < 8; ++k)
                sums[(size_t) k] += a[i + k] * b[i + k];
        return sums[0] + sums[1] + sums[2] + sums[3] + sums[4] + sums[5] + sums[6] + sums[7];
    };

    const auto power = product (mine, mine);
    const auto scoreOf = [&] (int distance)
    {
        const auto* there = closer ? mine + distance : mine - distance;
        const auto both = power + product (there, there);
        return both < 1.0e-9f * (float) length ? 1.0f : 2.0f * product (mine, there) / both;
    };

    auto best = last;
    auto highest = scoreOf (last);

    // The farther it jumps, the longer until the next one. So a nearer place has to be better, not only as good.
    for (int distance = last - 1; distance >= first; --distance)
        if (const auto score = scoreOf (distance); score > highest + 0.004f)
        {
            highest = score;
            best = distance;
        }

    if (best <= first || best >= last)
        return (double) best * reduction;

    const double a = scoreOf (best - 1), b = scoreOf (best), c = scoreOf (best + 1), bend = a - 2.0 * b + c;
    return ((double) best + (bend < -1.0e-9 ? juce::jlimit (-0.5, 0.5, 0.5 * (a - c) / bend) : 0.0)) * reduction;
}

/** A reader at the end of its span goes on at the other end. */
void PitchChanger::jump (Reader& r, double fadeSamples)
{
    const auto speed = ratio.getCurrentValue();
    const auto up = speed > 1.0 && r.function != reverse;
    const auto room = up ? (speed - 1.0) * fadeSamples : 0.0;         // while it fades it goes on, and must not overtake the writer
    auto distance = r.span;

    if (r.deglitch)
    {
        const auto shortest = juce::jmax (samplesOf (shortestJump), 1.5 * room);
        distance = bestJump (r.offset - nearest + r.at, shortest, up ? r.span : juce::jmin (r.span, r.at), ! up);
    }

    r.other = r.at;
    r.at += up ? distance : -distance;
    r.blend = 0.0;
}

/** One sample further, and what it reads there. */
PitchChanger::Pair PitchChanger::advance (Reader& r)
{
    if (r.function == delay)
    {
        const auto ago = (int) r.offset;
        return { *memory.ago (0, ago), *memory.ago (1, ago) };
    }

    const auto speed = ratio.getCurrentValue();
    const auto swings = r.function == random || r.function == flange;
    const auto slope = swings ? r.direction * (speed - 1.0) : r.function == reverse ? 1.0 + speed : 1.0 - speed;
    r.at += slope;

    if (swings)
    {
        // To and fro. RANDOM turns somewhere else each time.
        const auto up = r.direction > 0.0;
        if (up ? r.at >= r.turn : r.at <= r.turn)
        {
            r.at = r.turn;
            r.direction = -r.direction;
            r.turn = up ? 0.0 : r.span;

            if (r.function == random)
            {
                const auto share = std::uniform_real_distribution<double> (0.1, 1.0) (dice);
                r.turn = up ? r.at * (1.0 - share) : r.at + (r.span - r.at) * share;
            }
        }
    }

    const auto readAt = [&] (double at) { return read (r.offset + juce::jmax (0.0, at)); };

    if (r.soft)
    {
        // Two readers, half a span apart. Each is silent when it jumps.
        while (r.at >= r.span) r.at -= r.span;
        while (r.at < 0.0)     r.at += r.span;

        const auto second = r.at + (r.at < 0.5 * r.span ? 0.5 : -0.5) * r.span;
        const auto share = (float) (1.0 - std::abs (2.0 * r.at / r.span - 1.0));
        const auto a = readAt (r.at), b = readAt (second);
        const auto direct = r.function == flange ? readAt (0.0) : Pair {};
        const auto scale = r.function == flange ? 0.5f : 1.0f;
        return { scale * (share * a[0] + (1.0f - share) * b[0] + direct[0]), scale * (share * a[1] + (1.0f - share) * b[1] + direct[1]) };
    }

    if (r.function == flange)
    {
        const auto a = readAt (r.at), b = readAt (0.0);
        return { 0.5f * (a[0] + b[0]), 0.5f * (a[1] + b[1]) };
    }

    const auto fadeSamples = samplesOf (r.deglitch ? alikeSeconds : hardSeconds);

    if (r.blend < 1.0)
    {
        r.other += slope;
        r.blend = juce::jmin (1.0, r.blend + 1.0 / fadeSamples);
    }

    if (r.blend >= 1.0 && r.function != random)
    {
        const auto up = speed > 1.0 && r.function != reverse;
        if (up ? r.at <= (speed - 1.0) * fadeSamples : r.at >= r.span)
            jump (r, fadeSamples);
    }

    const auto a = readAt (r.at);
    if (r.blend >= 1.0)
        return a;

    const auto b = readAt (r.other);
    const auto share = (float) (0.5 - 0.5 * std::cos (pi * r.blend));
    return { b[0] + share * (a[0] - b[0]), b[1] + share * (a[1] - b[1]) };
}

PitchChanger::Pair PitchChanger::read (double samplesAgo) const
{
    const auto whole = (int) std::ceil (samplesAgo);
    const auto position = (float) (whole - samplesAgo) * (float) phases;
    const auto p = juce::jmin ((int) position, phases - 1);
    const auto between = position - (float) p;
    const auto& set = kernels[(size_t) kernel];
    const auto &a = set[(size_t) p], &b = set[(size_t) p + 1];
    std::array<float, taps> weights;

    for (size_t t = 0; t < taps; ++t)
        weights[t] = a[t] + between * (b[t] - a[t]);

    Pair result;
    for (int side = 0; side < sides; ++side)
    {
        const auto* x = memory.ago (side, whole) - (taps / 2 - 1);
        std::array<float, 8> sums {};

        for (size_t t = 0; t < taps; t += 8)
            for (size_t k = 0; k < 8; ++k)
                sums[k] += x[t + k] * weights[t + k];

        result[(size_t) side] = sums[0] + sums[1] + sums[2] + sums[3] + sums[4] + sums[5] + sums[6] + sums[7];
    }
    return result;
}

//==============================================================================
double PitchChanger::run (Second& f, int side, double x)
{
    const auto s = (size_t) side;
    const auto y = f.b0 * x + f.z1[s];
    f.z1[s] = f.b1 * x - f.a1 * y + f.z2[s];
    f.z2[s] = f.b2 * x - f.a2 * y;
    return y;
}

void PitchChanger::designFilters()
{
    // A sixth-order Butterworth, 1 dB down at 15 kHz.
    const auto corner = std::tan (pi * juce::jmin (16800.0, 0.42 * rate) / rate);

    for (size_t i = 0; i < band.size(); ++i)
    {
        const auto k = 2.0 * std::sin (pi * (2.0 * (double) i + 1.0) / 12.0), norm = 1.0 / (1.0 + k * corner + corner * corner);
        band[i] = { .b0 = corner * corner * norm, .b1 = 2.0 * corner * corner * norm, .b2 = corner * corner * norm,
                    .a1 = 2.0 * (corner * corner - 1.0) * norm, .a2 = (1.0 - k * corner + corner * corner) * norm };
    }

    const auto w = std::tan (pi * 10.0 / rate), norm = 1.0 / (1.0 + juce::MathConstants<double>::sqrt2 * w + w * w);
    blocker = { .b0 = norm, .b1 = -2.0 * norm, .b2 = norm, .a1 = 2.0 * (w * w - 1.0) * norm, .a2 = (1.0 - juce::MathConstants<double>::sqrt2 * w + w * w) * norm };

    // The highs turned up: 4 dB more from 3 kHz on, and nothing below 1.3 kHz.
    const auto v = std::tan (pi * 1950.0 / rate), g = std::pow (10.0, 4.0 / 20.0), k = 1.0 / 0.9, root = std::sqrt (g), scale = 1.0 / (1.0 + k * v + v * v);
    boost = { .b0 = (g + root * k * v + v * v) * scale, .b1 = 2.0 * (v * v - g) * scale, .b2 = (g - root * k * v + v * v) * scale,
                 .a1 = 2.0 * (v * v - 1.0) * scale, .a2 = (1.0 - k * v + v * v) * scale };

    lowCoefficient = 1.0 - std::exp (-2.0 * pi * 25.0 / rate);
    lowCutCoefficient = 1.0 - std::exp (-2.0 * pi * 400.0 / rate);
    highCutCoefficient = 1.0 - std::exp (-2.0 * pi * 6500.0 / rate);
}

/** LOW and HIGH in the feedback, fitted to the curves in the manual. */
PitchChanger::Pair PitchChanger::equalise (Pair in)
{
    const auto lowTurn = 2.0 * low.getCurrentValue() - 1.0, highTurn = 2.0 * high.getCurrentValue() - 1.0;
    Pair out;

    for (int side = 0; side < sides; ++side)
    {
        const auto s = (size_t) side;
        auto x = run (blocker, side, in[s]);

        // Up: a bass that rises by 6 dB for each octave below 240 Hz. Down: one that falls below 400 Hz.
        lowState[s] += lowCoefficient * (x - lowState[s]);
        lowCut[s] += lowCutCoefficient * (x - lowCut[s]);
        x += lowTurn >= 0.0 ? lowTurn * 9.6 * lowState[s] : lowTurn * lowCut[s];

        highCut1[s] += highCutCoefficient * (x - highCut1[s]);
        highCut2[s] += highCutCoefficient * (highCut1[s] - highCut2[s]);
        const auto lifted = run (boost, side, x);
        x += highTurn >= 0.0 ? highTurn * (lifted - x) : -highTurn * (highCut2[s] - x);

        out[s] = (float) x;
    }
    return out;
}

void PitchChanger::makeKernels()
{
    // Going up, what would pass half of the sample rate has to go.
    for (int up = 0; up <= octave; ++up)
    {
        const auto cutoff = 0.92 / std::exp2 (up / 12.0);

        for (int p = 0; p <= phases; ++p)
        {
            auto& set = kernels[(size_t) up][(size_t) p];
            std::array<double, taps> exact;
            auto sum = 0.0;

            for (int t = 0; t < taps; ++t)
            {
                const auto x = t - (taps / 2 - 1) - (double) p / phases, place = x / (taps / 2);
                const auto sinc = std::abs (x) < 1.0e-9 ? cutoff : std::sin (pi * cutoff * x) / (pi * x);
                const auto window = std::abs (place) >= 1.0 ? 0.0 : 0.42 + 0.5 * std::cos (pi * place) + 0.08 * std::cos (2.0 * pi * place);
                exact[(size_t) t] = sinc * window;
                sum += exact[(size_t) t];
            }

            for (size_t t = 0; t < taps; ++t)
                set[t] = (float) (exact[t] / sum);
        }
    }
}

//==============================================================================
void PitchChanger::process (const float* const* input, float* const* main, float* const* delayed, int count, const Settings& s)
{
    gain.setTargetValue (dsp::circuit::audioTaper (s.input) / dsp::circuit::audioTaper (0.5));
    mainLevel.setTargetValue (s.mainFeedback);
    delayLevel.setTargetValue (s.delayFeedback);
    low.setTargetValue (s.low);
    high.setTargetValue (s.high);

    const auto wantedDelay = juce::roundToInt (samplesOf (stepSeconds * s.delaySteps));
    const auto longest = juce::roundToInt (samplesOf (memorySeconds));
    const auto switched = s.function != now.function || s.soft != now.soft || s.deglitch != now.deglitch || s.mainSteps != now.mainSteps;

    // Another function begins with its own speed. It does not glide there.
    if (switched && fade >= 1.0)
    {
        before = reader;
        reader = readerFor (s);
        fade = 0.0;
        if (s.function != now.function)
            ratio.setCurrentAndTargetValue (ratioOf (s.function, s.manual));
        now = s;
    }

    ratio.setTargetValue (ratioOf (now.function, s.manual));

    for (int i = 0; i < count; ++i)
    {
        const auto loud = gain.getNextValue();
        const auto fromMain = mainLevel.getNextValue(), fromDelay = delayLevel.getNextValue();
        low.getNextValue();
        high.getNextValue();
        const auto speed = ratio.getNextValue();
        kernel = juce::jlimit (0, (int) octave, (int) std::ceil (12.0 * std::log2 (speed) - 0.001));
        round = s.repeat ? juce::jmin (1.0, round + fadeStep) : juce::jmax (0.0, round - fadeStep);

        const auto back = equalise (returned);
        Pair word;

        for (int side = 0; side < sides; ++side)
        {
            const auto n = (size_t) side;
            auto x = loud * input[side][i];
            level = juce::jmax (level, std::abs (x));
            x += back[n];

            for (auto& filter : band)
                x = run (filter, side, x);

            word[n] = (float) (converted (x + 1.0e-18) * (1.0 - round)) + (float) round * *memory.ago (side, longest - 1);
        }

        memory.push (word);
        coarseSum += word[0] + 0.7f * word[1];

        if (++phase >= reduction)
        {
            coarseAt = (coarseAt + 1) & (coarseSize - 1);
            coarse[(size_t) coarseAt] = coarse[(size_t) (coarseAt + coarseSize)] = (float) (coarseSum / reduction);
            coarseSum = 0.0;
            phase = 0;
        }

        auto out = advance (reader);
        if (fade < 1.0)
        {
            fade = juce::jmin (1.0, fade + fadeStep);
            const auto old = advance (before);
            for (size_t n = 0; n < sides; ++n)
                out[n] = old[n] + (float) fade * (out[n] - old[n]);
        }

        if (delayFade >= 1.0 && wantedDelay != delayLength)
        {
            delayBefore = std::exchange (delayLength, wantedDelay);
            delayFade = 0.0;
        }
        delayFade = juce::jmin (1.0, delayFade + fadeStep);

        for (int side = 0; side < sides; ++side)
        {
            const auto n = (size_t) side;
            const auto old = *memory.ago (side, delayBefore), only = old + (float) delayFade * (*memory.ago (side, delayLength) - old);
            main[side][i] = out[n];
            delayed[side][i] = only;
            returned[n] = (float) (fromMain * out[n] + fromDelay * only);
        }
    }

    const auto swings = now.function == random || now.function == flange;
    shownRatio = swings ? 1.0 + reader.direction * (1.0 - ratio.getCurrentValue()) : ratio.getCurrentValue();
}
}
