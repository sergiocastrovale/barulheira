#include "Reverb.h"

namespace barulheira
{
namespace
{
constexpr auto twoPi = juce::MathConstants<float>::twoPi;

// Delays in milliseconds. No two share a simple ratio.
constexpr std::array<float, 8> plateLines { 31.7f, 37.1f, 41.3f, 43.9f, 47.7f, 53.3f, 59.9f, 61.7f };
constexpr std::array<float, 8> roomLines  { 41.9f, 47.3f, 53.9f, 59.3f, 67.1f, 73.7f, 79.3f, 88.7f };
constexpr std::array<float, 8> lineSmear  { 4.3f, 5.9f, 6.7f, 7.9f, 8.9f, 9.7f, 10.7f, 11.9f };
constexpr std::array<std::array<float, 4>, 2> inputSmear { { { 4.77f, 3.60f, 12.73f, 9.31f }, { 4.97f, 3.41f, 12.11f, 9.89f } } };
constexpr std::array<std::array<float, 5>, 2> earlyTimes { { { 9.1f, 14.3f, 21.9f, 31.7f, 42.3f }, { 11.3f, 17.1f, 24.7f, 35.9f, 47.9f } } };
constexpr std::array<float, 5> earlyGains { 0.55f, -0.45f, 0.38f, 0.30f, -0.24f };
constexpr std::array<float, 4> springTimes { 33.3f, 41.1f, 35.9f, 44.3f };       // one way through each spring
constexpr std::array<std::array<float, 3>, 2> brillianceSmear { { { 1.7f, 2.9f, 4.3f }, { 1.9f, 3.1f, 4.7f } } };

constexpr float springSlope = 0.62f;            // of the allpass filters: how far apart lows and highs arrive
constexpr float largestRoom = 1.6f, smallestRoom = 0.4f;

/** Gain for one trip of that many seconds, so that the level falls by 60 dB in "decay" seconds. */
float gainFor (float seconds, float decay)      { return std::pow (10.0f, -3.0f * seconds / decay); }

/** Coefficient of a one-pole lowpass. */
float pole (float hertz, double rate)           { return 1.0f - std::exp (-twoPi * juce::jmin (hertz, 0.45f * (float) rate) / (float) rate); }

/** Loud but not beyond 1.5, for the pitch shifted signal that goes round and round. */
float tame (float x)                            { return x / std::sqrt (1.0f + x * x * (1.0f / (1.5f * 1.5f))); }
}

//==============================================================================
void Reverb::PitchShifter::prepare (double sampleRate)
{
    for (auto& side : memory)
        side.prepare ((int) (0.1 * sampleRate) + 8);
}

void Reverb::PitchShifter::reset()
{
    for (auto& side : memory)
        side.reset();

    smooth = bass = {};
    position = 0.0f;
}

void Reverb::PitchShifter::setRatio (float newRatio, double sampleRate)
{
    ratio = newRatio;
    window = (float) (0.09 * sampleRate);
    pole = barulheira::pole (juce::jmin (5000.0f, 0.4f * (float) sampleRate / juce::jmax (1.0f, ratio)), sampleRate);
    lowPole = barulheira::pole (120.0f, sampleRate);
}

Reverb::Frame Reverb::PitchShifter::process (Frame in)
{
    position += std::abs (ratio - 1.0f) / window;
    position -= std::floor (position);

    const auto other = position < 0.5f ? position + 0.5f : position - 0.5f;
    const auto age = [this] (float p) { return 2.0f + window * (ratio > 1.0f ? 1.0f - p : p); };
    const auto open = 1.0f - std::abs (2.0f * position - 1.0f);
    const auto weight = open * open * (3.0f - 2.0f * open);

    for (size_t side = 0; side < 2; ++side)
    {
        // An octave above nothing is still nothing: very low notes would go round for ever.
        for (auto& s : bass[side])
        {
            s += lowPole * (in[side] - s);
            in[side] -= s;
        }

        for (auto& s : smooth[side])
            in[side] = s += pole * (in[side] - s);

        memory[side].push (in[side]);
        in[side] = weight * memory[side].read (age (position)) + (1.0f - weight) * memory[side].read (age (other));
    }

    return in;
}

//==============================================================================
void Reverb::prepare (double sampleRate)
{
    rate = sampleRate;
    smoothing = 1.0f - std::exp ((float) (-interval / (0.05 * rate)));
    fadeStep = (float) (1.0 / (0.01 * rate));
    const auto samples = [this] (float milliseconds) { return (int) (milliseconds * 0.001 * rate); };

    for (size_t side = 0; side < 2; ++side)
    {
        preDelay[side].prepare (samples (1000.0f * longestPreDelay) + 8);
        reflections[side].prepare (samples (largestRoom * 48.0f) + 8);
        brillianceTrip[side].prepare (samples (50.0f));

        for (size_t i = 0; i < 4; ++i)
        {
            inputDiffusers[side][i].samples = samples (inputSmear[side][i]);
            inputDiffusers[side][i].ring.prepare (samples (inputSmear[side][i]));
        }

        for (size_t i = 0; i < 3; ++i)
        {
            brillianceDiffusers[side][i].samples = samples (brillianceSmear[side][i]);
            brillianceDiffusers[side][i].ring.prepare (samples (brillianceSmear[side][i]));
        }
    }

    for (size_t i = 0; i < lines; ++i)
    {
        lineDiffusers[i].samples = samples (lineSmear[i]);
        lineDiffusers[i].ring.prepare (samples (lineSmear[i]));
        delays[i].prepare (samples (1000.0f * longestLine));
    }

    // The springs only carry what is below about 4 kHz, which is what happens in steel too. At this fraction of
    // the sample rate a short row of filters does the work of a long one.
    ratio = juce::jmax (1, juce::roundToInt (rate / 9600.0));
    const auto slowRate = rate / ratio;

    for (size_t i = 0; i < 4; ++i)
    {
        firstTrip[i].prepare ((int) (0.06 * slowRate));
        trip[i].prepare ((int) (0.12 * slowRate));
    }

    const auto lowpass = juce::dsp::FilterDesign<float>::designIIRLowpassHighOrderButterworthMethod ((float) (0.42 * slowRate), rate, 8);
    const auto highpass = juce::dsp::IIR::Coefficients<float>::makeHighPass (rate, juce::jmin (4500.0f, (float) (0.4 * rate)));

    for (size_t side = 0; side < 2; ++side)
    {
        brilliance[side].coefficients = highpass;

        for (size_t i = 0; i < 4; ++i)
            down[side][i].coefficients = up[side][i].coefficients = lowpass[(int) i];
    }

    shifter.prepare (rate);
}

void Reverb::clear()
{
    for (size_t side = 0; side < 2; ++side)
    {
        reflections[side].reset();
        brillianceTrip[side].reset();
        brilliance[side].reset();

        for (auto& d : inputDiffusers[side])        d.ring.reset();
        for (auto& d : brillianceDiffusers[side])   d.ring.reset();
        for (auto& f : down[side])                  f.reset();
        for (auto& f : up[side])                    f.reset();
    }

    for (auto& d : lineDiffusers)   d.ring.reset();
    for (auto& d : delays)          d.reset();
    for (auto& d : firstTrip)       d.reset();
    for (auto& d : trip)            d.reset();

    wayIn.reset();
    roundTrip.reset();
    shifter.reset();
    lowState = highState = {};
    inputLowState = inputHighState = brillianceState = shifted = {};
    springLowState = springHighState = {};
    phase = 0;
    active = target.verb;
    shifter.setRatio (active == plate ? 2.0f : active == room ? 3.0f : 0.5f, rate);
}

void Reverb::reset (const Settings& s)
{
    target = now = s;
    clear();

    for (auto& side : preDelay)
        side.reset();

    for (size_t i = 0; i < lines; ++i)
        wobble[i] = (float) i / (float) lines;

    // Arrive at the lengths at once instead of sliding there.
    preDelaySamples = -1.0f;
    fade = entry = 1.0f;
    tremolo = 0.0f;
    untilUpdate = 0;
}

//==============================================================================
void Reverb::update()
{
    const auto follow = [this] (float& value, float wanted) { value += smoothing * (wanted - value); };
    follow (now.decay, target.decay);
    follow (now.preDelay, target.preDelay);
    follow (now.low, target.low);
    follow (now.high, target.high);
    follow (now.shimmer, target.shimmer);

    const auto jump = preDelaySamples < 0.0f;
    const auto wanted = juce::jmax (1.0f, preDelaySeconds (now.preDelay) * (float) rate);
    if (jump)
        preDelaySamples = wanted;
    preDelayStep = (wanted - preDelaySamples) / (float) interval;

    inputLowPole = pole (20.0f * std::pow (10.0f, 1.0f - now.low), rate);
    inputHighPole = pole (3000.0f * std::pow (6.0f, now.high), rate);

    const auto seconds = decaySeconds (active, now.decay);

    if (active == spring)
        updateSprings (seconds);
    else
        updateTank (seconds);

    if (jump)
    {
        for (size_t i = 0; i < lines; ++i)
            length[i] += std::exchange (lengthStep[i], 0.0f) * (float) interval;

        for (size_t i = 0; i < 4; ++i)
            tripLength[i] += std::exchange (tripStep[i], 0.0f) * (float) interval / (float) ratio;
    }
}

/** Reading between two samples costs a little treble each time, so a delay that stands still ends on a whole one. */
float Reverb::settle (float samples) const              { return target.mod == off ? std::round (samples) : samples; }

void Reverb::updateTank (float seconds)
{
    const auto isPlate = active == plate;
    const auto size = isPlate ? 1.0f : smallestRoom + (largestRoom - smallestRoom) * now.decay;
    const auto depth = target.mod == deep ? 0.45f : target.mod == light ? 0.14f : 0.0f;       // milliseconds
    const auto speed = target.mod == deep ? 0.85f : 0.55f;                                    // Hz

    // Damped frequencies die sooner, by the same factor whatever the decay.
    const auto highSeconds = seconds * (0.06f + 0.94f * now.high * std::sqrt (now.high));
    const auto lowSeconds = seconds * (0.08f + 0.92f * now.low * std::sqrt (now.low));
    highPole = pole (900.0f * std::pow (10.0f, now.high), rate);
    lowPole = pole (250.0f, rate);

    auto meanGain = 0.0f;

    for (size_t i = 0; i < lines; ++i)
    {
        wobble[i] += speed * (1.0f + 0.13f * (float) i) * (float) (interval / rate);
        wobble[i] -= std::floor (wobble[i]);

        const auto milliseconds = (isPlate ? plateLines : roomLines)[i] * size + depth * std::sin (twoPi * wobble[i]);
        lengthStep[i] = (settle (milliseconds * 0.001f * (float) rate) - length[i]) / (float) interval;

        const auto roundTripSeconds = 0.001f * (milliseconds + lineSmear[i]);
        gain[i] = gainFor (roundTripSeconds, seconds);
        highGain[i] = gainFor (roundTripSeconds, highSeconds) / gain[i];
        lowGain[i] = gainFor (roundTripSeconds, lowSeconds) / gain[i];
        meanGain += gain[i] / (float) lines;
    }

    // What a steady signal builds up to in the tank.
    const auto buildUp = 1.0f / std::sqrt (1.0f - meanGain * meanGain);
    injection = (isPlate ? 2.1f : 1.3f) / std::pow (buildUp, 0.75f);        // longer decays are louder, but not by as much as they would be
    shimmerGain = 0.95f * now.shimmer / buildUp;        // each octave stays below the one that made it
    tremoloDepth = 0.0f;
}

void Reverb::updateSprings (float seconds)
{
    const auto slowRate = (float) (rate / ratio);
    const auto depth = target.mod == deep ? 0.55f : target.mod == light ? 0.18f : 0.0f;
    const auto speed = target.mod == deep ? 0.9f : 0.6f;
    constexpr auto delayPerFilter = (1.0f - springSlope) / (1.0f + springSlope);        // samples, for low notes
    auto meanGain = 0.0f;

    for (size_t i = 0; i < 4; ++i)
    {
        wobble[i] += speed * (1.0f + 0.17f * (float) i) * (float) (interval / rate);
        wobble[i] -= std::floor (wobble[i]);

        const auto there = springTimes[i] + depth * std::sin (twoPi * wobble[i]);
        const auto wanted = settle (0.002f * there * slowRate - 100.0f * delayPerFilter);
        tripStep[i] = (wanted - tripLength[i]) * (float) ratio / (float) interval;
        tripGain[i] = gainFor (0.002f * there, seconds);
        meanGain += 0.25f * tripGain[i];
    }

    springLowPole = pole (20.0f * std::pow (20.0f, 1.0f - now.low), slowRate);
    springHighPole = 0.35f + 0.65f * now.high;                       // from 650 Hz to no loss at all
    brilliancePole = pole (4000.0f * std::pow (4.0f, now.high), rate);
    brillianceGain = gainFor (0.040f, seconds * (0.05f + 0.35f * now.high));

    const auto buildUp = 1.0f / std::sqrt (1.0f - meanGain * meanGain);
    injection = 1.1f / std::pow (buildUp, 0.75f);
    shimmerGain = 0.95f * juce::jmin (1.0f, 2.0f * now.shimmer) / buildUp;
    tremoloDepth = 0.9f;
    tremoloStep = (4.0f + 8.0f * juce::jmax (0.0f, 2.0f * now.shimmer - 1.0f)) / (float) rate;
}

//==============================================================================
Reverb::Frame Reverb::tank (Frame in)
{
    Frame out {};

    for (size_t side = 0; side < 2; ++side)
    {
        if (active == room)
        {
            const auto size = 0.001f * (float) rate * (smallestRoom + (largestRoom - smallestRoom) * now.decay);
            reflections[side].push (in[side]);
            for (size_t i = 0; i < earlyTimes[side].size(); ++i)
                out[side] += earlyGains[i] * reflections[side].read (earlyTimes[side][i] * size);
        }

        for (size_t i = 0; i < 4; ++i)
            in[side] = inputDiffusers[side][i].process (in[side], i < 2 ? 0.75f : 0.625f);

        if (active == plate)
            out[side] = 0.5f * in[side];                // a steel plate answers at once
    }

    Lines x;

    for (size_t i = 0; i < lines; ++i)
    {
        length[i] += lengthStep[i];
        const auto delayed = lineDiffusers[i].process (delays[i].read (length[i]), 0.5f);
        lowState[i] += lowPole * (delayed - lowState[i]);
        const auto thinner = delayed + (lowGain[i] - 1.0f) * lowState[i];
        highState[i] += highPole * (thinner - highState[i]);
        x[i] = gain[i] * (highGain[i] * thinner + (1.0f - highGain[i]) * highState[i]);
        out[i & 1] += (i & 2) != 0 ? -0.5f * x[i] : 0.5f * x[i];
    }

    // Every line feeds all others equally.
    for (size_t step = 1; step < lines; step *= 2)
        for (size_t i = 0; i < lines; ++i)
            if ((i & step) == 0)
            {
                const auto a = x[i], b = x[i + step];
                x[i] = a + b;
                x[i + step] = a - b;
            }

    for (size_t i = 0; i < lines; ++i)
        delays[i].push (0.35355339f * x[i] + 0.5f * in[i & 1]);

    return out;
}

Reverb::Frame Reverb::coils (Frame in)
{
    std::array<float, 4> x { in[0], in[0], in[1], in[1] }, back;
    wayIn.process (x, springSlope);
    const auto slow = 0.001f * (float) (rate / ratio);

    for (size_t i = 0; i < 4; ++i)
    {
        firstTrip[i].push (x[i]);
        tripLength[i] += tripStep[i];

        auto& low = springLowState[i];
        auto& high = springHighState[i];
        high += springHighPole * (trip[i].read (tripLength[i]) - high);
        low += springLowPole * (high - low);
        back[i] = -tripGain[i] * (high - low);
    }

    // The two springs of a tank hang on the same plates and pass some of their movement on.
    for (size_t i = 0; i < 4; i += 2)
    {
        const auto a = back[i], b = back[i + 1];
        back[i] = 0.9f * a + 0.43589f * b;
        back[i + 1] = 0.9f * b - 0.43589f * a;
    }

    for (size_t i = 0; i < 4; ++i)
        x[i] = firstTrip[i].read (springTimes[i] * slow - 50.0f * (1.0f - springSlope) / (1.0f + springSlope)) + back[i];

    const Frame out { 0.6f * (x[0] + x[1]) + 0.2f * (x[2] - x[3]), 0.6f * (x[2] + x[3]) + 0.2f * (x[0] - x[1]) };
    roundTrip.process (x, springSlope);

    for (size_t i = 0; i < 4; ++i)
        trip[i].push (x[i]);

    return out;
}

Reverb::Frame Reverb::springs (Frame in)
{
    Frame out, slow;

    for (size_t side = 0; side < 2; ++side)
    {
        // Above the reach of the springs only a short, dense shimmer of steel is left.
        auto high = brilliance[side].processSample (in[side]);
        for (auto& d : brillianceDiffusers[side])
            high = d.process (high, 0.6f);

        const auto arrived = brillianceTrip[side].read ((float) rate * (side == 0 ? 0.0371f : 0.0397f));
        auto& state = brillianceState[side];
        state += brilliancePole * (arrived - state);
        brillianceTrip[side].push (high + brillianceGain * state);
        out[side] = 0.35f * arrived;

        slow[side] = in[side];
        for (auto& f : down[side])
            slow[side] = f.processSample (slow[side]);
    }

    const auto due = phase == 0;
    phase = phase + 1 == ratio ? 0 : phase + 1;
    slow = due ? coils (slow) : Frame {};

    for (size_t side = 0; side < 2; ++side)
    {
        auto x = slow[side] * (float) ratio;
        for (auto& f : up[side])
            x = f.processSample (x);
        out[side] += x;
    }

    return out;
}

//==============================================================================
void Reverb::process (float* left, float* right, int samples, const Settings& settings)
{
    target = settings;

    for (int n = 0; n < samples; ++n)
    {
        if (untilUpdate-- == 0)
        {
            untilUpdate = interval - 1;
            update();
        }

        // Another type starts from silence, once this one has been faded out.
        fade = juce::jlimit (0.0f, 1.0f, fade + (target.verb == active ? fadeStep : -fadeStep));
        entry = juce::jmin (1.0f, entry + fadeStep);

        if (target.verb != active && fade <= 0.0f)
        {
            clear();
            entry = 0.0f;
            const auto before = std::exchange (preDelaySamples, -1.0f);
            update();
            preDelaySamples = before;
        }

        Frame x { left[n], right[n] };
        preDelaySamples += preDelayStep;

        for (size_t side = 0; side < 2; ++side)
        {
            preDelay[side].push (x[side]);
            const auto delayed = entry * injection * preDelay[side].read (preDelaySamples);
            inputLowState[side] += inputLowPole * (delayed - inputLowState[side]);
            inputHighState[side] += inputHighPole * (delayed - inputLowState[side] - inputHighState[side]);
            x[side] = inputHighState[side] + shifted[side];
        }

        const auto wet = active == spring ? springs (x) : tank (x);

        if (now.shimmer > 0.001f)
        {
            tremolo += tremoloStep;
            tremolo -= std::floor (tremolo);
            const auto pulse = 1.0f - tremoloDepth * (0.5f + 0.5f * std::sin (twoPi * tremolo));
            const auto higher = shifter.process (wet);

            for (size_t side = 0; side < 2; ++side)
                shifted[side] = shimmerGain * pulse * tame (higher[side]);
        }
        else
        {
            shifted = {};
        }

        left[n] = fade * wet[0];
        right[n] = fade * wet[1];
    }
}
}
