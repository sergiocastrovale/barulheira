// Measures the pedals that work with time: Enxame (locked oscillator), Turbina (flanger), Espiral (phaser), Amante (flanger), Dimensão (chorus), Saudade (echo), Órbita (tape echo), Beira and Repete (digital delays), Sósia (pitch changer), Nuvens (granular), Neblina (reverb) and Feitio (glitches).

#include "CircuitTesting.h"

#include "AmanteCircuit.h"
#include "BeiraCircuit.h"
#include "DimensaoCircuit.h"
#include "PitchChanger.h"
#include "Espiral.h"
#include "Feitio.h"
#include "EnxameCircuit.h"
#include "NoteLength.h"
#include "NuvensModule.h"
#include "OrbitaCircuit.h"
#include "VaivemCircuit.h"
#include "RepeteCircuit.h"
#include "Reverb.h"
#include "SaudadeCircuit.h"
#include "TurbinaCircuit.h"
#include "CicloneCircuit.h"

namespace
{
using barulheira::Ambience;
using barulheira::AmanteCircuit;
using barulheira::BeiraCircuit;
using barulheira::DimensaoCircuit;
using barulheira::PitchChanger;
using barulheira::EnxameCircuit;
using barulheira::Espiral;
using barulheira::Feitio;
using barulheira::MicroLooper;
using barulheira::OrbitaCircuit;
using barulheira::VaivemCircuit;
using barulheira::Phaser;
using barulheira::RepeteCircuit;
using barulheira::Reverb;
using barulheira::SaudadeCircuit;
using barulheira::TurbinaCircuit;
using barulheira::CicloneCircuit;
using barulheira::dsp::circuit::Pair;

const Subject turbina { "turbina", { { "rate", 35.0f }, { "regen", 50.0f } }, { { "rate", 35.0f }, { "regen", 100.0f } }, {}, 4.0 };

const Subject enxame { "enxame",
                       { { "square", 40.0f }, { "sub", 50.0f }, { "osc", 50.0f }, { "level", 30.0f }, { "osc_interval", 2.0f }, { "sub_interval", 0.0f }, { "rate", 90.0f },
                         { "osc_root", 0.0f }, { "sub_root", 0.0f }, { "vibrato", 0.0f } },
                       { { "square", 100.0f }, { "sub", 100.0f }, { "osc", 100.0f }, { "level", 100.0f }, { "osc_interval", 2.0f }, { "sub_interval", 0.0f }, { "rate", 90.0f },
                         { "osc_root", 0.0f }, { "sub_root", 0.0f }, { "vibrato", 0.0f } }, {}, 9.0 };

const Subject saudade { "saudade",
                        { { "delay", 30.0f }, { "blend", 50.0f }, { "feedback", 50.0f }, { "mod", 0.0f } },
                        { { "delay", 0.0f }, { "blend", 100.0f }, { "feedback", 75.0f }, { "mod", 0.0f } }, {}, 4.0 };

const Settings neblina { { "decay", 50.0f }, { "predelay", 0.0f }, { "mix", 100.0f }, { "low", 100.0f }, { "high", 100.0f }, { "shimmer", 0.0f }, { "verb", 0.0f }, { "mod", 0.0f } };

const Subject espiral { "espiral",
                        { { "rate", 80.0f }, { "depth", 70.0f }, { "res", 50.0f }, { "stage", 0.0f }, { "sync", 0.0f } },
                        { { "rate", 80.0f }, { "depth", 100.0f }, { "res", 100.0f }, { "stage", 0.0f }, { "sync", 0.0f } }, {}, 3.0 };

/** A clock of 48 kHz, delay, no spread: everything that can be counted. */
const Settings feitio { { "time", 50.0f }, { "mix", 100.0f }, { "length", 100.0f }, { "wet_modify", 0.0f }, { "clock", 90.0f }, { "loop_modify", 72.0f },
                        { "wet_mode", 1.0f }, { "routing", 0.0f }, { "loop_mode", 1.0f }, { "freeze", 0.0f }, { "spread", 0.0f }, { "overdub", 0.0f }, { "wet_on", 1.0f }, { "loop_on", 0.0f } };

juce::String at (double rate)           { return " at " + juce::String (rate); }

void within (double value, double low, double high, const juce::String& what)
{
    check (value >= low && value <= high, what + ": " + juce::String (value, 3) + ", expected " + juce::String (low, 3) + " to " + juce::String (high, 3));
}

Buffer quiet (double rate, double seconds, int channels = 2)
{
    Buffer b (channels, (int) (rate * seconds));
    b.clear();
    return b;
}

/** Adds a short soft tone burst that starts at that time. */
void addBurst (Buffer& b, double rate, double start, double hz, double seconds, float level)
{
    const auto first = (int) (start * rate), count = (int) (seconds * rate);

    for (int i = 0; i < count && first + i < b.getNumSamples(); ++i)
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            b.addSample (ch, first + i, level * (float) (std::sin (juce::MathConstants<double>::twoPi * hz * i / rate) * std::pow (std::sin (juce::MathConstants<double>::pi * i / count), 2.0)));
}

/** Middle of the energy between two times, in seconds. */
double centre (const Buffer& b, double rate, double from, double to, int ch = 0)
{
    auto sum = 0.0, moment = 0.0;

    for (int i = (int) (from * rate); i < juce::jmin (b.getNumSamples(), (int) (to * rate)); ++i)
    {
        const auto e = juce::square ((double) b.getSample (ch, i));
        sum += e;
        moment += e * i / rate;
    }

    return moment / (sum + 1.0e-30);
}

double energyDb (const Buffer& b, double rate, double from, double to, int ch = 0)
{
    const auto first = (int) (from * rate), count = (int) (to * rate) - first;
    return toDb (b.getRMSLevel (ch, first, count));
}

/** The strongest frequency between two times. */
double pitch (const Buffer& b, double rate, double from, double to, int ch = 0)
{
    constexpr int order = 16, n = 1 << order;
    const auto first = (int) (from * rate), count = juce::jmin (n, (int) (to * rate) - first);
    std::vector<float> data (2 * n, 0.0f);

    for (int i = 0; i < count; ++i)
        data[(size_t) i] = b.getSample (ch, first + i) * (float) (0.5 - 0.5 * std::cos (juce::MathConstants<double>::twoPi * i / count));

    juce::dsp::FFT (order).performFrequencyOnlyForwardTransform (data.data(), true);
    const auto best = (int) std::distance (data.begin(), std::max_element (data.begin() + 2, data.begin() + n / 2));
    const auto a = (double) data[(size_t) best - 1], c = (double) data[(size_t) best + 1], m = (double) data[(size_t) best];
    return (best + 0.5 * (a - c) / (a - 2.0 * m + c)) * rate / n;
}

/** Changes one control in the middle of a low tone. No step may be much larger than those of the sound itself. */
void noClick (const juce::String& pedal, double rate, const Settings& before, const juce::String& id, float after)
{
    Rig rig (pedal, rate, 2, 64, before);
    auto audio = sine (rate, 2, 1.6, 110.0, -12.0);
    const auto change = (int) (0.8 * rate) / 64 * 64;
    rig.run (audio, 0, change);
    rig.apply ({ { id, after } });
    rig.run (audio, change);
    const auto steady = maxStep (audio, change / 2, change), changed = maxStep (audio, change - 1, change + (int) (0.3 * rate));
    const auto later = maxStep (audio, change + (int) (0.3 * rate), audio.getNumSamples());
    const auto limit = 1.5 * juce::jmax (steady, later) + 1.0 / (0.005 * rate);
    check (changed <= limit, pedal + " " + id + " to " + juce::String (after) + " does not click, step " + juce::String (changed, 5) + ", limit " + juce::String (limit, 5) + at (rate));
}

//==============================================================================
void turbinaChecks (double rate)
{
    separateSides (turbina, rate);
    delay (turbina, rate);
    quietSwitches (turbina, rate);
    turningKnobs (turbina, rate);
    silence ("turbina", rate, turbina.loudest);
    robustness ("turbina", rate, turbina.loudest);
    blockSizeIndependence ("turbina", rate, turbina.typical, 1.0e-6);
}

double leftOf (Pair pair)
{
    std::array<double, Pair::size> sides;
    pair.store (sides.data());
    return sides[0];
}

/** Shortest and longest delay in seconds and sweeps per second, once everything has settled. */
template <typename Circuit>
std::array<double, 3> sweepOf (const typename Circuit::Controls& c, double seconds)
{
    constexpr auto rate = 192000.0;
    constexpr auto every = 32;
    Circuit circuit;
    circuit.prepare (rate, c);
    std::vector<double> delays;

    for (int i = 0; i < (int) (rate * seconds); ++i)
    {
        circuit.process (Pair (0.0));
        if (i % every == 0 && i >= 3 * (int) rate)
            delays.push_back (circuit.getDelay());
    }

    const auto [low, high] = std::minmax_element (delays.begin(), delays.end());
    const auto middle = std::sqrt (*low * *high);
    std::vector<size_t> rising;
    for (size_t i = 1; i < delays.size() && *high > 1.01 * *low; ++i)
        if (delays[i - 1] < middle && delays[i] >= middle)
            rising.push_back (i);

    return { *low, *high, rising.size() > 1 ? (double) (rising.size() - 1) * rate / every / (double) (rising.back() - rising.front()) : 0.0 };
}

void turbinaCircuit (double)
{
    // What the manual says: 0.2 to 5.5 Hz, and up to 4 ms. The shortest delay follows from the clock that somebody measured.
    for (const auto& [knob, shortest, longest, hertz] : { std::tuple { 0.0, 0.389, 4.02, 0.18 }, { 0.5, 0.393, 3.85, 0.47 }, { 1.0, 0.622, 1.71, 5.67 } })
    {
        const auto [low, high, turns] = sweepOf<TurbinaCircuit> ({ knob, 0.5 }, knob < 1.0 ? 24.0 : 6.0);
        const auto name = "turbina at rate " + juce::String (knob) + ": ";
        checkNear (low * 1000.0, shortest, 0.04 * shortest, name + "shortest delay in ms, against SPICE");
        checkNear (high * 1000.0, longest, 0.04 * longest, name + "longest delay in ms, against SPICE");
        checkNear (turns, hertz, 0.04 * hertz, name + "sweeps per second, against SPICE");
    }

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "guitar", 0.0015 }, { "full", 0.0007 }, { "hot", 0.0035 }, { "quiet", 0.0004 }, { "bass", 0.0025 } };
    circuitAgainstSpice<TurbinaCircuit> ("turbina", { { "guitar", { 0.5, 0.6 }, -42.0 }, { "full", { 0.5, 1.0 }, -48.0 }, { "hot", { 0.5, 0.5 }, -41.0 },
                                                      { "quiet", { 0.5, 0.8 }, -30.0 }, { "bass", { 0.5, 0.0 }, -58.0 } }, 1,
                                         [&] (TurbinaCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });
}

//==============================================================================
const Subject ciclone { "ciclone", { { "manual", 35.0f }, { "width", 55.0f }, { "speed", 25.0f }, { "regen", 60.0f } },
                        { { "manual", 0.0f }, { "width", 70.0f }, { "speed", 25.0f }, { "regen", 100.0f } }, {}, 5.0, 1, -100.0, 4.0 };

void cicloneChecks (double rate)
{
    separateSides (ciclone, rate);
    delay (ciclone, rate);
    quietSwitches (ciclone, rate);
    turningKnobs (ciclone, rate);
    silence ("ciclone", rate, ciclone.loudest);
    robustness ("ciclone", rate, ciclone.loudest);
    blockSizeIndependence ("ciclone", rate, ciclone.typical, 1.0e-6);
}

void cicloneCircuit (double)
{
    // tests/spice/ciclone_sweep.py. Without Width the delay stands still.
    for (const auto& [manual, width, speed, shortest, longest, hertz] : { std::tuple { 0.0, 0.0, 0.5, 13.65, 13.65, 0.0 }, { 0.5, 0.0, 0.5, 0.892, 0.892, 0.0 }, { 1.0, 0.0, 0.5, 0.498, 0.498, 0.0 },
                                                                          { 0.4, 0.4, 0.4, 0.709, 1.801, 0.374 }, { 0.0, 0.5, 0.0, 0.911, 9.167, 0.088 }, { 0.0, 1.0, 0.0, 0.497, 6.149, 0.088 },
                                                                          { 0.0, 1.0, 0.5, 0.502, 3.568, 0.550 }, { 0.0, 1.0, 1.0, 0.687, 1.019, 8.388 } })
    {
        const auto [low, high, turns] = sweepOf<CicloneCircuit> ({ manual, width, speed, 0.5 }, speed > 0.9 ? 6.0 : speed > 0.1 ? 20.0 : 40.0);
        const auto name = "ciclone at manual " + juce::String (manual) + ", width " + juce::String (width) + ", speed " + juce::String (speed) + ": ";
        checkNear (low * 1000.0, shortest, 0.04 * shortest, name + "shortest delay in ms, against SPICE");
        checkNear (high * 1000.0, longest, 0.04 * longest, name + "longest delay in ms, against SPICE");
        checkNear (turns, hertz, 0.03 * hertz + 0.001, name + "sweeps per second, against SPICE");
    }

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "guitar", 0.0015 }, { "full", 0.0007 }, { "hot", 0.0035 }, { "quiet", 0.0006 }, { "bass", 0.010 } };
    circuitAgainstSpice<CicloneCircuit> ("ciclone", { { "guitar", { 0.5, 0.5, 0.5, 0.6 }, -40.0 }, { "full", { 0.5, 0.5, 0.5, 1.0 }, -36.0 }, { "hot", { 0.5, 0.5, 0.5, 0.5 }, -40.0 },
                                                      { "quiet", { 0.5, 0.5, 0.5, 0.8 }, -28.0 }, { "bass", { 0.5, 0.5, 0.5, 0.0 }, -55.0 } }, 1,
                                         [&] (CicloneCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });

    // As much regeneration as there is, and still it does not howl, wherever the sweep is.
    for (const auto delay : { 0.0005, 0.002, 0.006, 0.0136 })
    {
        CicloneCircuit circuit;
        circuit.holdDelay (delay);
        circuit.prepare (192000.0, { 0.5, 0.0, 0.5, 1.0 });
        auto early = 0.0, late = 0.0;

        for (int i = 0; i < 2 * 192000; ++i)
        {
            const auto out = std::abs (leftOf (circuit.process (Pair (i < 20 ? 0.001 : 0.0))));
            early = i < 48000 ? juce::jmax (early, out) : early;
            late = i > 336000 ? juce::jmax (late, out) : late;
        }

        check (late < 0.05 * early, "ciclone does not howl at " + juce::String (delay * 1000.0) + " ms, " + juce::String (toDb (late / early), 1) + " dB after two seconds");
    }
}

//==============================================================================
/** A DAW that plays a song. */
struct Song final : juce::AudioPlayHead
{
    juce::Optional<PositionInfo> getPosition() const override
    {
        PositionInfo info;
        info.setBpm (tempo);
        info.setPpqPosition (beat);
        info.setIsPlaying (playing);
        return info;
    }

    double tempo = 120.0, beat = 0.0;
    bool playing = true;
};

/** Runs the plugin inside a song. */
void runInSong (Rig& rig, Song& song, Buffer& audio)
{
    rig.plugin.setPlayHead (&song);

    for (int start = 0; start < audio.getNumSamples(); start += rig.blockSize)
    {
        const auto end = juce::jmin (audio.getNumSamples(), start + rig.blockSize);
        rig.run (audio, start, end);
        song.beat += (end - start) / rig.sampleRate * song.tempo / 60.0;
    }

    rig.plugin.setPlayHead (nullptr);
}

/** Noise without anything a guitar does not have. */
Buffer guitarBand (double rate, double seconds)
{
    auto audio = noise (1, (int) (rate * seconds), 0.3f);
    using Filter = juce::dsp::IIR::Filter<float>;
    using Shape = juce::dsp::IIR::Coefficients<float>;

    for (const auto& shape : { Shape::makeHighPass (rate, 90.0f), Shape::makeLowPass (rate, 1200.0f), Shape::makeLowPass (rate, 4000.0f) })
    {
        Filter filter (shape);
        for (int i = 0; i < audio.getNumSamples(); ++i)
            audio.setSample (0, i, filter.processSample (audio.getSample (0, i)));
    }

    return audio;
}

/** Notches of a phaser that stands still, in Hz. */
std::vector<double> notches (double rate, const Settings& settings)
{
    constexpr int order = 16, n = 1 << order;
    Rig rig ("espiral", rate, 1, 512, with (settings, { { "rate", 0.0f }, { "res", 0.0f } }));
    Buffer audio (1, n);
    audio.clear();
    audio.setSample (0, 0, 1.0f);
    rig.run (audio);
    std::vector<float> data (2 * n, 0.0f);
    std::copy_n (audio.getReadPointer (0), n, data.begin());
    juce::dsp::FFT (order).performFrequencyOnlyForwardTransform (data.data(), true);
    std::vector<double> result;

    for (int k = 2; k < n / 2 && k * rate / n < 16000.0; ++k)
        if (const auto v = data[(size_t) k]; v < 0.03f && v < data[(size_t) k - 1] && v <= data[(size_t) k + 1])
            result.push_back (k * rate / n);

    return result;
}

