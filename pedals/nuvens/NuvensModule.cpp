// The module rounds after every multiplication. Clang would join it with the addition behind it on processors like Apple Silicon.
#if defined(__clang__)
 #pragma STDC FP_CONTRACT OFF
#endif

#include "firmware/Program.h"

#include "NuvensModule.h"
#include "dsp/Netlist.h"

namespace nuvens
{
namespace
{
constexpr double pi = juce::MathConstants<double>::pi;

/** How a converter goes from one rate to the other. The data sheet of the WM8731 gives three points: nothing is lost up to 0.4535 of
    its rate, half at 0.5, and above 0.5465 there are at most -60 dB on the way in and -50 dB on the way out. */
class Filter
{
public:
    Filter (double decibels, int length) : half (length), table ((size_t) (length * steps + 2))
    {
        const auto beta = decibels > 50.0 ? 0.1102 * (decibels - 8.7) : 0.5842 * std::pow (decibels - 21.0, 0.4) + 0.07886 * (decibels - 21.0);

        for (size_t i = 0; i < table.size(); ++i)
        {
            const auto t = (double) i / steps, inside = 1.0 - juce::square (t / half);
            const auto sinc = i == 0 ? 1.0 : std::sin (pi * t) / (pi * t);
            table[i] = inside <= 0.0 ? 0.0f : (float) (sinc * bessel (beta * std::sqrt (inside)) / bessel (beta));
        }
    }

    /** So many samples of the module away from its middle. */
    double at (double samples) const
    {
        const auto place = std::abs (samples) * steps;
        const auto i = (size_t) place;
        return i + 1 >= table.size() ? 0.0 : (double) table[i] + (place - (double) i) * (double) (table[i + 1] - table[i]);
    }

    const int half;

private:
    static double bessel (double x)
    {
        auto sum = 1.0, term = 1.0;
        for (int k = 1; k < 30; ++k)
            sum += term *= juce::square (0.5 * x / k);
        return sum;
    }