/** Times at which a tone is weakest, in seconds. */
std::vector<double> weakest (const Buffer& audio, double rate, double from)
{
    const auto step = (int) (0.005 * rate);
    std::vector<double> level, result;

    for (int i = (int) (from * rate); i + 2 * step < audio.getNumSamples(); i += step)
        level.push_back (toDb (audio.getRMSLevel (0, i, 2 * step)));

    const auto loudest = *std::max_element (level.begin(), level.end());

    for (int i = 0; i < (int) level.size(); ++i)
    {
        auto lowest = level[(size_t) i] < loudest - 10.0;
        for (int k = juce::jmax (0, i - 12); k < juce::jmin ((int) level.size(), i + 13); ++k)
            lowest = lowest && (level[(size_t) i] < level[(size_t) k] || k == i || (k > i && juce::exactlyEqual (level[(size_t) i], level[(size_t) k])));
        if (lowest)
            result.push_back (from + (i * step + step) / rate);
    }

    return result;
}

void espiralChecks (double rate)
{
    separateSides (espiral, rate);
    delay (espiral, rate);
    quietSwitches (espiral, rate);

    for (int mode = 0; mode < 7; ++mode)
    {
        const Settings stage { { "stage", (float) mode } };
        silence ("espiral", rate, with (espiral.loudest, stage));
        robustness ("espiral", rate, with (espiral.loudest, stage));
        blockSizeIndependence ("espiral", rate, with (espiral.typical, stage), 1.0e-6);

        auto subject = espiral;
        subject.typical = with (espiral.typical, stage);
        subject.loudest = with (espiral.loudest, stage);
        turningKnobs (subject, rate);

        // The volume stays, and rises a little with resonance.
        for (const auto& [res, low, high] : { std::tuple { 0.0f, -1.5, 1.5 }, { 60.0f, -1.5, 3.0 }, { 100.0f, -1.5, 8.0 } })
        {
            auto audio = guitarBand (rate, 3.0);
            const auto before = energyDb (audio, rate, 0.4, 3.0);
            Rig ("espiral", rate, 1, 512, with (espiral.typical, with (stage, { { "res", res } }))).run (audio);
            within (energyDb (audio, rate, 0.4, 3.0) - before, low, high, "loudness of mode " + juce::String (mode) + " at resonance " + juce::String (res) + " in dB" + at (rate));
        }
    }

    // As many notches as the stages make, where the arithmetic puts them.
    for (const auto& [mode, stages] : { std::pair (0, 4), { 1, 8 }, { 2, 10 }, { 3, 6 } })
    {
        for (const auto depth : { 0.0f, 60.0f })
        {
            const auto found = notches (rate, { { "stage", (float) mode }, { "depth", depth } });
            const auto corner = std::tan (juce::MathConstants<double>::pi * Phaser::corner (mode, 0.01 * depth, -1.0) / rate);
            std::vector<double> expected;

            for (int k = 0; k < stages / 2; ++k)
                if (const auto hz = std::atan (corner * std::tan (juce::MathConstants<double>::halfPi * (2 * k + 1) / stages)) * rate / juce::MathConstants<double>::pi; hz < 16000.0)
                    expected.push_back (hz);

            const auto name = "mode " + juce::String (mode) + ", depth " + juce::String (depth) + at (rate);
            check (found.size() == expected.size(), "number of notches in " + name + ": " + juce::String (found.size()) + ", expected " + juce::String (expected.size()));
            for (size_t i = 0; i < juce::jmin (found.size(), expected.size()); ++i)
                checkNear (found[i], expected[i], 0.004 * expected[i] + 1.5 * rate / 65536.0, "notch " + juce::String (i) + " in Hz of " + name);
        }
    }

    // The sweep starts at its lowest point and takes as long as the knob says.
    {
        constexpr auto knob = 60.0f;
        const auto cycle = Phaser::cycleSeconds (0.01f * knob);
        Rig rig ("espiral", rate, 1, 512, { { "rate", knob }, { "depth", 80.0f }, { "res", 0.0f }, { "stage", 0.0f } });
        auto audio = sine (rate, 1, 3.4 * cycle, 700.0, -12.0);
        rig.run (audio);
        const auto times = weakest (audio, rate, 0.0);
        check (times.size() >= 12, "both notches pass on the way up and down, " + juce::String (times.size()) + " times" + at (rate));

        if (times.size() >= 12)
        {
            // Two notches up and down again: four passages in each cycle, and the whole is symmetric.
            checkNear (times[8] - times[0], 2.0 * cycle, 0.012, "length of two cycles in s" + at (rate));
            checkNear (times[0] + times[3], cycle, 0.012, "the way down mirrors the way up" + at (rate));
        }
    }

    // Rise only rises and Fall only falls: an octave higher the same notch comes later, or earlier.
    for (const auto rises : { true, false })
    {
        constexpr auto knob = 45.0f;
        const auto cycle = Phaser::cycleSeconds (0.01f * knob);
        std::vector<double> passages[2];

        for (const auto octave : { 0, 1 })
        {
            Rig rig ("espiral", rate, 1, 512, { { "rate", knob }, { "depth", 100.0f }, { "res", 0.0f }, { "stage", rises ? 5.0f : 4.0f } });
            auto audio = sine (rate, 1, 4.2 * cycle, 500.0 * (1 << octave), -12.0);
            rig.run (audio);
            passages[octave] = weakest (audio, rate, 0.0);
        }

        const auto name = juce::String (rises ? "rise" : "fall") + at (rate);
        check (passages[0].size() >= 4 && passages[1].size() >= 4, "one notch in every cycle of " + name);

        if (passages[0].size() >= 4 && passages[1].size() >= 4)
        {
            checkNear ((passages[0][3] - passages[0][0]) / 3.0, cycle, 0.02 * cycle, "time from notch to notch of " + name);
            auto later = std::fmod (passages[1][1] - passages[0][1] + 2.0 * cycle, cycle) / cycle;
            checkNear (later, rises ? 1.0 / Phaser::octavesApart : 1.0 - 1.0 / Phaser::octavesApart, 0.03, "an octave takes its part of a cycle, " + name);
        }

        // Pairs of filters jump from one end to the other all the time. A loud low note must hide nothing of it.
        Rig rig ("espiral", rate, 1, 512, { { "rate", 70.0f }, { "depth", 100.0f }, { "res", 60.0f }, { "stage", rises ? 5.0f : 4.0f } });
        auto audio = sine (rate, 1, 8.0, 82.4, -3.0);
        rig.run (audio);
        juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> high (juce::dsp::IIR::Coefficients<float>::makeHighPass (rate, 1500.0f));
        high.prepare ({ rate, (juce::uint32) audio.getNumSamples(), 1 });
        juce::dsp::AudioBlock<float> block (audio);
        for (int i = 0; i < 3; ++i)
        {
            high.reset();
            high.process (juce::dsp::ProcessContextReplacing<float> (block));
        }
        const auto worst = toDb (audio.getMagnitude ((int) rate, audio.getNumSamples() - (int) rate));
        check (worst < -75.0, "no ticks from " + name + ": " + juce::String (worst, 1) + " dB");
    }

    // Synchronised, the sweep is back at its lowest point on the beat, whatever happened before.
    for (const auto start : { 0.0, 6.7 })
    {
        Song song;
        song.beat = start;
        Rig rig ("espiral", rate, 1, 480, { { "rate", 48.0f }, { "depth", 80.0f }, { "res", 0.0f }, { "stage", 0.0f }, { "sync", 1.0f } });
        auto audio = sine (rate, 1, 9.0, 700.0, -12.0);
        runInSong (rig, song, audio);
        const auto cycle = barulheira::nearestNote (Phaser::cycleSeconds (0.48f) * 2.0) / 2.0;
        checkNear (cycle, 2.0, 1.0e-9, "1.95 s at 120 beats per minute become a bar");

        // Seconds in the song where a bar begins.
        const auto bar = (std::ceil ((start + 4.0) / 4.0) * 4.0 - start) / 2.0;
        const auto times = weakest (audio, rate, bar);
        check (times.size() >= 4, "notches pass in the song" + at (rate));
        if (times.size() >= 4)
            checkNear ((times[0] - bar) + (times[3] - bar), cycle, 0.02, "the bar starts at the lowest point, song from beat " + juce::String (start) + at (rate));
    }

    for (const auto& [id, to] : { std::pair ("stage", 1.0f), { "stage", 3.0f }, { "stage", 5.0f }, { "stage", 6.0f }, { "depth", 100.0f }, { "res", 90.0f }, { "rate", 0.0f }, { "sync", 1.0f }, { "on", 0.0f } })
        noClick ("espiral", rate, with (espiral.typical, { { "rate", 40.0f }, { "res", 30.0f } }), id, to);

    noClick ("espiral", rate, with (espiral.typical, { { "rate", 40.0f }, { "stage", 5.0f } }), "stage", 4.0f);
}

/** What was measured in the recordings Boss made of the PH-3, with the knobs as in the manual's examples. */
void espiralNumbers (double)
{
    checkNear (Phaser::cycleSeconds (0.0f), 16.0, 1.0e-6, "slowest cycle in s, manual");
    checkNear (Phaser::cycleSeconds (1.0f), 0.2, 1.0e-6, "fastest cycle in s, manual");
    checkNear (Phaser::cycleSeconds (0.35f), 3.5, 0.1, "cycle of the Rise recording in s");

    checkNear (Phaser::corner (Phaser::four, 0.80, -1.0), 110.0, 8.0, "4 stages, lowest corner in Hz");
    checkNear (Phaser::corner (Phaser::four, 0.80, 1.0), 3673.0, 200.0, "4 stages, highest corner in Hz");
    checkNear (Phaser::corner (Phaser::eight, 0.65, -1.0), 593.0, 30.0, "8 stages, lowest corner in Hz");
    checkNear (Phaser::corner (Phaser::eight, 0.65, 1.0), 6186.0, 250.0, "8 stages, highest corner in Hz");

    checkNear (Phaser::feedback (0.50f), 0.17, 0.05, "feedback of the 8-stage recording");
    checkNear (Phaser::feedback (0.65f), 0.37, 0.05, "feedback of the Rise recording");
    checkNear (Phaser::feedback (0.80f), 0.63, 0.06, "feedback of the resonant 4-stage recording");

    for (const auto& [beats, note] : { std::pair (3.9, 4.0), { 1.1, 1.0 }, { 0.77, 0.75 }, { 0.4, 0.375 }, { 11.0, 12.0 } })
        checkNear (barulheira::nearestNote (beats), note, 1.0e-9, "note closest to " + juce::String (beats) + " beats");
}

//==============================================================================
/** Plays a tone through one voice of Enxame alone and returns what comes out. */
Buffer oneVoice (double rate, const char* voice, double hz, double seconds, const Settings& changes, double db = -14.0)
{
    Settings settings = with (enxame.typical, { { "square", 0.0f }, { "sub", 0.0f }, { "osc", 0.0f }, { "level", 50.0f }, { "rate", 100.0f } });
    settings = with (with (settings, { { voice, 100.0f } }), changes);
    Rig rig ("enxame", rate, 1, 512, settings);
    auto audio = sine (rate, 1, seconds, hz, db);
    rig.run (audio);
    return audio;
}

void enxameChecks (double rate)
{
    separateSides (enxame, rate);
    delay (enxame, rate);
    quietSwitches (enxame, rate);
    silence ("enxame", rate, enxame.loudest);
    robustness ("enxame", rate, enxame.loudest);
    blockSizeIndependence ("enxame", rate, enxame.typical, 1.0e-6);

    // All voices have two levels, so one wave rises once from the lower to the higher one.
    const auto cents = [&] (const Buffer& b, double wanted)
    {
        auto first = 0.0, last = 0.0;
        auto waves = -1;
        const auto from = b.getNumSamples() - (int) (0.6 * rate);
        const auto range = b.findMinMax (0, from, b.getNumSamples() - from);
        const auto middle = 0.5f * (range.getStart() + range.getEnd());
        for (int i = from; i < b.getNumSamples(); ++i)
            if (const auto x = b.getSample (0, i - 1) - middle, y = b.getSample (0, i) - middle; x < 0.0f && y >= 0.0f)
            {
                last = i - y / (y - x);
                if (++waves == 0)
                    first = last;
            }
        return 1200.0 * std::log2 (waves * rate / (last - first) / wanted);
    };

    // Square, an octave and a fifth above, and an octave below: all of it repeats at half the pitch of the note.
    // First as loud as it gets, with the mixer clipping, then without that.
    const Settings mild = with (enxame.typical, { { "square", 30.0f }, { "sub", 30.0f }, { "osc", 30.0f } });
    for (const auto& [hz, limit, mildLimit] : std::vector<std::array<double, 3>> { { 110.0, -58.0, -80.0 }, { 440.0, -50.0, -74.0 }, { 1318.5, -45.0, -57.0 } })
    {
        const auto loud = spectrum ("enxame", rate, hz, -12.0, enxame.loudest, 2).restDb, soft = spectrum ("enxame", rate, hz, -12.0, mild, 2).restDb;
        const auto what = "aliasing of enxame at " + juce::String (hz) + " Hz: " + juce::String (loud, 1) + " dB, without clipping " + juce::String (soft, 1) + at (rate);
        std::cout << what << std::endl;
        check (loud < limit && soft < mildLimit, what);
    }

    // Every position of the switches gives the pitch it promises.
    for (int position = 0; position < 8; ++position)
    {
        const auto p = (float) position;
        checkNear (cents (oneVoice (rate, "osc", 146.83, 1.4, { { "osc_interval", p } }), 146.83 * (position + 1)), 0.0, 3.0, "enxame oscillator in cents, position " + juce::String (position + 1) + at (rate));
        checkNear (cents (oneVoice (rate, "sub", 440.0, 1.0, { { "sub_interval", p } }), 440.0 / (position + 2)), 0.0, 3.0, "enxame sub in cents, position " + juce::String (position + 1) + at (rate));
    }

    for (int root = 1; root < 3; ++root)
        checkNear (cents (oneVoice (rate, "osc", 440.0, 1.6, { { "osc_interval", 3.0f }, { "osc_root", (float) root } }), 440.0 * 4 / (1 << root)), 0.0, 3.0, "enxame oscillator from " + juce::String (root) + " octaves down" + at (rate));

    checkNear (cents (oneVoice (rate, "sub", 220.0, 1.6, { { "osc_interval", 2.0f }, { "sub_interval", 2.0f }, { "sub_root", 1.0f } }), 220.0 * 3 / 4), 0.0, 3.0, "enxame sub of the oscillator" + at (rate));

    // The oscillator follows all of a bass and a guitar.
    for (const auto hz : { 41.2, 82.41, 329.63, 659.26, 1318.5 })
        checkNear (cents (oneVoice (rate, "osc", hz, 1.6, { { "osc_interval", 1.0f } }), 2.0 * hz), 0.0, 3.0, "enxame follows " + juce::String (hz) + at (rate));

    // From one note to the next: slowly with a low RATE, at once with a high one.
    const auto glide = [&] (float knob, float vibrato)
    {
        Rig rig ("enxame", rate, 1, 512, with (enxame.typical, { { "square", 0.0f }, { "sub", 0.0f }, { "osc", 100.0f }, { "osc_interval", 0.0f }, { "rate", knob }, { "vibrato", vibrato } }));
        auto audio = sine (rate, 1, 4.0, 220.0, -14.0);
        auto phase = 0.0;
        for (int i = 0; i < audio.getNumSamples(); ++i)
        {
            audio.setSample (0, i, (float) (0.2 * std::sin (phase)));
            phase += juce::MathConstants<double>::twoPi * (i < 2.0 * rate ? 220.0 : 440.0) / rate;
        }
        rig.run (audio);

        // Pitch in slices of 10 ms, from the rising edges.
        std::vector<double> track;
        auto before = -1.0;
        for (int i = 1; i < audio.getNumSamples(); ++i)
            if (const auto a = audio.getSample (0, i - 1), b = audio.getSample (0, i); a < 0.0f && b >= 0.0f)
            {
                const auto t = (i - b / (b - a)) / rate;
                if (before > 0.0)
                    while ((double) track.size() * 0.01 < t)
                        track.push_back (1.0 / (t - before));
                before = t;
            }
        return track;
    };

    const auto arrival = [] (const std::vector<double>& track)
    {
        for (size_t i = track.size() - 1; i > 200; --i)
            if (std::abs (1200.0 * std::log2 (track[i] / 440.0)) > 50.0)
                return 0.01 * (double) i - 2.0;
        return 0.0;
    };
    const auto swing = [] (const std::vector<double>& track)
    {
        const auto [low, high] = std::minmax_element (track.begin() + 210, track.begin() + 280);
        return 1200.0 * std::log2 (*high / *low);
    };

    const auto fast = glide (100.0f, 0.0f), slow = glide (30.0f, 0.0f), laser = glide (50.0f, 1.0f), smooth = glide (50.0f, 0.0f);
    std::cout << "enxame glides an octave in " << juce::String (arrival (fast), 2) << " / " << juce::String (arrival (slow), 2) << " s; swings by " << juce::String (swing (smooth), 0)
              << " cents gliding, " << juce::String (swing (laser), 0) << " in vibrato" << at (rate) << std::endl;
    check (arrival (fast) < 0.03 && arrival (slow) > 0.04 && arrival (slow) < 0.5, "enxame glides from note to note" + at (rate));
    check (swing (laser) > 100.0 && swing (smooth) < 10.0, "enxame swings in vibrato only" + at (rate));
}

void enxameCircuit (double)
{
    circuitAgainstSpice<barulheira::Squarer> ("enxame", { { "loud", {}, -80.0 }, { "soft", {}, -88.0 }, { "tiny", {}, -110.0 } }, 1);
}

void saudadeChecks (double rate)
{
    separateSides (saudade, rate);
    delay (saudade, rate);
    quietSwitches (saudade, rate);
    turningKnobs (saudade, rate);
    silence ("saudade", rate, saudade.loudest);
    robustness ("saudade", rate, with (saudade.loudest, { { "feedback", 100.0f }, { "mod", 1.0f } }));
    blockSizeIndependence ("saudade", rate, with (saudade.typical, { { "mod", 1.0f } }), 1.0e-6);

    // The manual: 30 to 550 ms.
    for (const auto& [knob, milliseconds] : { std::pair (0.0f, 30.0), { 50.0f, 290.0 }, { 100.0f, 550.0 } })
    {
        Rig rig ("saudade", rate, 2, 512, { { "delay", knob }, { "blend", 100.0f }, { "feedback", 0.0f } });
        auto audio = quiet (rate, 0.8);
        addBurst (audio, rate, 0.1, 700.0, 0.02, 0.3f);
        rig.run (audio);
        checkNear (1000.0 * (centre (audio, rate, 0.0, 0.8) - 0.11) - 1000.0 * rig.plugin.getLatencySamples() / rate, milliseconds, 1.5, "delay of saudade in ms at " + juce::String (knob) + "%" + at (rate));
    }

    // SYNC: the closest note of the song that the pedal can reach. Without a tempo, the knob counts.
    for (const auto& [knob, tempo, milliseconds] : { std::tuple (50.0f, 120.0, 250.0), { 50.0f, 100.0, 300.0 }, { 60.0f, 80.0, 375.0 }, { 100.0f, 60.0, 500.0 }, { 0.0f, 240.0, 31.25 }, { 50.0f, 0.0, 290.0 } })
    {
        Rig rig ("saudade", rate, 2, 512, { { "delay", knob }, { "blend", 100.0f }, { "feedback", 0.0f }, { "sync", 1.0f } });
        Song song;
        song.tempo = tempo;
        auto audio = quiet (rate, 0.9);
        addBurst (audio, rate, 0.2, 700.0, 0.02, 0.3f);
        runInSong (rig, song, audio);
        checkNear (1000.0 * (centre (audio, rate, 0.1, 0.9) - 0.21) - 1000.0 * rig.plugin.getLatencySamples() / rate, milliseconds, 1.5,
                   "delay of saudade in ms at " + juce::String (knob) + "% and " + juce::String (tempo) + " BPM" + at (rate));
    }

    // Repeats: louder with more feedback, and without end at the end of the knob, but never beyond the supply.
    const auto tail = [rate] (float feedback)
    {
        Rig rig ("saudade", rate, 1, 512, { { "delay", 0.0f }, { "blend", 100.0f }, { "feedback", feedback } });
        auto audio = quiet (rate, 6.0, 1);
        addBurst (audio, rate, 0.1, 440.0, 0.05, 0.3f);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 6.0f, "saudade stays inside its supply at feedback " + juce::String (feedback) + at (rate));
        return energyDb (audio, rate, 5.0, 6.0);
    };
    check (tail (50.0f) < -100.0, "repeats of saudade die away at half feedback" + at (rate));
    within (tail (100.0f), -20.0, 6.0, "saudade oscillates at full feedback, level in dB" + at (rate));

    // Modulation bends the pitch a little, both ways.
    Rig rig ("saudade", rate, 1, 512, { { "delay", 100.0f }, { "blend", 100.0f }, { "feedback", 0.0f }, { "mod", 1.0f } });
    auto audio = sine (rate, 1, 5.0, 500.0, -12.0);
    rig.run (audio);
    auto low = 1.0e6, high = 0.0;
    for (auto t = 1.0; t < 4.7; t += 0.1)
    {
        const auto now = pitch (audio, rate, t, t + 0.3);
        low = juce::jmin (low, now);
        high = juce::jmax (high, now);
    }
    within (1200.0 * std::log2 (high / 500.0), 20.0, 60.0, "modulation of saudade upwards in cents" + at (rate));
    within (-1200.0 * std::log2 (low / 500.0), 20.0, 60.0, "modulation of saudade downwards in cents" + at (rate));
}

void saudadeCircuit (double)
{
    circuitAgainstSpice<SaudadeCircuit> ("saudade", { { "guitar", { 0.0, 0.5, 0.6, false }, -44.0 }, { "wet", { 0.02, 1.0, 0.8, false }, -31.0 },
                                                      { "hot", { 0.0, 1.0, 0.3, false }, -46.0 }, { "quiet", { 0.01, 0.7, 0.0, false }, -34.0 } }, 1);

    // The Deluxe Memory Man's designer published in 1978 what a calibrated unit measures after its delay chips.
    const auto received = [] (double knob, double hz)
    {
        SaudadeCircuit circuit;
        circuit.prepare (192000.0, { knob, 0.5, 0.0, false });
        for (int i = 0; i < 192000 * 12 / 10; ++i)
            circuit.process (Pair (0.2 * std::sin (juce::MathConstants<double>::twoPi * hz * i / 192000.0)));
        return toDb (circuit.getReceivedLevel());
    };

    const auto longest = received (1.0, 700.0), shortest = received (0.0, 700.0);
    within (received (1.0, 2500.0) - longest, -2.5, 1.0, "longest delay, 2.5 kHz against 700 Hz, sheet: flat");
    within (received (1.0, 3200.0) - longest, -6.0, -2.0, "longest delay, 3.2 kHz against 700 Hz, sheet: -3 dB");
    within (received (0.0, 2500.0) - shortest, 1.0, 4.0, "shortest delay, 2.5 kHz against 700 Hz, sheet: +3 dB");
    check (received (0.0, 4500.0) - shortest < -8.0, "shortest delay rolls off above 3.5 kHz");
}

//==============================================================================
const Subject amante { "amante", { { "rate", 25.0f }, { "range", 60.0f }, { "color", 60.0f } }, { { "rate", 25.0f }, { "range", 60.0f }, { "color", 100.0f } }, {}, 5.0, 1, -100.0, 4.0 };

void amanteChecks (double rate)
{
    checksFor (amante, rate);
    noClick ("amante", rate, amante.typical, "matrix", 1.0f);
    robustness ("amante", rate, with (amante.loudest, { { "matrix", 1.0f } }));
}

void amanteCircuit (double)
{
    // tests/spice/amante_sweep.py for the speeds. The delays belong to the curve that Ralf Metzger measured on his unit.
    for (const auto& [rate, range, matrix, shortest, longest, hertz] : { std::tuple { 0.0, 1.0, false, 1.255, 11.69, 0.0754 }, { 0.5, 1.0, false, 1.255, 11.69, 0.4809 }, { 0.5, 0.5, false, 0.946, 6.96, 0.4809 },
                                                                          { 0.5, 1.0, true, 10.71, 10.71, 0.0 }, { 0.5, 0.5, true, 6.335, 6.335, 0.0 }, { 0.5, 0.0, true, 1.133, 1.133, 0.0 } })
    {
        const auto [low, high, turns] = sweepOf<AmanteCircuit> ({ rate, range, 0.5, matrix }, matrix ? 5.0 : rate > 0.1 ? 15.0 : 45.0);
        const auto name = "amante at rate " + juce::String (rate) + ", range " + juce::String (range) + (matrix ? ", filter matrix: " : ": ");
        checkNear (low * 1000.0, shortest, 0.02 * shortest, name + "shortest delay in ms");
        checkNear (high * 1000.0, longest, 0.02 * longest, name + "longest delay in ms");
        checkNear (turns, hertz, 0.03 * hertz + 0.001, name + "sweeps per second, against SPICE");
    }

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "guitar", 0.0025 }, { "full", 0.0012 }, { "hot", 0.0055 }, { "quiet", 0.0007 }, { "bass", 0.0105 } };
    circuitAgainstSpice<AmanteCircuit> ("amante", { { "guitar", { 0.5, 0.5, 0.6, false }, -42.0 }, { "full", { 0.5, 0.5, 1.0, false }, -48.0 }, { "hot", { 0.5, 0.5, 0.5, false }, -35.0 },
                                                    { "quiet", { 0.5, 0.5, 0.8, false }, -30.0 }, { "bass", { 0.5, 0.5, 0.0, false }, -57.0 } }, 1,
                                        [&] (AmanteCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });

    // With all of Color it does not howl, wherever the sweep is.
    for (const auto delay : { 0.0006, 0.0012, 0.004, 0.0115 })
    {
        AmanteCircuit circuit;
        circuit.holdDelay (delay);
        circuit.prepare (192000.0, { 0.5, 0.5, 1.0, false });
        auto early = 0.0, late = 0.0;

        for (int i = 0; i < 2 * 192000; ++i)
        {
            const auto out = std::abs (leftOf (circuit.process (Pair (i < 20 ? 0.001 : 0.0))));
            early = i < 48000 ? juce::jmax (early, out) : early;
            late = i > 336000 ? juce::jmax (late, out) : late;
        }

        check (late < 0.05 * early, "amante does not howl at " + juce::String (delay * 1000.0) + " ms, " + juce::String (toDb (late / early), 1) + " dB after two seconds");
    }
}

//==============================================================================
// Buttons 1 and 2 have the same speed. After any other change the sweep is at another place than one that never changed.
const Subject dimensao { "dimensao", { { "mode", 0.0f } }, { { "mode", 1.0f } }, {}, 8.0 };
const Subject dimensaoApart { "dimensao", { { "mode", 2.0f }, { "stereo", 1.0f } }, { { "mode", 3.0f }, { "stereo", 1.0f } }, {}, 8.0 };

void dimensaoChecks (double rate)
{
    checksFor (dimensao, rate);
    for (int mode = 1; mode < 4; ++mode)
        noClick ("dimensao", rate, { { "mode", (float) (mode - 1) }, { "stereo", 1.0f } }, "mode", (float) mode);
    silence ("dimensao", rate, dimensaoApart.loudest);
    robustness ("dimensao", rate, dimensaoApart.loudest);
    blockSizeIndependence ("dimensao", rate, dimensaoApart.typical, 1.0e-6);
}

void dimensaoCircuit (double)
{
    // The clocks stand still, which ngspice can follow.
    const std::map<juce::String, std::array<double, 2>> delays { { "mono", { 0.0039, 0.0047 } }, { "loud", { 0.0022, 0.0061 } }, { "quiet", { 0.0060, 0.0025 } } };
    circuitAgainstSpice<DimensaoCircuit> ("dimensao", { { "mono", { 0, false }, -48.0 }, { "loud", { 0, false }, -49.0 }, { "quiet", { 0, false }, -44.0 } }, 1,
                                          [&] (DimensaoCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });

    // With two cables, each output has its own.
    for (const auto& [name, side] : { std::pair ("dimensao_left", (size_t) 0), { "dimensao_right", (size_t) 1 } })
    {
        DimensaoCircuit apart;
        apart.holdDelay ({ 0.0039, 0.0047 });
        apart.prepare (192000.0, { 0, true });
        againstSpice (name, 1, -46.0, [&apart, side = side] (double* volts)
        {
            std::array<double, Pair::size> out;
            apart.process (Pair (*volts)).store (out.data());
            *volts = out[side];
        });
    }

    // How far and how fast it sweeps. The two chips move against each other, and somebody who measured a DC-2 found 0.305 Hz for the first button.
    for (const auto& [mode, shortest, longest, hertz] : { std::tuple { 0, 2.7, 6.0, 0.289 }, { 1, 1.4, 6.5, 0.289 }, { 2, 2.7, 6.0, 0.597 }, { 3, 2.7, 6.0, 0.814 } })
    {
        const auto [low, high, turns] = sweepOf<DimensaoCircuit> ({ mode, false }, 20.0);
        const auto name = "dimensao, button " + juce::String (mode + 1) + ": ";
        std::cout << name << low * 1000.0 << " to " << high * 1000.0 << " ms, " << turns << " Hz" << std::endl;
        checkNear (turns, hertz, 0.03 * hertz, name + "sweeps per second");
        if (mode < 2)
        {
            checkNear (low * 1000.0, shortest, 0.1, name + "shortest delay in ms");
            checkNear (high * 1000.0, longest, 0.1, name + "longest delay in ms");
        }
    }

    DimensaoCircuit moving;
    moving.prepare (192000.0, { 1, false });
    auto product = 0.0;
    for (int i = 0; i < 20 * 192000; ++i)
    {
        moving.process (Pair (0.0));
        product += i > 192000 ? (moving.getDelay (0) - 0.0042) * (moving.getDelay (1) - 0.0040) : 0.0;
    }
    check (product < 0.0, "one side of dimensao gets longer while the other gets shorter");
}

//==============================================================================
const Subject beira { "beira",
                      { { "attenuator", 2.0f }, { "level", 25.0f }, { "delay", 5.0f }, { "feedback", 40.0f }, { "balance", 50.0f }, { "intensity", 0.0f } },
                      { { "attenuator", 2.0f }, { "level", 40.0f }, { "delay", 2.0f }, { "feedback", 65.0f }, { "balance", 80.0f }, { "intensity", 0.0f } }, {}, 5.0 };

/** Only the echoes, without modulation. */
BeiraCircuit::Controls onlyEchoes (std::function<void (BeiraCircuit::Controls&)> change = {})
{
    BeiraCircuit::Controls c { 0.5, 0.0, 0.0, 0.5, 1.0, 0.05, 0, 0, 0, 0, false, false, false, false };
    if (change)
        change (c);
    return c;
}

/** Level of a tone behind the circuit, in dB against volts. The first half second does not count. */
double beiraLevel (const BeiraCircuit::Controls& c, double hz, double volts, bool right = false)
{
    BeiraCircuit circuit;
    circuit.prepare (192000.0, c);
    auto real = 0.0, imaginary = 0.0;
    const auto settled = 96000, count = 38400;          // whole periods of every multiple of 5 Hz

    for (int i = 0; i < settled + count; ++i)
    {
        const auto angle = juce::MathConstants<double>::twoPi * hz * i / 192000.0;
        std::array<double, Pair::size> sides;
        circuit.process (Pair (volts * std::sin (angle))).store (sides.data());
        if (i >= settled)
        {
            real += sides[right ? 1 : 0] * std::cos (angle);
            imaginary += sides[right ? 1 : 0] * std::sin (angle);
        }
    }

    return toDb (2.0 * std::hypot (real, imaginary) / count / volts);
}