    static constexpr int steps = 1024;
    std::vector<float> table;
};

const Filter& wayIn()
{
    static const Filter f (60.0, 20);
    return f;
}

const Filter& wayOut()
{
    static const Filter f (50.0, 16);
    return f;
}

// The drawing: an op amp whose gain is (3.3k + 50k) / 22k at most, then two resistors of 5.6k with the 30k of the converter beside
// them. On the way out 39k / 5.6k. The converter takes and gives 1 V RMS at most.
constexpr double full = juce::MathConstants<double>::sqrt2, intoConverter = 1.0 / (1.0 + 5.6 / 5.6 + 5.6 / 30.0), outOfConverter = 39.0 / 5.6;
constexpr double box = 4.0;             // between a guitar and the module

double gainFor (const Module::Controls& c)
{
    return (c.guitarLevel ? box : 1.0) * Module::amplification (c.gain) * intoConverter / full;
}

double lossFor (const Module::Controls& c)
{
    return full * outOfConverter / (c.guitarLevel ? box : 1.0);
}

/** Of a filter that takes away what is slower. */
double shareFor (double hz)                             { return 1.0 - std::exp (-2.0 * pi * hz / Module::moduleRate); }

/** Samples that fit. The spectral mode only keeps the latest moments. */
int memory (const Module::Controls& c)
{
    constexpr std::array<int, 4> seconds { 1, 2, 4, 8 };
    return (c.mode == Module::spectral ? 1 : seconds[(size_t) c.quality]) * (int) Module::moduleRate;
}

constexpr size_t knobs = 9;

float within (float value)                                { return juce::jlimit (0.0f, 1.0f, value); }
}

/** What the module has in its memory: the program, its sounds, and the last positions of the knobs. */
struct Module::Program
{
    clouds::GranularProcessor processor {};
    std::uint32_t dice = 0x21;                          // as after switching it on
    alignas (16) std::array<std::uint8_t, 118784> large {};
    alignas (16) std::array<std::uint8_t, 65536 - 128> small {};
    std::array<float, knobs> pots {};                   // as its own program smooths them
    std::array<int, 2> peaks {};
    int toFill = 0;                                     // samples until its memory is full, from the first note
    bool waiting = false;                               // to freeze until then
};

Module::Module()                            { program = std::make_unique<Program>(); }
Module::~Module() = default;

double Module::amplification (double knob)              { return (3.3 + 50.0 * barulheira::dsp::circuit::audioTaper (knob)) / 22.0; }

/** To the block of the program that has the sound of this moment. */
void Module::trigger()                                  { pulse = pulse < 0 ? now : pulse; }
int Module::getDelay() const                            { return delay; }
float Module::getMeter() const                          { return meter; }

double Module::semitones (double knob)            { return stmlib::Interpolate (clouds::lut_quantized_pitch, within ((float) knob), 1024.0f); }

void Module::prepare (double sampleRate, const Controls& c)
{
    ratio = sampleRate / moduleRate;
    delay = (int) std::ceil ((blockSize - 1 + wayIn().half + wayOut().half) * ratio);
    heard.assign ((size_t) juce::nextPowerOfTwo ((int) (ratio * (blockSize + 2 * wayIn().half)) + 4), {});
    made.assign ((size_t) juce::nextPowerOfTwo (2 * blockSize + 2 * wayOut().half), {});
    reset (c);
}

void Module::reset (const Controls& c)
{
    std::destroy_at (program.get());
    new (program.get()) Program();                      // on the audio thread, so in the same place
    auto& p = program->processor;
    p.Init (program->large.data(), program->large.size(), program->small.data(), program->small.size());
    std::fill (heard.begin(), heard.end(), std::array<double, 2> {});
    std::fill (made.begin(), made.end(), std::array<double, 2> {});
    restIn = restOut = {};
    now = converted = 0;
    meter = 0.0f;
    pulse = -1;
    noise = 1;
    voltage = 0.0;
    untilNext = 0;
    setControls (c);
    gain = gainFor (c);
    p.set_playback_mode ((clouds::PlaybackMode) c.mode);
    p.set_quality ((int) c.quality);
    program->pots = { (float) c.position, (float) c.size, (float) c.pitch, (float) c.density, (float) c.texture,
                      (float) c.blend, (float) c.spread, (float) c.feedback, (float) c.reverb };
    program->toFill = memory (c);
    p.Prepare();
}

void Module::setControls (const Controls& c)      { controls = c; }

void Module::run (const std::array<short, 2 * blockSize>& in, std::array<short, 2 * blockSize>& out, bool isTriggered)
{
    auto& p = program->processor;
    auto& to = *p.mutable_parameters();

    if (p.quality() != (int) controls.quality || (int) p.playback_mode() != (int) controls.mode)
    {
        // Another quality empties the memory, and so does a change to or from the spectral mode.
        if (p.quality() != (int) controls.quality || p.playback_mode() == clouds::PLAYBACK_MODE_SPECTRAL || controls.mode == spectral)
            program->toFill = memory (controls);

        p.set_playback_mode ((clouds::PlaybackMode) controls.mode);
        p.set_quality ((int) controls.quality);
    }

    // As in the module, Freeze holds at once whatever is there. Only if it was on before anything was played, it waits for that.
    const auto [quietest, loudest] = std::minmax_element (in.begin(), in.end());
    if (program->toFill < memory (controls) || *loudest - *quietest > 300)
        program->toFill = std::max (0, program->toFill - blockSize);
    if (! controls.freeze)
        program->waiting = false;
    else if (program->toFill == memory (controls))
        program->waiting = true;
    const auto frozen = controls.freeze && ! (program->waiting && program->toFill > 0);

    // Like the random output of another module: it jumps 20 times per second.
    if (--untilNext < 0)
    {
        untilNext = 49;
        noise = noise * 1664525u + 1013904223u;
        voltage = noise / 2147483648.0 - 1.0;
    }

    const auto position = juce::jlimit (0.0, 1.0, controls.position + controls.wander * voltage);
    const std::array<double, knobs> turned { position, controls.size, controls.pitch, controls.density, controls.texture,
                                           controls.blend, controls.spread, controls.feedback, controls.reverb };
    constexpr std::array<float, knobs> speeds { 0.05f, 0.01f, 0.01f, 0.01f, 0.01f, 0.05f, 0.05f, 0.05f, 0.05f };
    auto& pots = program->pots;
    for (size_t i = 0; i < knobs; ++i)
        pots[i] += speeds[i] * ((float) turned[i] - pots[i]);

    to.position = pots[0];
    to.size = within (pots[1]);
    to.pitch = (float) semitones (pots[2]);
    to.density = within (pots[3]);
    to.texture = within (pots[4]);
    to.dry_wet = within (pots[5] * 1.05f - 0.025f);
    to.stereo_spread = within (pots[6]);
    to.feedback = within (pots[7]);
    to.reverb = within (pots[8]);
    to.freeze = frozen;
    to.trigger = to.gate = isTriggered;

    // Every module on the board has dice of its own.
    stmlib::Random::Seed (program->dice);
    static_assert (sizeof (clouds::ShortFrame) == 2 * sizeof (short));
    std::array<clouds::ShortFrame, blockSize> from, result;
    std::memcpy (from.data(), in.data(), sizeof (from));
    p.Process (from.data(), result.data(), blockSize);
    p.Prepare();
    std::memcpy (out.data(), result.data(), sizeof (result));
    program->dice = stmlib::Random::state();

    // The meter of its four lamps.
    for (int i = 0; i < blockSize; ++i)
        for (size_t side = 0; side < 2; ++side)
        {
            auto& peak = program->peaks[side];
            const auto difference = std::abs ((int) (frozen ? out : in)[(size_t) (2 * i) + side]) - peak;
            peak += difference * (difference > 0 ? 32768 * 100 / 32000 : 32768 * 4 / 32000) >> 15;
        }

    meter = (float) juce::jlimit (0, 32767, (int) clouds::lut_db[std::max (program->peaks[0], program->peaks[1]) >> 7]) / 32767.0f;
}

void Module::convertBlock()
{
    const auto& filter = wayIn();
    const auto goal = gainFor (controls), loss = lossFor (controls);
    const auto mask = (long long) heard.size() - 1;
    std::array<short, 2 * blockSize> in, out;

    for (int k = 0; k < blockSize; ++k)
    {
        const auto when = (double) (converted + k) * ratio;
        std::array<double, 2> sum {};

        for (auto n = (long long) std::ceil (when - filter.half * ratio); (double) n <= when + filter.half * ratio; ++n)
        {
            const auto share = filter.at (((double) n - when) / ratio);
            const auto& volts = heard[(size_t) (n & mask)];
            sum[0] += share * volts[0];
            sum[1] += share * volts[1];
        }

        gain += 0.002 * (goal - gain);

        for (size_t side = 0; side < 2; ++side)
        {
            // The filter of the converter against direct voltage: 3.7 Hz at 48 kHz.
            const auto value = sum[side] / ratio * gain;
            restIn[side] += shareFor (3.7 * 32.0 / 48.0) * (value - restIn[side]);
            in[(size_t) (2 * k) + side] = (short) juce::jlimit (-32768.0, 32767.0, std::round (32768.0 * (value - restIn[side])));
        }
    }

    const auto isTriggered = pulse >= 0 && (double) pulse < (double) (converted + blockSize) * ratio;
    if (isTriggered)
        pulse = -1;

    run (in, out, isTriggered);

    for (int k = 0; k < blockSize; ++k)
        for (size_t side = 0; side < 2; ++side)
        {
            // 10 uF, with 5.6k beside 39k.
            const auto value = out[(size_t) (2 * k) + side] / 32768.0 * loss;
            restOut[side] += shareFor (3.25) * (value - restOut[side]);
            made[(size_t) ((converted + k) & ((long long) made.size() - 1))][side] = value - restOut[side];
        }

    converted += blockSize;
}

void Module::process (double& left, double* right)
{
    const auto sound = [] (double volts) { return std::abs (volts) < 1.0e6 ? volts : 0.0; };        // and not a broken number
    heard[(size_t) (now & ((long long) heard.size() - 1))] = { sound (left), sound (right != nullptr ? *right : left) };

    if ((double) (converted + blockSize - 1 + wayIn().half) * ratio <= (double) now)
        convertBlock();

    const auto& filter = wayOut();
    const auto when = (double) (now - delay) / ratio;
    const auto mask = (long long) made.size() - 1;
    std::array<double, 2> sum {};

    for (auto k = (long long) std::ceil (when - filter.half); (double) k <= when + filter.half; ++k)
    {
        const auto share = filter.at ((double) k - when);
        const auto& volts = made[(size_t) (k & mask)];
        sum[0] += share * volts[0];
        sum[1] += share * volts[1];
    }

    left = sum[0];
    if (right != nullptr)
        *right = sum[1];
    ++now;
}
}