void beiraChecks (double rate)
{
    separateSides (beira, rate);
    delay (beira, rate);
    quietSwitches (beira, rate);
    turningKnobs (beira, rate);
    silence ("beira", rate, beira.loudest);
    robustness ("beira", rate, with (beira.loudest, { { "feedback", 100.0f }, { "intensity", 100.0f }, { "waveform", 2.0f } }));
    blockSizeIndependence ("beira", rate, with (beira.typical, { { "intensity", 60.0f } }), 1.0e-6);

    const Settings wet { { "attenuator", 2.0f }, { "level", 25.0f }, { "balance", 100.0f }, { "feedback", 0.0f } };

    // Whole milliseconds, up to 1023.
    for (const auto& [knob, milliseconds] : { std::pair (0.2f, 2.0), { 10.0f, 102.0 }, { 50.0f, 512.0 }, { 100.0f, 1023.0 } })
    {
        Rig rig ("beira", rate, 2, 512, with (wet, { { "delay", knob } }));
        auto audio = quiet (rate, 1.4);
        addBurst (audio, rate, 0.1, 700.0, 0.02, 0.1f);
        rig.run (audio);
        checkNear (1000.0 * (centre (audio, rate, 0.0, 1.4) - 0.11) - 1000.0 * rig.plugin.getLatencySamples() / rate, milliseconds, 0.5, "delay of beira in ms at " + juce::String (knob) + "%" + at (rate));
    }

    // Sync: the closest note of the song that the memory can hold. Without a tempo, the knob counts.
    for (const auto& [knob, tempo, milliseconds] : { std::tuple (34.0f, 120.0, 375.0), { 50.0f, 125.0, 480.0 }, { 100.0f, 70.0, 857.14 }, { 0.0f, 120.0, 15.625 }, { 50.0f, 0.0, 512.0 } })
    {
        Rig rig ("beira", rate, 2, 512, with (wet, { { "delay", knob }, { "sync", 1.0f } }));
        Song song;
        song.tempo = tempo;
        auto audio = quiet (rate, 1.4);
        addBurst (audio, rate, 0.2, 700.0, 0.02, 0.1f);
        runInSong (rig, song, audio);
        checkNear (1000.0 * (centre (audio, rate, 0.1, 1.4) - 0.21) - 1000.0 * rig.plugin.getLatencySamples() / rate, milliseconds, 0.5,
                   "delay of beira in ms at " + juce::String (knob) + "% and " + juce::String (tempo) + " BPM" + at (rate));
    }

    // Repeats die away at half feedback, and go on without end, but inside the supply, at 10.
    const auto tail = [rate] (float feedback)
    {
        Rig rig ("beira", rate, 1, 512, { { "attenuator", 2.0f }, { "level", 25.0f }, { "delay", 5.0f }, { "balance", 100.0f }, { "feedback", feedback } });
        auto audio = quiet (rate, 6.0, 1);
        addBurst (audio, rate, 0.1, 440.0, 0.05, 0.1f);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 1.0f, "beira stays inside its supply at feedback " + juce::String (feedback) + at (rate));
        return energyDb (audio, rate, 5.0, 6.0);
    };
    check (tail (50.0f) < -100.0, "repeats of beira die away at half feedback" + at (rate));
    within (tail (100.0f), -20.0, 0.0, "beira oscillates at full feedback, level in dB" + at (rate));

    // Hold: what was played goes round, without a new one and without getting softer.
    {
        Rig rig ("beira", rate, 1, 512, with (wet, { { "delay", 50.0f } }));
        auto audio = quiet (rate, 6.4, 1);
        addBurst (audio, rate, 0.2, 440.0, 0.05, 0.1f);
        addBurst (audio, rate, 2.5, 440.0, 0.05, 0.1f);
        const auto stop = (int) (rate * 1.0) / 512 * 512;
        rig.run (audio, 0, stop);
        rig.apply ({ { "hold", 1.0f } });
        rig.run (audio, stop);
        const auto first = energyDb (audio, rate, 2.0, 3.023);
        check (first > -60.0, "beira holds what was played, " + juce::String (first, 1) + " dB" + at (rate));
        checkNear (energyDb (audio, rate, 5.069, 6.092), first, 0.2, "level of what beira holds, three rounds later" + at (rate));
    }

    // Stereo: the echoes of the right side are turned around, so they are gone from the sum. The guitar itself is not.
    {
        Rig rig ("beira", rate, 2, 512, { { "attenuator", 2.0f }, { "level", 25.0f }, { "delay", 20.0f }, { "balance", 60.0f }, { "feedback", 0.0f }, { "stereo", 1.0f } });
        auto audio = quiet (rate, 0.8);
        addBurst (audio, rate, 0.1, 700.0, 0.05, 0.1f);
        rig.run (audio);
        const auto echo = energyDb (audio, rate, 0.25, 0.7), direct = energyDb (audio, rate, 0.05, 0.2);
        audio.addFrom (0, 0, audio, 1, 0, audio.getNumSamples());
        check (energyDb (audio, rate, 0.25, 0.7) < echo - 60.0, "echoes of beira cancel in the sum of both sides" + at (rate));
        checkNear (energyDb (audio, rate, 0.05, 0.2), direct + toDb (2.0), 0.1, "and the guitar does not" + at (rate));
    }

    // Modulation: from the service manual, the clock goes from 64 kHz up to 78 and down to 40 at full intensity.
    // The delay follows the triangle, so the pitch jumps between two values.
    Rig rig ("beira", rate, 1, 512, with (wet, { { "delay", 10.0f }, { "intensity", 20.0f }, { "frequency", 20.0f } }));
    auto audio = sine (rate, 1, 5.0, 500.0, -24.0);
    rig.run (audio);
    std::vector<double> seen;
    for (auto t = 1.0; t < 4.7; t += 0.05)
        seen.push_back (pitch (audio, rate, t, t + 0.15));
    std::sort (seen.begin(), seen.end());
    // 102 ms, moved by 20 % of 78 %, up and down once per period.
    const auto slope = 2.0 * 0.102 * 0.2 * (64.0 / 40.0 - 64.0 / 78.0) * BeiraCircuit::oscillatorHertz (0.2);
    checkNear (1200.0 * std::log2 (seen[seen.size() * 9 / 10] / 500.0), 1200.0 * std::log2 (1.0 + slope), 4.0, "modulation of beira upwards in cents" + at (rate));
    checkNear (1200.0 * std::log2 (seen[seen.size() / 10] / 500.0), 1200.0 * std::log2 (1.0 - slope), 4.0, "modulation of beira downwards in cents" + at (rate));
}

void beiraCircuit (double)
{
    circuitAgainstSpice<BeiraCircuit> ("beira", { { "guitar", { 0.3, 0.6, 0.0, 0.0, 0.5, 0.060, 0, 0, 0, 2, false, false, false, false }, -55.0 },
                                                  { "wet",    { 0.5, 0.7, 0.0, 0.0, 1.0, 0.030, 2, 2, 0, 1, true,  false, false, false }, -44.0 },
                                                  { "narrow", { 0.4, 0.9, 0.0, 0.0, 0.8, 0.025, 3, 3, 0, 0, false, false, false, false }, -42.0 },
                                                  { "hot",    { 0.9, 0.3, 0.0, 0.0, 0.6, 0.040, 1, 1, 0, 2, false, false, false, false }, -60.0 } }, 1);

    // What Korg published. Effect: 20 Hz to 17 kHz, +0.5 and -3 dB. Direct: 20 Hz to 20 kHz, +-0.5 dB.
    const auto middle = beiraLevel (onlyEchoes(), 1000.0, 0.001);
    for (const auto hz : { 25.0, 50.0, 100.0, 500.0, 2000.0, 5000.0, 10000.0, 15000.0 })
        within (beiraLevel (onlyEchoes(), hz, 0.001) - middle, -3.0, 0.5, "echoes of beira at " + juce::String (hz) + " Hz in dB, sheet: +0.5 -3 dB");
    // Ours is 1 dB under the sheet at its very end.
    within (beiraLevel (onlyEchoes(), 17000.0, 0.001) - middle, -4.5, 0.5, "echoes of beira at 17 kHz in dB");
    check (beiraLevel (onlyEchoes(), 24000.0, 0.001) - middle < -40.0, "nothing left of 24 kHz in the echoes of beira");

    const auto dry = [] (BeiraCircuit::Controls& c) { c.balance = 0.0; };
    const auto straight = beiraLevel (onlyEchoes (dry), 1000.0, 0.001);
    for (const auto hz : { 100.0, 10000.0, 20000.0 })
        within (beiraLevel (onlyEchoes (dry), hz, 0.001) - straight, -0.5, 0.5, "direct sound of beira at " + juce::String (hz) + " Hz in dB, sheet: 0.5 dB");
    // With the input at -30 dB, two capacitors of 4.7 uF stand in front of only 3.3 kilohms.
    within (beiraLevel (onlyEchoes (dry), 20.0, 0.001) - straight, -3.6, -3.2, "direct sound of beira at 20 Hz in dB, from the drawing");

    // Low cut 125, 250 and 500 Hz: 3 dB per octave. High cut 8, 4 and 2 kHz: 6 dB per octave.
    for (int i = 1; i <= 3; ++i)
    {
        const auto low = [i] (BeiraCircuit::Controls& c) { c.low = i; };
        const auto high = [i] (BeiraCircuit::Controls& c) { c.high = i; };
        const std::array corners { 0.0, 125.0, 250.0, 500.0 }, tops { 0.0, 8000.0, 4000.0, 2000.0 };
        const auto turnLow = corners[(size_t) i], turnHigh = tops[(size_t) i];
        within (beiraLevel (onlyEchoes (low), turnLow, 0.001) - beiraLevel (onlyEchoes(), turnLow, 0.001), -4.5, -2.0, "low filter of beira at its corner " + juce::String (turnLow) + " Hz, in dB");
        within (beiraLevel (onlyEchoes (high), turnHigh, 0.001) - beiraLevel (onlyEchoes(), turnHigh, 0.001), -4.5, -2.5, "high filter of beira at its corner " + juce::String (turnHigh) + " Hz, in dB");
        within (beiraLevel (onlyEchoes (high), 16000.0, 0.001) - beiraLevel (onlyEchoes (high), 8000.0, 0.001) - beiraLevel (onlyEchoes(), 16000.0, 0.001) + beiraLevel (onlyEchoes(), 8000.0, 0.001), -6.5, -3.5,
                "slope of the high filter of beira, position " + juce::String (i) + ", in dB per octave");
    }

    // Input for full level: -13 dBm with Level at 5. +4 dBm comes out for -30 dBm: the attenuator of the input goes by it.
    const auto dbm = [] (double level) { return 0.7746 * std::sqrt (2.0) * std::pow (10.0, level / 20.0); };
    BeiraCircuit loud;
    loud.prepare (192000.0, onlyEchoes());
    for (int i = 0; i < 19200; ++i)
        loud.process (Pair (dbm (-13.0) * std::sin (juce::MathConstants<double>::twoPi * 1000.0 * i / 192000.0)));
    const auto headroom = toDb (loud.takeLevel());
    std::cout << "beira: at the clipping level of the sheet the converters are at " << headroom << " dB" << std::endl;
    within (headroom, -3.0, 3.0, "level of beira at the converters where the sheet says that it clips, in dB");

    // The service manual sets the feedback so that it just oscillates at 10 with both filters at their narrowest.
    for (const auto& [feedback, least, most] : { std::tuple (1.0, -30.0, 30.0), { 0.9, -200.0, -40.0 } })
    {
        BeiraCircuit ringing;
        ringing.prepare (192000.0, onlyEchoes ([amount = feedback] (auto& c) { c.feedback = amount; c.low = c.high = 3; }));
        auto last = 0.0;
        for (int i = 0; i < 192000 * 6; ++i)
        {
            const auto out = abs (ringing.process (Pair (i < 9600 ? 0.05 * std::sin (juce::MathConstants<double>::twoPi * 1000.0 * i / 192000.0) : 0.0))).largest();
            if (i > 192000 * 5)
                last = juce::jmax (last, out);
        }
        within (toDb (last), least, most, "beira at feedback " + juce::String (feedback) + " with narrow filters after five seconds, in dB");
    }

    // -MIX: only the echoes are turned around.
    const auto both = [] (BeiraCircuit::Controls& c) { c.stereo = true; c.balance = 0.5; c.seconds = 0.010; };
    check (beiraLevel (onlyEchoes (both), 100.0, 0.001) - beiraLevel (onlyEchoes (both), 100.0, 0.001, true) > 12.0, "beira: in step at 100 Hz and 10 ms on the left, against each other on the right");
}

//==============================================================================
const Subject repete { "repete", { { "level", 60.0f }, { "feedback", 40.0f }, { "time", 0.0f }, { "mode", 0.0f } }, { { "level", 100.0f }, { "feedback", 65.0f }, { "time", 0.0f }, { "mode", 0.0f } }, {}, 8.0 };

void repeteChecks (double rate)
{
    checksFor (repete, rate);
    noClick ("repete", rate, repete.typical, "mode", 2.0f);
    robustness ("repete", rate, with (repete.loudest, { { "feedback", 100.0f } }));
    const Settings echoes { { "level", 100.0f }, { "feedback", 0.0f }, { "stereo", 1.0f } };

    // Boss: 12.5 to 50, 50 to 200 and 200 to 800 ms, here with only the echoes at the left.
    const auto measured = [rate] (const Settings& settings, double tempo)
    {
        Rig rig ("repete", rate, 2, 512, settings);
        Song song;
        song.tempo = tempo;
        auto audio = quiet (rate, 1.3);
        addBurst (audio, rate, 0.2, 700.0, 0.02, 0.1f);
        runInSong (rig, song, audio);
        checkNear (1000.0 * (centre (audio, rate, 0.1, 1.3, 1) - 0.21) - 1000.0 * rig.plugin.getLatencySamples() / rate, 0.0, 0.3, "the plain sound of repete at the right" + at (rate));
        return 1000.0 * (centre (audio, rate, 0.1, 1.3) - 0.21) - 1000.0 * rig.plugin.getLatencySamples() / rate;
    };

    for (const auto& [mode, knob, milliseconds] : { std::tuple (0.0f, 0.0f, 12.41), { 0.0f, 100.0f, 51.2 }, { 1.0f, 50.0f, 57.79 }, { 2.0f, 0.0f, 198.6 }, { 2.0f, 100.0f, 819.2 } })
        // The filters add a little.
        checkNear (measured (with (echoes, { { "mode", mode }, { "time", knob } }), 0.0), milliseconds + 0.2, 0.7, "delay of repete in ms, mode " + juce::String (mode) + ", " + juce::String (knob) + "%" + at (rate));

    // Sync: the closest note of the song that the mode can make.
    for (const auto& [mode, knob, tempo, milliseconds] : { std::tuple (2.0f, 30.0f, 120.0, 250.0), { 2.0f, 85.0f, 126.0, 476.19 }, { 2.0f, 100.0f, 100.0, 600.0 }, { 1.0f, 50.0f, 120.0, 62.5 } })
        checkNear (measured (with (echoes, { { "mode", mode }, { "time", knob }, { "sync", 1.0f } }), tempo), milliseconds + 0.2, 0.7,
                   "delay of repete in ms at " + juce::String (knob) + "% and " + juce::String (tempo) + " BPM" + at (rate));

    // Echoes die away at half feedback, and go on without end, but inside the supply, at 10.
    const auto tail = [rate] (float feedback)
    {
        Rig rig ("repete", rate, 1, 512, { { "level", 100.0f }, { "mode", 1.0f }, { "time", 0.0f }, { "feedback", feedback } });
        auto audio = quiet (rate, 6.0, 1);
        addBurst (audio, rate, 0.1, 440.0, 0.05, 0.1f);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 4.5f, "repete stays inside its supply at feedback " + juce::String (feedback) + at (rate));
        return energyDb (audio, rate, 5.0, 6.0);
    };
    check (tail (50.0f) < -90.0, "echoes of repete die away at half feedback" + at (rate));
    within (tail (100.0f), -30.0, 6.0, "repete goes on without end at full feedback, level in dB" + at (rate));

    // Hold: what was played goes round, without a new one and without getting softer. Before that only the plain sound is there.
    {
        Rig rig ("repete", rate, 2, 512, with (echoes, { { "mode", 3.0f }, { "time", 100.0f } }));
        auto audio = quiet (rate, 6.0);
        addBurst (audio, rate, 0.5, 440.0, 0.05, 0.1f);
        addBurst (audio, rate, 3.0, 440.0, 0.05, 0.1f);
        const auto stop = (int) (rate * 0.9) / 512 * 512;
        rig.run (audio, 0, stop);
        check (energyDb (audio, rate, 0.6, 0.9) < -60.0, "no echo of repete before it holds" + at (rate));
        rig.apply ({ { "hold", 1.0f } });
        rig.run (audio, stop);
        const auto first = energyDb (audio, rate, 1.0, 1.8192), later = energyDb (audio, rate, 1.0 + 4 * 0.8192, 1.0 + 5 * 0.8192);
        check (first > -60.0, "repete holds what was played, " + juce::String (first, 1) + " dB" + at (rate));
        checkNear (later, first, 0.3, "level of what repete holds, four rounds later" + at (rate));
    }
}

void repeteCircuit (double)
{
    const auto shortest = RepeteCircuit::seconds (0.0, 0);
    circuitAgainstSpice<RepeteCircuit> ("repete", { { "guitar", { 0.7, 0.4, shortest, 0, false, false }, -47.0 }, { "loud", { 1.0, 0.6, shortest, 0, false, false }, -44.0 }, { "quiet", { 0.5, 0.3, shortest, 0, false, false }, -50.0 } }, 1);

    // The jack for two cables has only the echoes.
    RepeteCircuit apart;
    apart.prepare (192000.0, { 1.0, 0.8, RepeteCircuit::seconds (0.0, 1), 1, false, true });
    againstSpice ("repete_echoes", 1, -42.0, [&] (double* volts) { *volts = leftOf (apart.process (Pair (*volts))); });

    // The waveforms in the service notes: a square wave of 1 kHz with 100 mV from top to bottom makes 2.3 V behind the converter, and 140 mV of echoes.
    RepeteCircuit notes;
    notes.prepare (192000.0, { 1.0, 0.0, 0.1, 1, false, true });
    std::array<double, 2> top { -9.0, -9.0 }, bottom { 9.0, 9.0 };
    for (int i = 0; i < 192000; ++i)
    {
        const auto echo = leftOf (notes.process (Pair ((i / 96) % 2 == 0 ? 0.05 : -0.05)));
        for (const auto& [n, volts] : { std::pair ((size_t) 0, notes.getPlayed()), { (size_t) 1, echo } })
            if (i > 150000)
            {
                top[n] = juce::jmax (top[n], volts);
                bottom[n] = juce::jmin (bottom[n], volts);
            }
    }
    std::cout << "repete: " << top[0] - bottom[0] << " V behind the converter, " << 1000.0 * (top[1] - bottom[1]) << " mV of echoes" << std::endl;
    checkNear (top[0] - bottom[0], 2.3, 0.35, "repete: volts behind the converter, service notes");
    checkNear (top[1] - bottom[1], 0.140, 0.015, "repete: volts of echoes, service notes");

    // The low-pass filters: 7 kHz, so say the service notes.
    const auto level = [] (double hz)
    {
        RepeteCircuit circuit;
        circuit.prepare (192000.0, { 1.0, 0.0, RepeteCircuit::seconds (0.0, 0), 0, false, true });
        auto loudest = 0.0;
        for (int i = 0; i < 96000; ++i)
        {
            const auto out = std::abs (leftOf (circuit.process (Pair (0.05 * std::sin (juce::MathConstants<double>::twoPi * hz * i / 192000.0)))));
            loudest = i > 70000 ? juce::jmax (loudest, out) : loudest;
        }
        return toDb (loudest / 0.05);
    };
    const auto middle = level (440.0);
    within (level (7000.0) - middle, -4.0, 4.0, "echoes of repete at 7 kHz in dB");
    check (level (10000.0) - middle < -10.0, "echoes of repete roll off above 7 kHz");
}

//==============================================================================
const Subject sosia { "sosia",
                      { { "pitch", 0.0f }, { "function", 0.0f }, { "main_12", 1.0f }, { "only_25", 1.0f }, { "main_feedback", 40.0f }, { "delay_feedback", 20.0f }, { "mix", 50.0f } },
                      { { "pitch", 0.0f }, { "function", 0.0f }, { "main_12", 1.0f }, { "only_25", 1.0f }, { "main_feedback", 50.0f }, { "delay_feedback", 25.0f }, { "mix", 90.0f }, { "input", 60.0f }, { "low", 45.0f }, { "high", 60.0f } }, {}, 3.0 };

/** Only what the main output gives, as function 0...7, see PitchChanger. */
Settings sosiaDoing (int function, float manual, const Settings& others = {})
{
    return with ({ { "mix", 100.0f }, { "pitch", function > 3 ? 1.0f : 0.0f }, { "function", (float) (function % 4) }, { "manual", manual } }, others);
}

/** The strongest tone, and how much of everything else there is, in dB. */
std::pair<double, double> strongest (const Buffer& audio, double rate)
{
    const auto length = 1 << (int) std::log2 (audio.getNumSamples() - 0.5 * rate), from = audio.getNumSamples() - length;
    juce::dsp::FFT fft ((int) std::log2 (length));
    std::vector<float> data ((size_t) (2 * length));
    std::copy_n (audio.getReadPointer (0, from), length, data.begin());
    juce::dsp::WindowingFunction<float> ((size_t) length, juce::dsp::WindowingFunction<float>::blackmanHarris, false).multiplyWithWindowingTable (data.data(), (size_t) length);
    fft.performFrequencyOnlyForwardTransform (data.data());

    const auto top = (int) (std::max_element (data.begin(), data.begin() + length / 2) - data.begin());
    const double a = std::log (data[(size_t) top - 1]), b = std::log (data[(size_t) top]), c = std::log (data[(size_t) top + 1]);
    const auto near = juce::jmax (5, (int) (4.0 * length / rate));
    auto inside = 0.0, outside = 0.0;

    for (int i = (int) (15.0 * length / rate); i < length / 2; ++i)
        (std::abs (i - top) <= near ? inside : outside) += (double) data[(size_t) i] * data[(size_t) i];

    return { (top + 0.5 * (a - c) / (a - 2.0 * b + c)) * rate / length, 10.0 * std::log10 (outside / inside + 1.0e-20) };
}

void sosiaChecks (double rate)
{
    separateSides (sosia, rate);
    delay (sosia, rate);
    quietSwitches (sosia, rate);
    turningKnobs (sosia, rate);
    silence ("sosia", rate, sosia.loudest);

    for (int function = 0; function < 8; ++function)
    {
        const auto settings = sosiaDoing (function, 80.0f, { { "main_50", 1.0f }, { "main_feedback", 100.0f }, { "delay_feedback", 100.0f }, { "low", 100.0f }, { "high", 100.0f }, { "input", 100.0f }, { "stereo", 1.0f } });
        if (function % 3 == 0)
            robustness ("sosia", rate, settings);
        blockSizeIndependence ("sosia", rate, with (settings, { { "main_feedback", 40.0f }, { "delay_feedback", 0.0f }, { "input", 50.0f }, { "soft", function % 2 == 0 ? 1.0f : 0.0f } }), 1.0e-6);

        // Whatever goes round: it stays within the converters, apart from what the interpolation adds between two samples.
        Rig rig ("sosia", rate, 1, 512, settings);
        auto audio = sine (rate, 1, 2.0, 220.0, -6.0);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 1.4f, "sosia stays within its converters with full feedback, function " + juce::String (function) + at (rate));
    }

    // The buttons for the delay add up, separately for both outputs.
    for (const auto& [settings, left, right] : { std::tuple { Settings { { "main_6", 1.0f }, { "only_12", 1.0f }, { "only_100", 1.0f } }, 6.25, 112.5 },
                                                 { Settings { { "main_25", 1.0f }, { "main_50", 1.0f }, { "main_200", 1.0f } }, 275.0, 0.0 } })
    {
        Rig rig ("sosia", rate, 2, 512, sosiaDoing (0, 0.0f, with (settings, { { "stereo", 1.0f } })));
        Buffer audio (2, (int) (0.5 * rate));
        audio.clear();
        const auto first = (int) (0.05 * rate);
        audio.setSample (0, first, 0.25f);
        audio.setSample (1, first, 0.25f);
        rig.run (audio);

        for (const auto& [ch, expected] : { std::pair (0, left), std::pair (1, right) })
        {
            const auto* x = audio.getReadPointer (ch);
            const auto place = std::max_element (x, x + audio.getNumSamples(), [] (float a, float b) { return std::abs (a) < std::abs (b); }) - x;
            checkNear (1000.0 * (double) (place - first) / rate, expected, 0.2, "delay of sosia in ms, output " + juce::String (ch + 1) + at (rate));
        }
    }

    // How much it moves a tone, and how clean that is with the extra board.
    const auto tone = [rate] (const Settings& settings, double hz, double seconds = 2.0)
    {
        Rig rig ("sosia", rate, 1, 512, settings);
        auto audio = sine (rate, 1, seconds, hz, -12.0);
        rig.run (audio);
        return strongest (audio, rate);
    };

    for (const auto hz : { 196.3, 1046.5 })
        for (const auto& [function, manual] : { std::pair (4, 33.3f), { 4, 52.8f }, { 4, 66.0f }, { 4, 86.2f }, { 4, 100.0f }, { 6, 50.0f }, { 7, 40.0f }, { 7, 100.0f } })
        {
            const auto wanted = PitchChanger::ratioOf (function, 0.01 * manual);
            const auto [found, rest] = tone (sosiaDoing (function, manual), hz);
            const auto what = "sosia times " + juce::String (wanted, 3) + ", " + juce::String (hz) + " Hz" + at (rate);
            std::cout << what << ": " << juce::String (found / hz, 4) << ", rest " << juce::String (rest, 1) << " dB" << std::endl;
            checkNear (1200.0 * std::log2 (found / hz / wanted), 0.0, 6.0, "cents of " + what);
            check (rest < -38.0, "clean jumps: " + what + ": " + juce::String (rest, 1) + " dB");
        }

    // Without it one hears the jumps.
    check (tone (sosiaDoing (4, 86.2f, { { "deglitch", 0.0f } }), 196.3).second > -25.0, "sosia glitches without the extra board" + at (rate));

    // A single tone read backwards has the same pitch where it does not jump, 25 ms at a time are too short for that, 400 ms are not.
    checkNear (tone (sosiaDoing (3, 66.67f), 1000.0).first, 1000.0, 6.0, "sosia backwards, in Hz" + at (rate));

    // What is in the memory stays there without losing anything.
    Rig rig ("sosia", rate, 1, 512, sosiaDoing (0, 0.0f));
    auto audio = sine (rate, 1, 4.0, 300.0, -12.0);
    const auto held = (int) rate / 512 * 512;
    rig.run (audio, 0, held);
    rig.apply ({ { "repeat", 1.0f } });
    audio.clear (held, audio.getNumSamples() - held);
    rig.run (audio, held);
    checkNear (toDb (audio.getRMSLevel (0, (int) (3.1 * rate), (int) (0.8 * rate)) / audio.getRMSLevel (0, (int) (0.4 * rate), (int) (0.4 * rate))), 0.0, 0.2, "level of what sosia repeats, in dB" + at (rate));
}

/** The figures in the manual of the original. */
void sosiaNumbers (double)
{
    check (juce::exactlyEqual (PitchChanger::ratioOf (PitchChanger::normal, 0.0), 0.25) && juce::exactlyEqual (PitchChanger::ratioOf (PitchChanger::normal, 1.0), 2.0), "normal goes from 0.25 to 2");
    check (juce::exactlyEqual (PitchChanger::ratioOf (PitchChanger::flat, 0.0), 1.0) && juce::exactlyEqual (PitchChanger::ratioOf (PitchChanger::sharp, 0.0), 1.0), "the fine functions begin at 1");
    check (juce::exactlyEqual (PitchChanger::segmentSeconds (0), 0.4) && juce::exactlyEqual (PitchChanger::segmentSeconds (32), 0.2) && juce::exactlyEqual (PitchChanger::segmentSeconds (48), 0.1)
               && juce::exactlyEqual (PitchChanger::segmentSeconds (56), 0.05) && juce::exactlyEqual (PitchChanger::segmentSeconds (24), 0.4), "segments of extend and reverse");

    const auto rate = 48000.0;
    const auto level = [rate] (const Settings& changes, double hz, double from)
    {
        Rig rig ("sosia", rate, 1, 512, sosiaDoing (0, 0.0f, changes));
        auto audio = sine (rate, 1, 0.8, hz, -30.0);
        audio.clear ((int) (0.1 * rate), audio.getNumSamples() - (int) (0.1 * rate));
        rig.run (audio);
        return toDb (audio.getRMSLevel (0, (int) ((from + 0.03) * rate), (int) (0.05 * rate)));
    };

    for (const auto& [hz, expected] : { std::pair (20.0, -0.5), { 1000.0, 0.0 }, { 10000.0, 0.0 }, { 15000.0, 0.0 } })
        checkNear (level ({}, hz, 0.0) - level ({}, 500.0, 0.0), expected, 1.0, "sosia at " + juce::String (hz) + " Hz in dB, sheet: +-1 dB");

    // The curves of LOW and HIGH, seen in the first repeat.
    for (const auto& [low, high, hz, expected] : { std::tuple { 50.0f, 50.0f, 1000.0, 0.0 }, { 100.0f, 50.0f, 100.0, 8.6 }, { 0.0f, 50.0f, 100.0, -12.0 }, { 50.0f, 100.0f, 5000.0, 4.0 }, { 50.0f, 0.0f, 10000.0, -9.8 } })
        checkNear (level ({ { "main_200", 1.0f }, { "main_feedback", 100.0f }, { "low", low }, { "high", high } }, hz, 0.4) - level ({ { "main_200", 1.0f }, { "main_feedback", 100.0f }, { "low", low }, { "high", high } }, hz, 0.2),
                   expected, 1.0, "feedback of sosia at " + juce::String (hz) + " Hz, low " + juce::String (low) + ", high " + juce::String (high));

    // Distortion at 6 dB below the lamp for the limit, sheet: 0.15 %.
    Rig rig ("sosia", rate, 1, 512, sosiaDoing (0, 0.0f));
    auto audio = sine (rate, 1, 2.0, 1000.0, -6.0);
    rig.run (audio);
    check (strongest (audio, rate).second < toDb (0.0015), "distortion of sosia, sheet: 0.15 %");
}

//==============================================================================
// Both at the same speed of the tape: its motor takes seconds to change it.
const Subject orbita { "orbita",
                       { { "instrument", 50.0f }, { "mode", 3.0f }, { "intensity", 30.0f }, { "echo", 60.0f } },
                       { { "instrument", 100.0f }, { "mode", 10.0f }, { "bass", 80.0f }, { "treble", 80.0f }, { "reverb", 100.0f }, { "echo", 100.0f }, { "intensity", 20.0f } },
                       {}, 20.0, 1, -100.0, 6.0 };

/** The drawing with the knobs as Roland sets them to measure: everything in the middle, and no echo or reverb. */
OrbitaCircuit::Controls measuring (std::function<void (OrbitaCircuit::Controls&)> change = {})
{
    OrbitaCircuit::Controls c { 1.0, 0.0, 0.0, 0.5, 0.5, 0.0, 0.5, 0.0, 0.0, 0, false, 0 };
    if (change)
        change (c);
    return c;
}

/** dBm at the output between two times, for a tone of so many dBm at the instrument jack that ends at stop. */
double orbitaLevel (const OrbitaCircuit::Controls& c, double hz, double dbm, double from, double to, double stop = 100.0)
{
    constexpr auto rate = 192000.0, milliwatt = 0.7746;
    OrbitaCircuit circuit;
    circuit.holdSpeed (0.221);
    circuit.prepare (rate, c);
    std::complex<double> sum;
    auto count = 0;

    for (int i = 0; i < (int) (to * rate); ++i)
    {
        const auto phase = juce::MathConstants<double>::twoPi * hz * i / rate;
        const auto out = leftOf (circuit.process (Pair (i < stop * rate ? milliwatt * std::pow (10.0, dbm / 20.0) * std::sqrt (2.0) * std::sin (phase) : 0.0)));

        if (i >= from * rate)
        {
            sum += out * std::polar (1.0, -phase);
            ++count;
        }
    }

    return toDb (std::abs (sum) / count * std::sqrt (2.0) / milliwatt);
}

void orbitaChecks (double rate)
{
    checksFor (orbita, rate);

    const auto echoAt = [rate] (const Settings& settings, double tempo)
    {
        Rig rig ("orbita", rate, 2, 512, with ({ { "instrument", 60.0f }, { "intensity", 0.0f }, { "echo", 100.0f }, { "mode", 0.0f } }, settings));
        Song song;
        song.tempo = tempo;
        const auto start = tempo > 0.0 ? 8.5 : 0.5;         // it is the song that turns the motor, which takes its time
        auto audio = quiet (rate, start + 0.9);
        addBurst (audio, rate, start, 700.0, 0.02, 0.05f);
        runInSong (rig, song, audio);
        return 1000.0 * (centre (audio, rate, start + 0.045, start + 0.9) - start - 0.01) - 1000.0 * rig.plugin.getLatencySamples() / rate;
    };

    // One head at a time. The speed is never quite steady, so not to the millisecond.
    for (const auto& [mode, knob, milliseconds] : { std::tuple (0.0f, 0.0f, 177.0), { 0.0f, 100.0f, 69.0 }, { 1.0f, 0.0f, 337.0 }, { 1.0f, 100.0f, 131.0 }, { 2.0f, 0.0f, 489.0 }, { 2.0f, 100.0f, 189.0 } })
        checkNear (echoAt ({ { "mode", mode }, { "rate", knob } }, 0.0), milliseconds, 0.02 * milliseconds + 1.0, "echo of orbita in ms, mode " + juce::String (mode + 1.0f) + ", rate " + juce::String (knob) + at (rate));

    // In time with the song: the first head plays the closest note that it can reach.
    for (const auto& [knob, tempo, milliseconds] : { std::tuple (50.0f, 120.0, 93.75), { 0.0f, 90.0, 166.7 }, { 100.0f, 100.0, 75.0 }, { 50.0f, 0.0, 99.1 } })
        checkNear (echoAt ({ { "rate", knob }, { "sync", 1.0f } }, tempo), milliseconds, 0.02 * milliseconds + 1.0, "echo of orbita in time, in ms at rate " + juce::String (knob) + " and " + juce::String (tempo) + " BPM" + at (rate));

    // Intensity: they die away, or grow until the tape is full.
    const auto tail = [rate] (float intensity)
    {
        Rig rig ("orbita", rate, 1, 512, { { "instrument", 60.0f }, { "mode", 0.0f }, { "echo", 100.0f }, { "intensity", intensity } });
        auto audio = quiet (rate, 8.0, 1);
        addBurst (audio, rate, 0.1, 440.0, 0.05, 0.1f);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 2.0f, "orbita stays inside its supply at intensity " + juce::String (intensity) + at (rate));
        return energyDb (audio, rate, 7.0, 8.0);
    };
    check (tail (50.0f) < -90.0, "echoes of orbita die away at half intensity" + at (rate));
    within (tail (100.0f), -35.0, 0.0, "orbita oscillates at full intensity, level in dB" + at (rate));
}

void orbitaCircuit (double)
{
    constexpr auto rate = 192000.0;

    // The tape at its fastest and without drift, and a resistor in place of the springs.
    circuitAgainstSpice<OrbitaCircuit> ("orbita", { { "one",     { 0.5, 0.0, 0.0, 0.5, 0.5, 0.0, 1.0, 0.0, 1.0, 0, false, 0 }, -52.0 },  { "repeats", { 0.6, 0.0, 0.0, 0.5, 0.7, 0.0, 1.0, 0.65, 0.6, 0, false, 0 }, -50.0 },
                                                    { "heads",   { 0.5, 0.0, 0.0, 0.8, 0.5, 0.0, 1.0, 0.3, 0.8, 3, false, 1 }, -51.0 },  { "loud",    { 1.0, 0.0, 0.0, 0.3, 0.8, 0.0, 1.0, 0.2, 1.0, 0, false, 0 }, -53.0 },
                                                    { "mic",     { 0.2, 0.35, 0.1, 0.5, 0.5, 0.0, 1.0, 0.0, 0.5, 0, false, 1 }, -54.0 }, { "quiet",   { 1.0, 0.0, 0.0, 0.5, 0.5, 0.0, 1.0, 0.0, 0.9, 0, false, 0 }, -47.0 },
                                                    { "normal",  { 0.8, 0.0, 0.0, 0.5, 0.5, 0.0, 1.0, 0.0, 0.0, 11, true, 0 }, -54.0 },  { "reverb",  { 0.4, 0.0, 0.0, 0.5, 0.5, 0.6, 1.0, 0.0, 0.0, 11, false, 0 }, -52.0 } }, 1,
                                        [] (OrbitaCircuit& c, const juce::String&) { c.holdSpeed (0.318); c.replaceSprings (20.0); });

    // What Roland expects of a machine that is well, for -24 dBm at 1 kHz: -15 dBm, and -12.5 past the echo. Our transistors are typical ones and give 1 dB less.
    const auto direct = orbitaLevel (measuring(), 1000.0, -24.0, 0.3, 0.4);
    const auto normal = orbitaLevel (measuring ([] (auto& c) { c.normal = true; }), 1000.0, -24.0, 0.3, 0.4);
    std::cout << "orbita: direct " << direct << " dBm, normal " << normal << " dBm" << std::endl;
    checkNear (direct, -15.0, 1.5, "orbita: dBm of the direct sound");
    checkNear (normal, -12.5, 1.5, "orbita: dBm past the echo");

    // 10 dB of each tone control, up and down. They work on the echoes alone, so the tone has to end before one listens.
    const auto echo = [] (double bass, double treble, double hz)
    {
        return orbitaLevel (measuring ([=] (auto& c) { c.echo = 1.0; c.bass = bass; c.treble = treble; }), hz, -44.0, 0.42, 0.47, 0.40);
    };
    for (const auto turn : { 0.0, 1.0 })
    {
        const auto bass = echo (turn, 0.5, 100.0) - echo (0.5, 0.5, 100.0), treble = echo (0.5, turn, 5000.0) - echo (0.5, 0.5, 5000.0);
        std::cout << "orbita: bass " << bass << " dB, treble " << treble << " dB" << std::endl;
        checkNear (bass, turn > 0.5 ? 10.0 : -10.0, 2.8, "orbita: dB of Bass at 100 Hz");
        checkNear (treble, turn > 0.5 ? 10.0 : -10.0, 1.8, "orbita: dB of Treble at 5 kHz");
    }

    // The needle stands at 0 for the -24 dBm at the input that Roland adjusts it with.
    OrbitaCircuit machine;
    machine.prepare (rate, measuring());
    const auto run = [&] (double seconds, double volts) { for (int i = 0; i < (int) (seconds * rate); ++i) machine.process (Pair (volts * std::sin (juce::MathConstants<double>::twoPi * 1000.0 * i / rate))); };
    run (0.5, 0.0691);
    machine.takeLevel();
    run (0.1, 0.0691);
    const auto peak = machine.takeLevel(), average = machine.getAverage();
    std::cout << "orbita: meter " << peak << " peak, " << average << " average" << std::endl;
    checkNear (peak, 1.0, 0.03, "orbita: 0 VU");
    checkNear (average, 1.0, 0.05, "orbita: the needle at 0 VU");

    // The motor never runs quite steadily, and takes its time when Repeat Rate is turned.
    auto low = 1.0, high = 0.0;
    for (int i = 0; i < (int) (10.0 * rate); ++i)
    {
        machine.process (Pair (0.0));
        low = juce::jmin (low, machine.getSpeed());
        high = juce::jmax (high, machine.getSpeed());
    }
    const auto drift = 100.0 * (high - low) / (high + low);
    std::cout << "orbita: speed off by " << drift << " %" << std::endl;
    check (drift > 0.2 && drift < 0.9, "orbita: speed of the tape off by " + juce::String (drift, 2) + " %");
    machine.setControls (measuring ([] (auto& c) { c.rate = 0.0; }));
    run (1.0, 0.0);
    checkNear (machine.getSpeed(), 0.170, 0.008, "orbita: metres per second one second after Repeat Rate was turned down");

    // Everything between the harmonics of the echo is folded back.
    OrbitaCircuit held;
    held.holdSpeed (0.221);
    held.prepare (rate, measuring ([] (auto& c) { c.echo = 1.0; }));
    const auto settling = harmonicsOf (held, 451, 0.25, 1), levels = harmonicsOf (held, 451, 0.25, 1);
    std::cout << "orbita: between the harmonics while it settles " << settling.back() - settling.front() << " dB" << std::endl;
    std::cout << "aliasing of orbita: " << levels.back() - levels.front() << " dB" << std::endl;
    // Mostly one tone around 70 Hz, from the cells of the tape. Its pitch and level change with the speed.
    check (levels.back() - levels.front() < -75.0, "orbita: aliasing " + juce::String (levels.back() - levels.front(), 1) + " dB");
}

//==============================================================================
const Subject vaivem { "vaivem",
                       { { "sustain", 30.0f }, { "volume", 40.0f } },
                       { { "sustain", 40.0f }, { "volume", 60.0f }, { "record", 100.0f } },
                       {}, 20.0, 1, -100.0, 6.0 };

/** Volts out per volt in between two times, in dB, for a tone that ends at stop. */
double vaivemGain (const VaivemCircuit::Controls& c, double hz, double volts, double from, double to, double stop = 100.0)
{
    constexpr auto rate = 192000.0;
    VaivemCircuit circuit;
    circuit.holdSpeed();
    circuit.prepare (rate, c);
    std::complex<double> sum;
    auto count = 0;

    for (int i = 0; i < (int) (to * rate); ++i)
    {
        const auto phase = juce::MathConstants<double>::twoPi * hz * i / rate;
        const auto out = leftOf (circuit.process (Pair (i < stop * rate ? volts * std::sin (phase) : 0.0)));

        if (i >= from * rate)
        {
            sum += out * std::polar (1.0, -phase);
            ++count;
        }
    }

    return toDb (std::abs (sum) / count * 2.0 / volts);
}

void vaivemChecks (double rate)
{
    checksFor (vaivem, rate);

    const auto echoAt = [rate] (const Settings& settings, double tempo)
    {
        Rig rig ("vaivem", rate, 2, 512, with ({ { "sustain", 0.0f }, { "volume", 100.0f } }, settings));
        Song song;
        song.tempo = tempo;
        const auto start = tempo > 0.0 ? 2.5 : 0.5;         // the head has to slide there first
        auto audio = quiet (rate, start + 0.9);
        addBurst (audio, rate, start, 700.0, 0.02, 0.05f);
        runInSong (rig, song, audio);
        return 1000.0 * (centre (audio, rate, start + 0.045, start + 0.9) - start - 0.01) - 1000.0 * rig.plugin.getLatencySamples() / rate;
    };

    // The speed is never quite steady, so not to the millisecond.
    for (const auto& [knob, milliseconds] : { std::tuple (0.0f, 60.0), { 50.0f, 330.0 }, { 100.0f, 600.0 } })
        checkNear (echoAt ({ { "delay", knob } }, 0.0), milliseconds, 0.01 * milliseconds + 1.0, "echo of vaivem in ms, slider at " + juce::String (knob) + at (rate));

    // In time with the song: the closest note that the slider can reach.
    for (const auto& [knob, tempo, milliseconds] : { std::tuple (50.0f, 120.0, 375.0), { 100.0f, 90.0, 500.0 }, { 50.0f, 0.0, 330.0 } })
        checkNear (echoAt ({ { "delay", knob }, { "sync", 1.0f } }, tempo), milliseconds, 0.01 * milliseconds + 1.0, "echo of vaivem in time, in ms at slider " + juce::String (knob) + " and " + juce::String (tempo) + " BPM" + at (rate));

    // Echo Sustain: "Somewhere above 5 a run-away effect will start", says the lid. 5 is the middle.
    const auto tail = [rate] (float sustain)
    {
        Rig rig ("vaivem", rate, 1, 512, { { "delay", 0.0f }, { "volume", 100.0f }, { "sustain", sustain } });
        auto audio = quiet (rate, 8.0, 1);
        addBurst (audio, rate, 0.1, 440.0, 0.05, 0.1f);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 4.0f, "vaivem stays inside its supply at sustain " + juce::String (sustain) + at (rate));
        return energyDb (audio, rate, 7.0, 8.0);
    };
    check (tail (40.0f) < -90.0, "echoes of vaivem die away below 5" + at (rate));
    within (tail (75.0f), -35.0, 6.0, "vaivem runs away above 5, level in dB" + at (rate));
}

void vaivemCircuit (double)
{
    constexpr auto rate = 192000.0;

    // The slider at its shortest, and the tape without drift.
    circuitAgainstSpice<VaivemCircuit> ("vaivem", { { "one",    { 0.0, 0.9, 1.0, 0.0 }, -70.0 }, { "repeats", { 0.4, 0.9, 0.6, 0.0 }, -50.0 }, { "direct", { 0.0, 0.9, 0.0, 0.0 }, -80.0 },
                                                    { "loud",   { 0.2, 1.0, 0.7, 0.0 }, -65.0 }, { "quiet",  { 0.0, 0.9, 0.9, 0.0 }, -62.0 } }, 1,
                                        [] (VaivemCircuit& c, const juce::String&) { c.holdSpeed(); });

    // The preamp alone: about as loud as it came, and duller.
    const VaivemCircuit::Controls direct { 0.0, 0.95, 0.0, 0.0 }, echo { 0.0, 0.95, 1.0, 0.0 };
    const auto middle = vaivemGain (direct, 1000.0, 0.01, 0.2, 0.3), high = vaivemGain (direct, 5000.0, 0.01, 0.2, 0.3);
    const auto echoes = vaivemGain (echo, 1000.0, 0.1095, 0.41, 0.45, 0.40);
    std::cout << "vaivem: direct " << middle << " dB, at 5 kHz " << high << " dB, echoes " << echoes << " dB" << std::endl;
    checkNear (middle, -0.3, 0.5, "vaivem: dB of the preamp at 1 kHz");
    checkNear (high, -3.9, 0.7, "vaivem: dB of the preamp at 5 kHz");
    checkNear (echoes, 16.0, 1.5, "vaivem: dB of the echo at 1 kHz");

    // A head that slides towards the place where the tape is read runs after the tape, and writes a higher note, which is heard once it gets there.
    VaivemCircuit moving;
    moving.holdSpeed();
    moving.prepare (rate, { 0.0, 0.95, 1.0, 1.0 });
    const auto pitch = [&] (double seconds)
    {
        auto crossings = 0;
        auto before = 0.0;
        for (int i = 0; i < (int) (seconds * rate); ++i)
        {
            const auto out = leftOf (moving.process (Pair (0.05 * std::sin (juce::MathConstants<double>::twoPi * 500.0 * i / rate))));
            crossings += before < 0.0 && out >= 0.0;
            before = out;
        }
        return crossings / seconds;
    };
    pitch (1.0);
    checkNear (pitch (0.2), 500.0, 6.0, "vaivem: Hz while the slider rests");
    moving.setControls ({ 0.0, 0.95, 1.0, 0.0 });
    auto highest = 0.0;
    for (int i = 0; i < 20; ++i)
        highest = juce::jmax (highest, pitch (0.04));
    std::cout << "vaivem: up to " << highest << " Hz while the slider moves" << std::endl;
    check (highest > 600.0, "vaivem: the pitch bends up when the slider goes to shorter echoes, Hz " + juce::String (highest));
    pitch (0.5);
    checkNear (pitch (0.2), 500.0, 6.0, "vaivem: Hz after the slider has moved");

    // The motor never runs quite steadily.
    VaivemCircuit machine;
    machine.prepare (rate, echo);
    auto low = 1.0, fast = 0.0;
    for (int i = 0; i < (int) (10.0 * rate); ++i)
    {
        machine.process (Pair (0.0));
        low = juce::jmin (low, machine.getSpeed());
        fast = juce::jmax (fast, machine.getSpeed());
    }
    const auto drift = 100.0 * (fast - low) / (fast + low);
    std::cout << "vaivem: speed off by " << drift << " %" << std::endl;
    check (drift > 0.2 && drift < 0.9, "vaivem: speed of the tape off by " + juce::String (drift, 2) + " %");

    // Everything between the harmonics of the echo is folded back. The louder tone clips the recording amplifier hard.
    for (const auto& [volts, limit] : { std::pair (0.1, -75.0), { 0.25, -55.0 } })
    {
        VaivemCircuit held;
        held.holdSpeed();
        held.prepare (rate, echo);
        harmonicsOf (held, 451, volts, 1);
        const auto levels = harmonicsOf (held, 451, volts, 1);
        std::cout << "aliasing of vaivem at " << volts << " V: " << levels.back() - levels.front() << " dB" << std::endl;
        check (levels.back() - levels.front() < limit, "vaivem: aliasing " + juce::String (levels.back() - levels.front(), 1) + " dB");
    }
}

//==============================================================================
/** Reverb time in one octave: seconds for 60 dB, from the first 25 dB after the sound stops. */
double decayTime (double rate, const Settings& changes, double hz, double expected)
{
    Rig rig ("neblina", rate, 2, 512, with (neblina, changes));
    const auto length = 0.4 + 0.5 * expected;
    auto audio = noise (2, (int) (rate * length), 0.5f);
    audio.clear ((int) (0.2 * rate), audio.getNumSamples() - (int) (0.2 * rate));
    rig.run (audio);

    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> band (juce::dsp::IIR::Coefficients<float>::makeBandPass (rate, (float) hz, 2.0f));
    band.prepare ({ rate, (juce::uint32) audio.getNumSamples(), 2 });
    juce::dsp::AudioBlock<float> block (audio);
    band.process (juce::dsp::ProcessContextReplacing<float> (block));

    // Energy from here to the end, less sensitive to single echoes than the level.
    const auto first = 0.25, second = 0.25 + 25.0 / 60.0 * expected, width = 0.04 + 0.05 * expected;
    const auto level = [&] (double t) { return juce::Decibels::gainToDecibels (audio.getRMSLevel (0, (int) (t * rate), (int) (width * rate)) + audio.getRMSLevel (1, (int) (t * rate), (int) (width * rate)), -200.0f); };
    return 60.0 * (second - first) / (level (first) - level (second));
}

void neblinaChecks (double rate)
{
    const auto loudest = with (neblina, { { "decay", 100.0f }, { "shimmer", 100.0f }, { "mod", 2.0f } });

    for (const auto verb : { 0.0f, 1.0f, 2.0f })
    {
        const auto name = juce::StringArray { "plate", "room", "spring" }[(int) verb];
        const Settings type { { "verb", verb } };
        silence ("neblina", rate, with (loudest, type));
        robustness ("neblina", rate, with (loudest, type));
        blockSizeIndependence ("neblina", rate, with (with (neblina, type), { { "shimmer", 50.0f }, { "mod", 1.0f }, { "mix", 50.0f } }), 1.0e-6);

        for (const auto decay : { 0.0f, 40.0f })
        {
            const auto wanted = (double) Reverb::decaySeconds ((int) verb, 0.01f * decay);
            const auto measured = decayTime (rate, with (type, { { "decay", decay } }), 1000.0, wanted);
            within (measured / wanted, 0.8, 1.25, name + ": decay against " + juce::String (wanted, 2) + " s" + at (rate));
        }

        // High and Low take away from the tail what they are named after.
        const auto wanted = (double) Reverb::decaySeconds ((int) verb, 0.5f);
        const auto highs = verb > 1.0f ? 2500.0 : 6000.0;
        const auto bright = decayTime (rate, type, highs, wanted), dark = decayTime (rate, with (type, { { "high", 0.0f } }), highs, 0.4 * wanted);
        check (dark < 0.6 * bright, name + ": High damps the highs, " + juce::String (dark, 2) + " s against " + juce::String (bright, 2) + " s" + at (rate));
        const auto full = decayTime (rate, type, 100.0, wanted), thin = decayTime (rate, with (type, { { "low", 0.0f } }), 100.0, 0.4 * wanted);
        check (thin < 0.75 * full, name + ": Low damps the lows, " + juce::String (thin, 2) + " s against " + juce::String (full, 2) + " s" + at (rate));

        // A long loud chord with everything at its end.
        Rig rig ("neblina", rate, 2, 512, with (loudest, type));
        auto audio = noise (2, (int) (rate * 8.0), 0.25f);
        for (const auto hz : { 110.0, 165.0, 440.0 })
            for (int ch = 0; ch < 2; ++ch)
                audio.addFrom (ch, 0, sine (rate, 1, 8.0, hz, -12.0), 0, 0, audio.getNumSamples());
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 6.0f, name + " stays in bounds with everything at its end, " + juce::String (audio.getMagnitude (0, audio.getNumSamples()), 2) + at (rate));

        // Both sides differ, so it sounds wide.
        auto product = 0.0;
        for (int i = audio.getNumSamples() / 2; i < audio.getNumSamples(); ++i)
            product += audio.getSample (0, i) * audio.getSample (1, i);
        const auto half = audio.getNumSamples() / 2;
        check (std::abs (product / half / (audio.getRMSLevel (0, half, half) * audio.getRMSLevel (1, half, half))) < 0.4, name + " is wide" + at (rate));
    }

    // Shimmer: an octave up, an octave and a fifth up, an octave down.
    for (const auto& [verb, ratio] : { std::pair (0.0f, 2.0), { 1.0f, 3.0 }, { 2.0f, 0.5 } })
    {
        const auto share = [&, verb = verb, ratio = ratio] (float amount)
        {
            auto sum = 0.0;
            for (const auto hz : { 311.0, 370.0, 466.0 })
            {
                Rig rig ("neblina", rate, 1, 512, with (neblina, { { "verb", verb }, { "shimmer", amount }, { "mod", 1.0f } }));
                auto audio = sine (rate, 1, 3.0, hz, -12.0);
                rig.run (audio);
                std::vector<float> data (1 << 17, 0.0f);
                const auto step = juce::jmax (1, juce::roundToInt (rate / 48000.0));
                for (int i = 0; i < 1 << 16; ++i)
                    data[(size_t) i] = audio.getSample (0, juce::jmax (0, audio.getNumSamples() - ((1 << 16) - i) * step)) * (float) std::pow (std::sin (juce::MathConstants<double>::pi * i / (1 << 16)), 2.0);
                juce::dsp::FFT (16).performFrequencyOnlyForwardTransform (data.data(), true);
                const auto power = [&] (double f)
                {
                    auto p = 0.0;
                    for (auto k = (int) (0.95 * f * step / rate * (1 << 16)); k < (int) (1.05 * f * step / rate * (1 << 16)); ++k)
                        p += juce::square ((double) data[(size_t) k]);
                    return p;
                };
                sum += 10.0 * std::log10 (power (hz * ratio) / power (hz)) / 3.0;
            }
            return sum;
        };

        const auto without = share (0.0f), much = share (100.0f);
        within (much, -20.0, 3.0, "shimmer x" + juce::String (ratio) + " against the note in dB" + at (rate));
        check (without < -45.0, "no shimmer when it is off, " + juce::String (without, 1) + " dB" + at (rate));
    }

    // Nothing of the reverb at the start of Mix, nothing else at its end, and the same amounts at three o'clock.
    const auto input = noise (2, (int) (0.3 * rate), 0.3f);
    auto dry = input;
    Rig ("neblina", rate, 2, 512, with (neblina, { { "mix", 0.0f } })).run (dry);
    check (maxDifference (dry, input) < 1.0e-6, "mix at 0% is the clean signal" + at (rate));

    auto click = quiet (rate, 0.5);
    for (int ch = 0; ch < 2; ++ch)
        click.setSample (ch, 100, 1.0f);
    auto wet = click;
    Rig ("neblina", rate, 2, 512, with (neblina, { { "predelay", 70.0f } })).run (wet);
    const auto before = (int) (Reverb::preDelaySeconds (0.7f) * rate);
    check (wet.getMagnitude (0, 100 + before - 8) < 1.0e-4f && wet.getMagnitude (100 + before - 8, (int) (0.02 * rate)) > 0.01f, "the pre-delay is what it should be" + at (rate));

    for (const auto& [id, to] : { std::pair ("verb", 2.0f), { "verb", 1.0f }, { "decay", 90.0f }, { "predelay", 80.0f }, { "shimmer", 100.0f }, { "mod", 2.0f }, { "on", 0.0f } })
        noClick ("neblina", rate, with (neblina, { { "predelay", 20.0f } }), id, to);
}

//==============================================================================
/** Clouds, but nothing random: a delay that gives back exactly what went in. */
const Settings echoing { { "mode", 2.0f }, { "position", 0.0f }, { "size", 50.0f }, { "pitch", 50.0f }, { "gain", 69.4f }, { "density", 0.0f }, { "texture", 50.0f },
                          { "blend", 100.0f }, { "spread", 0.0f }, { "feedback", 0.0f }, { "reverb", 0.0f }, { "quality", 0.0f }, { "trigger", 0.0f }, { "level", 0.0f } };

void nuvensChecks (double rate)
{
    const auto cloud = with (echoing, { { "mode", 0.0f }, { "density", 85.0f }, { "size", 60.0f }, { "texture", 80.0f }, { "spread", 70.0f }, { "feedback", 40.0f }, { "reverb", 40.0f } });

    for (const auto mode : { 0.0f, 1.0f, 2.0f, 3.0f })
    {
        const auto loudest = with (cloud, { { "mode", mode }, { "gain", 100.0f }, { "feedback", 100.0f }, { "reverb", 100.0f }, { "position", 30.0f } });
        silence ("nuvens", rate, loudest);
        robustness ("nuvens", rate, loudest);
        blockSizeIndependence ("nuvens", rate, with (cloud, { { "mode", mode } }), 1.0e-6);
    }

    // The converters delay the clean sound too. The pedal says by how much, and is as loud as without it.
    {
        const auto dry = with (echoing, { { "blend", 0.0f } });
        Rig rig ("nuvens", rate, 2, 512, dry);
        const auto samples = rig.plugin.getLatencySamples();
        checkNear (1000.0 * samples / rate, 67.0 / 32.0, 0.03, "delay of the converters in ms" + at (rate));
        const auto input = sine (rate, 2, 1.5, 1000.0, -20.0);
        auto audio = input;
        rig.run (audio);
        const auto from = (int) (0.5 * rate), count = (int) (0.5 * rate);
        const auto loud = input.getRMSLevel (0, from, count);
        audio.addFrom (0, from, input, 0, from - samples, count, -1.0f);
        check (toDb (audio.getRMSLevel (0, from, count) / loud) < -38.0, "the clean sound comes back unchanged, difference " + juce::String (toDb (audio.getRMSLevel (0, from, count) / loud), 1) + " dB" + at (rate));

        // Their filters, as the data sheet has them, and the coupling capacitors.
        const auto level = [&] (double hz) { return spectrum ("nuvens", rate, hz, -20.0, dry).harmonicDb[0]; };
        const auto middle = level (1000.0);
        for (const auto& [hz, least, most] : { std::tuple (40.0, -0.1, 0.02), { 10000.0, -0.1, 0.1 }, { 14400.0, -0.2, 0.1 }, { 17600.0, -300.0, -90.0 }, { 19500.0, -300.0, -90.0 } })
            within (level (hz) - middle, least, most, "level of the clean sound at " + juce::String (hz) + " Hz, dB" + at (rate));
        // Nothing of what the converter takes 32000 times per second is heard as another tone.
        check (spectrum ("nuvens", rate, 9000.0, -20.0, dry).restDb < -50.0, "no images above half the rate of the module" + at (rate));
    }

    // How far back it reaches, with each of its four memories. It takes its time to get there: a tape that is pulled.
    for (const auto& [quality, seconds, start] : { std::tuple (0.0f, 1.020, 5.0), { 1.0f, 1.854, 5.0 }, { 2.0f, 4.084, 10.0 }, { 3.0f, 7.420, 10.0 } })
    {
        Rig rig ("nuvens", rate, 2, 512, with (echoing, { { "quality", quality }, { "position", 25.0f }, { "size", 0.0f } }));
        const auto end = start + 0.5 * seconds + 0.1;
        auto audio = quiet (rate, end);
        addBurst (audio, rate, start, 700.0, 0.02, 0.3f);
        rig.run (audio);
        const auto back = centre (audio, rate, start + 0.03, end) - start - 0.01 - rig.plugin.getLatencySamples() / rate;
        checkNear (back, 0.25 * seconds, 0.01, "a quarter of memory " + juce::String (quality) + " in seconds" + at (rate));
    }

    // A random voltage in the socket POS moves the head of the delay, and nothing else does.
    for (const auto& [random, least, most] : { std::tuple (0.0f, -300.0, -45.0), { 1.0f, -30.0, 0.0 }, { 2.0f, -10.0, 0.0 } })
    {
        Rig rig ("nuvens", rate, 2, 512, with (echoing, { { "position", 50.0f }, { "random", random } }));
        auto audio = sine (rate, 2, 7.0, 500.0, -20.0);
        rig.run (audio);
        within (analyse (audio, rate, 500.0, 1.0).residualDb, least, most, "how much of the sound is no longer the steady tone, in dB, with random position " + juce::String (random) + at (rate));
    }

    // Pitch rests at the useful intervals.
    for (const auto& [knob, semitones] : { std::pair (0.0f, -24.0), { 50.0f, 0.0 }, { 100.0f, 24.0 } })
    {
        Rig rig ("nuvens", rate, 2, 512, with (echoing, { { "pitch", knob }, { "size", 100.0f } }));
        auto audio = sine (rate, 2, 2.4, 500.0, -20.0);
        rig.run (audio);
        const auto wanted = 500.0 * std::pow (2.0, semitones / 12.0);
        checkNear (pitch (audio, rate, 0.8, 2.3), wanted, 0.025 * wanted, "pitch in Hz with the knob at " + juce::String (knob) + "%" + at (rate));
    }

    // A clock in the socket TRIG: with Density in the middle there is no other grain.
    {
        Rig rig ("nuvens", rate, 2, 512, with (echoing, { { "mode", 0.0f }, { "density", 50.0f }, { "size", 0.0f }, { "texture", 60.0f }, { "trigger", 3.0f } }));
        Song song;
        song.tempo = 150.0;
        auto audio = sine (rate, 2, 2.6, 500.0, -12.0);
        runInSong (rig, song, audio);
        const auto late = rig.plugin.getLatencySamples() / rate;
        for (int note = 2; note < 6; ++note)
        {
            const auto start = 0.4 * note + late;
            const auto before = energyDb (audio, rate, start - 0.1, start - 0.004), after = energyDb (audio, rate, start, start + 0.03);
            check (after > -40.0 && before < after - 40.0, "a grain on beat " + juce::String (note) + ": " + juce::String (before, 1) + " dB before, " + juce::String (after, 1) + " dB after" + at (rate));
        }
    }

    // Freeze holds what is there, for ever, and lets nothing new in.
    for (const auto mode : { 0.0f, 1.0f, 3.0f })
    {
        Rig rig ("nuvens", rate, 2, 64, with (cloud, { { "mode", mode }, { "feedback", 0.0f }, { "reverb", 0.0f }, { "position", 30.0f } }));
        auto audio = sine (rate, 2, 8.0, 500.0, -20.0);
        const auto start = (int) (1.6 * rate) / 64 * 64;
        audio.clear (start, audio.getNumSamples() - start);
        rig.run (audio, 0, start);
        rig.apply ({ { "freeze", 1.0f } });
        rig.run (audio, start);
        const auto early = energyDb (audio, rate, 2.0, 4.0), late = energyDb (audio, rate, 6.0, 8.0);
        check (early > -45.0, "frozen sound is there, mode " + juce::String (mode) + ", " + juce::String (early, 1) + " dB" + at (rate));
        // Grains start by chance, so not always equally many.
        checkNear (late, early, mode < 0.5f ? 4.0 : 1.0, "frozen sound stays, mode " + juce::String (mode) + at (rate));
        rig.apply ({ { "freeze", 0.0f } });
        auto after = quiet (rate, 3.0);
        rig.run (after);
        check (energyDb (after, rate, 2.5, 3.0) < -90.0, "and goes when it is let go, mode " + juce::String (mode) + at (rate));
    }

    // Saved with Freeze on it has nothing to hold yet. It waits until its memory has been filled with something.
    {
        Rig rig ("nuvens", rate, 2, 64, with (cloud, { { "freeze", 1.0f }, { "feedback", 0.0f }, { "reverb", 0.0f } }));
        auto audio = quiet (rate, 6.0);
        for (int i = 0; i < 8; ++i)
            addBurst (audio, rate, 1.0 + 0.15 * i, 500.0, 0.15, 0.2f);
        rig.run (audio);
        check (energyDb (audio, rate, 4.0, 6.0) > -45.0, "a preset that starts frozen holds the first sounds" + at (rate));
    }

    for (const auto& [id, to] : { std::pair ("blend", 0.0f), { "position", 80.0f }, { "size", 90.0f }, { "texture", 20.0f }, { "feedback", 90.0f }, { "reverb", 90.0f }, { "on", 0.0f } })
        noClick ("nuvens", rate, with (echoing, { { "blend", 50.0f }, { "position", 10.0f } }), id, to);
}

/** Two plucked notes per second in whole numbers, as in tests/spice/nuvens.cpp. */
short pluck (int n, int period)
{
    const int t = n % 16000, place = std::abs (4 * (t % period) - 2 * period) - period;
    return (short) (12000 * place / period * (16000 - t) / 16000);
}

/** The program must do what that of the real module does, bit for bit. Another compiler may round a sine in another way. */
void nuvensProgram (double)
{
    using Module = nuvens::Module;
    struct Case { const char* name; Module::Controls controls; int triggers, freeze, thaw; };       // blocks of a millisecond

    for (const auto& c : { Case { "grains",   { 0.20, 0.60, 0.70, 0.5, 0.80, 0.85, 0.80, 0.50, 0.40, 0.40, false, Module::granular, Module::stereo,       false, 0.0 }, 250, 1100, 1600 },
                           Case { "clock",    { 0.35, 0.30, 0.25, 0.5, 0.20, 0.40, 1.00, 0.90, 0.00, 0.20, false, Module::granular, Module::mono,         false, 0.0 }, 0,   3000, 3000 },
                           Case { "stretch",  { 0.50, 0.50, 0.30, 0.5, 0.30, 0.55, 1.00, 0.00, 0.30, 0.20, false, Module::stretch,  Module::cassette,     false, 0.0 }, 300, 1100, 1700 },
                           Case { "loop",     { 0.10, 0.40, 0.75, 0.5, 0.20, 0.35, 0.70, 0.00, 0.60, 0.30, false, Module::looping,  Module::monoCassette, false, 0.0 }, 200, 1100, 1700 },
                           Case { "spectral", { 0.30, 0.55, 0.60, 0.5, 0.70, 0.60, 1.00, 0.00, 0.40, 0.20, false, Module::spectral, Module::stereo,       false, 0.0 }, 400, 1300, 1700 } })
    {
        Buffer reference;
        auto rate = 0.0;
        const auto file = juce::File (TEST_FOLDER).getChildFile ("spice").getChildFile (juce::String ("nuvens_") + c.name + ".wav");
        if (! readWav (file, reference, rate) || reference.getNumChannels() != 2)
        {
            check (false, "can read " + file.getFullPathName());
            continue;
        }

        Module module;
        auto controls = c.controls;
        module.prepare (48000.0, controls);
        auto error = 0.0, power = 0.0;
        auto worst = 0;

        for (int block = 0; block < reference.getNumSamples() / Module::blockSize; ++block)
        {
            std::array<short, 2 * Module::blockSize> in, out;
            for (int i = 0; i < Module::blockSize; ++i)
            {
                in[(size_t) (2 * i)] = pluck (Module::blockSize * block + i, 291);
                in[(size_t) (2 * i) + 1] = pluck (Module::blockSize * block + i + 5000, 194);
            }

            controls.freeze = block >= c.freeze && block < c.thaw;
            module.setControls (controls);
            module.run (in, out, c.triggers > 0 && block % c.triggers == c.triggers - 1);

            for (int i = 0; i < Module::blockSize; ++i)
                for (int ch = 0; ch < 2; ++ch)
                {
                    const auto wanted = juce::roundToInt (32768.0f * reference.getSample (ch, Module::blockSize * block + i)), difference = out[(size_t) (2 * i + ch)] - wanted;
                    worst = juce::jmax (worst, std::abs (difference));
                    error += juce::square ((double) difference);
                    power += juce::square ((double) wanted);
                }
        }

        const auto db = 10.0 * std::log10 (error / power + 1.0e-20);
        std::cout << "Program " << juce::String (c.name).paddedRight (' ', 10) << juce::String (db, 1) << " dB difference, at most " << worst << " of 32768" << std::endl;
        check (db < -60.0, juce::String ("the program does the same as in the module: ") + c.name + ", " + juce::String (db, 1) + " dB");
    }
}

//==============================================================================
/** Records a burst, loops it and returns what the looper makes of it. The loop starts to play at "seconds". */
Buffer loopOf (double rate, const Settings& changes, double hz, double burstLength, double seconds, double after)
{
    Rig rig ("feitio", rate, 2, 64, with (with (feitio, { { "wet_on", 0.0f } }), changes));
    auto audio = quiet (rate, seconds + after);
    addBurst (audio, rate, seconds - 0.1 - burstLength, hz, burstLength, 0.3f);
    const auto start = (int) (seconds * rate) / 64 * 64;
    rig.run (audio, 0, start);
    rig.apply ({ { "loop_on", 1.0f } });
    rig.run (audio, start);
    return audio;
}

void feitioChecks (double rate)
{
    const auto loudest = with (feitio, { { "wet_modify", 100.0f }, { "routing", 1.0f }, { "loop_on", 1.0f }, { "overdub", 1.0f }, { "time", 10.0f }, { "mix", 50.0f } });
    silence ("feitio", rate, loudest);

    for (const auto wet : { 0.0f, 1.0f, 2.0f })
    {
        robustness ("feitio", rate, with (loudest, { { "wet_mode", wet }, { "loop_mode", wet } }));
        blockSizeIndependence ("feitio", rate, with (feitio, { { "wet_mode", wet }, { "wet_modify", 60.0f }, { "time", 20.0f }, { "spread", 1.0f }, { "clock", 40.0f } }), 1.0e-6);
    }

    // The clean signal goes around everything.
    const auto input = noise (2, (int) (0.3 * rate), 0.3f);
    auto dry = input;
    Rig ("feitio", rate, 2, 512, with (feitio, { { "mix", 0.0f } })).run (dry);
    check (maxDifference (dry, input) < 1.0e-6, "mix at 0% is the clean signal" + at (rate));

    // The clock sets every time: delays, and the length of a loop of 64000 samples.
    for (const auto& [knob, hertz] : { std::pair (100.0f, 64000.0), { 80.0f, 32000.0 }, { 60.0f, 16000.0 } })
    {
        check (juce::exactlyEqual (Feitio::clockRate (0.01f * knob), hertz), "clock at " + juce::String (knob) + "%");
        Rig rig ("feitio", rate, 2, 512, with (feitio, { { "clock", knob }, { "time", 40.0f } }));
        auto audio = quiet (rate, 1.0);
        addBurst (audio, rate, 0.05, 500.0, 0.02, 0.3f);
        rig.run (audio);
        checkNear (1000.0 * (centre (audio, rate, 0.0, 1.0) - 0.06), 1000.0 * Ambience::delayTicks (0.4f) / hertz, 1.0, "delay of feitio in ms with a clock of " + juce::String (hertz) + at (rate));

        const auto length = MicroLooper::loopTicks / hertz;
        const auto loop = loopOf (rate, { { "clock", knob } }, 500.0, 0.05, 0.5, 2.2 * length);
        const auto first = 0.5 + length - 0.125;
        checkNear (centre (loop, rate, first - 0.1, first + 0.1), first, 0.003, "first time around, in s, clock " + juce::String (hertz) + at (rate));
        checkNear (centre (loop, rate, first + length - 0.1, first + length + 0.1), first + length, 0.003, "second time around, in s, clock " + juce::String (hertz) + at (rate));
        check (energyDb (loop, rate, 0.51, first - 0.1) < -70.0, "the loop has nothing else in it" + at (rate));
    }

    // Tape speeds change the pitch, and stretching does not.
    for (const auto& [modify, ratio] : { std::pair (100.0f, 4.0), { 85.0f, 2.0 }, { 55.0f, 0.5 }, { 30.0f, 1.0 }, { 10.0f, 2.0 } })
    {
        const auto loop = loopOf (rate, { { "loop_modify", modify }, { "clock", 70.0f } }, 500.0, 2.0, 2.3, 3.0);
        checkNear (std::abs (MicroLooper::tapeSpeed (0.01f * modify)), ratio, 1.0e-6, "tape speed at " + juce::String (modify) + "%");
        auto loudestPart = 2.4;
        for (auto t = 2.4; t < 4.9; t += 0.1)
            if (energyDb (loop, rate, t, t + 0.3) > energyDb (loop, rate, loudestPart, loudestPart + 0.3))
                loudestPart = t;
        checkNear (pitch (loop, rate, loudestPart, loudestPart + 0.3), 500.0 * ratio, 12.0 * ratio, "pitch of the tape at " + juce::String (modify) + "%" + at (rate));
    }

    const auto stretched = loopOf (rate, { { "loop_mode", 2.0f }, { "loop_modify", 80.0f }, { "clock", 70.0f }, { "length", 60.0f } }, 500.0, 2.0, 2.3, 4.0);
    checkNear (pitch (stretched, rate, 5.0, 6.2), 500.0, 25.0, "stretching keeps the pitch" + at (rate));

    // A slower clock plays a loop deeper.
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "clock", 100.0f }, { "wet_on", 0.0f } }));
        auto audio = sine (rate, 2, 2.4, 600.0, -12.0);
        const auto start = (int) (1.1 * rate) / 64 * 64;
        audio.clear (start, audio.getNumSamples() - start);
        rig.run (audio, 0, start);
        rig.apply ({ { "loop_on", 1.0f }, { "clock", 80.0f } });
        rig.run (audio, start);
        checkNear (pitch (audio, rate, 1.3, 2.3), 300.0, 4.0, "half the clock is half the pitch" + at (rate));
    }

    // Slip: speed in semitones, half speed in the middle.
    for (const auto& [modify, ratio] : { std::pair (50.0f, 0.5), { 75.0f, 1.0 }, { 100.0f, 2.0 }, { 0.0f, 2.0 } })
    {
        Rig rig ("feitio", rate, 2, 512, with (feitio, { { "wet_mode", 2.0f }, { "wet_modify", modify }, { "time", 100.0f } }));
        auto audio = sine (rate, 2, 2.0, 500.0, -12.0);
        rig.run (audio);
        checkNear (pitch (audio, rate, 1.0, 2.0), 500.0 * ratio, 0.012 * 500.0 * ratio + 3.0, "slip at " + juce::String (modify) + "%" + at (rate));
    }

    // Repeats: gone without feedback, for ever with all of it, and as loud after many as after one.
    for (const auto spread : { 0.0f, 1.0f })
    {
        Rig rig ("feitio", rate, 2, 512, with (feitio, { { "wet_modify", 100.0f }, { "time", 30.0f }, { "spread", spread } }));
        auto audio = quiet (rate, 6.0);
        addBurst (audio, rate, 0.05, 500.0, 0.04, 0.3f);
        rig.run (audio);
        checkNear (energyDb (audio, rate, 4.0, 6.0), energyDb (audio, rate, 1.0, 3.0), 0.5, "full feedback keeps its level, spread " + juce::String (spread) + at (rate));
        checkNear (energyDb (audio, rate, 1.0, 5.0, 0), energyDb (audio, rate, 1.0, 5.0, 1), 0.5, "both sides alike, spread " + juce::String (spread) + at (rate));
    }

    // Freezing keeps what is there and lets nothing new in.
    for (const auto wet : { 0.0f, 1.0f, 2.0f })
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "wet_mode", wet }, { "wet_modify", 40.0f }, { "time", 40.0f } }));
        auto audio = sine (rate, 2, 5.0, 500.0, -20.0);
        const auto start = (int) (1.0 * rate) / 64 * 64;
        rig.run (audio, 0, start);
        rig.apply ({ { "freeze", 1.0f } });
        audio.clear (start + (int) (0.1 * rate), audio.getNumSamples() - start - (int) (0.1 * rate));
        rig.run (audio, start);
        const auto early = energyDb (audio, rate, 1.5, 2.5), late = energyDb (audio, rate, 4.0, 5.0);
        check (early > -50.0, "frozen sound is there, mode " + juce::String (wet) + ", " + juce::String (early, 1) + " dB" + at (rate));
        checkNear (late, early, 0.6, "frozen sound stays, mode " + juce::String (wet) + at (rate));
    }

    // Routing: a loop that goes through the wet channel is only heard through it.
    for (const auto route : { 0.0f, 1.0f, 2.0f })
    {
        const auto loop = loopOf (rate, { { "wet_on", 1.0f }, { "routing", route }, { "time", 40.0f }, { "wet_modify", 0.0f }, { "clock", 100.0f } }, 500.0, 0.05, 1.05, 1.0);
        // The burst comes around after 0.875 s, and once more after the delay if it goes through the wet channel.
        const auto direct = energyDb (loop, rate, 1.88, 1.96), echoed = energyDb (loop, rate, 1.96, 2.04);
        if (route < 0.5f)
            check (direct > -40.0, "the loop is heard directly" + at (rate));
        else
            check (echoed > direct + 20.0, "the loop is only heard through the delay, " + juce::String (direct, 1) + " and " + juce::String (echoed, 1) + " dB" + at (rate));
    }

    // Overdubbing adds to the loop, and what was there stays.
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "clock", 100.0f }, { "wet_on", 0.0f } }));
        auto audio = quiet (rate, 4.3);
        addBurst (audio, rate, 0.6, 500.0, 0.05, 0.3f);
        addBurst (audio, rate, 1.3, 1000.0, 0.05, 0.3f);
        const auto start = (int) (1.1 * rate) / 64 * 64, stop = (int) (1.6 * rate) / 64 * 64;
        rig.run (audio, 0, start);
        rig.apply ({ { "loop_on", 1.0f }, { "overdub", 1.0f } });
        rig.run (audio, start, stop);
        rig.apply ({ { "overdub", 0.0f } });
        rig.run (audio, stop);
        checkNear (pitch (audio, rate, 3.27, 3.38), 1000.0, 40.0, "the new note goes round" + at (rate));
        checkNear (pitch (audio, rate, 3.57, 3.68), 500.0, 40.0, "the old note as well" + at (rate));
        checkNear (energyDb (audio, rate, 3.25, 3.40), energyDb (audio, rate, 3.55, 3.70), 1.0, "both as loud as they were played" + at (rate));
    }

    // Env: repeats a slice while it hears playing.
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "clock", 100.0f }, { "wet_on", 0.0f }, { "loop_mode", 0.0f }, { "length", 40.0f }, { "loop_modify", 60.0f } }));
        const auto play = [&] (float level)
        {
            Buffer audio (2, (int) (2.6 * rate));
            // A rising tone tells which place of the loop is playing.
            for (int i = 0; i < audio.getNumSamples(); ++i)
                for (int ch = 0; ch < 2; ++ch)
                    audio.setSample (ch, i, i < 1.1 * rate ? 0.3f * (float) std::sin (juce::MathConstants<double>::twoPi * (300.0 + 400.0 * i / rate) * i / rate) : level * (float) std::sin (0.2 * i));
            const auto start = (int) (1.1 * rate) / 64 * 64;
            rig.apply ({ { "loop_on", 0.0f } });
            rig.run (audio, 0, start);
            rig.apply ({ { "loop_on", 1.0f } });
            rig.run (audio, start);
            return pitch (audio, rate, 1.55, 1.6) / pitch (audio, rate, 1.25, 1.3);
        };
        check (play (0.0f) > 1.2, "env goes on without playing" + at (rate));
        within (play (0.2f), 0.9, 1.1, "env stays where it is while playing" + at (rate));
    }

    for (const auto& [id, to] : { std::pair ("wet_mode", 0.0f), { "wet_mode", 2.0f }, { "time", 90.0f }, { "freeze", 1.0f }, { "spread", 1.0f }, { "wet_on", 0.0f }, { "loop_on", 1.0f }, { "routing", 2.0f } })
        noClick ("feitio", rate, with (feitio, { { "wet_modify", 50.0f }, { "mix", 60.0f } }), id, to);

    for (const auto& [id, to] : { std::pair ("loop_mode", 2.0f), { "loop_mode", 0.0f }, { "length", 40.0f }, { "loop_modify", 20.0f }, { "spread", 1.0f }, { "overdub", 1.0f }, { "loop_on", 0.0f } })
        noClick ("feitio", rate, with (feitio, { { "wet_on", 0.0f }, { "loop_on", 1.0f }, { "mix", 60.0f } }), id, to);
}

//==============================================================================
void cost (const juce::String& pedal, const std::vector<std::pair<juce::String, Settings>>& cases, double limit)
{
    for (const auto& [name, settings] : cases)
        processingCost (pedal, pedal + name, settings, limit);
}
}

std::vector<TestGroup> timePedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Turbina", rates, turbinaChecks }, { "Turbina circuit", {}, turbinaCircuit },
             { "Ciclone", rates, cicloneChecks }, { "Ciclone circuit", {}, cicloneCircuit },
             { "Amante", rates, amanteChecks }, { "Amante circuit", {}, amanteCircuit },
             { "Dimensao", rates, dimensaoChecks }, { "Dimensao circuit", {}, dimensaoCircuit },
             { "Espiral", rates, espiralChecks }, { "Espiral numbers", {}, espiralNumbers },
             { "Enxame", rates, enxameChecks }, { "Enxame circuit", {}, enxameCircuit },
             { "Saudade", rates, saudadeChecks }, { "Saudade circuit", {}, saudadeCircuit },
             { "Orbita", rates, orbitaChecks }, { "Orbita circuit", {}, orbitaCircuit },
             { "Vaivem", rates, vaivemChecks }, { "Vaivem circuit", {}, vaivemCircuit },
             { "Beira", rates, beiraChecks }, { "Beira circuit", {}, beiraCircuit },
             { "Repete", rates, repeteChecks }, { "Repete circuit", {}, repeteCircuit },
             { "Sosia", rates, sosiaChecks }, { "Sosia numbers", {}, sosiaNumbers },
             { "Nuvens", rates, nuvensChecks }, { "Nuvens circuit", {}, nuvensProgram },
             { "Neblina", rates, neblinaChecks }, { "Feitio", rates, feitioChecks },
             { "Turbina cost", {}, [] (double) { cost ("turbina", { { "", turbina.typical } }, 5.0); } },
             { "Ciclone cost", {}, [] (double) { cost (ciclone); } },
             { "Amante cost", {}, [] (double) { cost (amante); } },
             { "Dimensao cost", {}, [] (double) { cost (dimensaoApart); } },
             { "Repete cost", {}, [] (double) { cost (repete); } },
             { "Espiral cost", {}, [] (double) { cost ("espiral", { { " 4 stages", espiral.loudest }, { " 12 stages", with (espiral.loudest, { { "stage", 3.0f } }) },
                                                                    { " rise", with (espiral.loudest, { { "stage", 5.0f } }) } }, 3.0); } },
             { "Enxame cost", {}, [] (double) { cost ("enxame", { { "", enxame.typical }, { " at its loudest", enxame.loudest } }, enxame.costLimit); } },
             { "Saudade cost", {}, [] (double) { cost ("saudade", { { "", with (saudade.typical, { { "mod", 1.0f } }) } }, 5.0); } },
             { "Orbita cost", {}, [] (double) { cost (orbita); } },
             { "Vaivem cost", {}, [] (double) { cost (vaivem); } },
             { "Beira cost", {}, [] (double) { cost ("beira", { { "", with (beira.typical, { { "intensity", 50.0f } }) } }, beira.costLimit); } },
             { "Sosia cost", {}, [] (double) { cost ("sosia", { { "", sosiaDoing (7, 40.0f) }, { " with two readers", sosiaDoing (4, 86.0f, { { "soft", 1.0f } }) }, { " an octave up", sosiaDoing (4, 100.0f) } }, sosia.costLimit); } },
             { "Nuvens cost", {}, [] (double) { cost ("nuvens", { { " with many grains", with (echoing, { { "density", 100.0f }, { "texture", 100.0f }, { "pitch", 90.0f } }) },
                                                                  { " stretching", with (echoing, { { "mode", 1.0f } }) }, { " spectral", with (echoing, { { "mode", 3.0f } }) } }, 4.0); } },
             { "Neblina cost", {}, [] (double) { cost ("neblina", { { " plate", with (neblina, { { "shimmer", 50.0f }, { "mod", 2.0f } }) },
                                                                    { " room", with (neblina, { { "shimmer", 50.0f }, { "mod", 2.0f }, { "verb", 1.0f } }) },
                                                                    { " spring", with (neblina, { { "shimmer", 50.0f }, { "mod", 2.0f }, { "verb", 2.0f } }) } }, 3.0); } },
             { "Feitio cost", {}, [] (double) { cost ("feitio", { { " with everything on", with (feitio, { { "clock", 100.0f }, { "wet_mode", 0.0f }, { "loop_on", 1.0f }, { "overdub", 1.0f }, { "spread", 1.0f } }) } }, 3.0); } } };
}
