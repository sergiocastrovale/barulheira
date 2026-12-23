// Helpers and checks shared by all tests. The command line is in Main.cpp.
#pragma once

#include "Editor.h"

#include <juce_audio_formats/juce_audio_formats.h>

#include <functional>
#include <iostream>
#include <map>
#include <vector>

/** Counts memory allocations of the current thread, so background threads of the framework do not matter. */
struct AllocationCounter
{
    static thread_local bool active;
    static thread_local int count;
};

using Settings = std::map<juce::String, float>;
using Buffer = juce::AudioBuffer<float>;

inline int failures = 0, checks = 0;

inline void check (bool ok, const juce::String& what)
{
    ++checks;

    if (! ok)
    {
        ++failures;
        std::cout << "FAIL  " << what << std::endl;
    }
}

inline void checkNear (double actual, double expected, double tolerance, const juce::String& what)
{
    check (std::abs (actual - expected) <= tolerance,
           what + ": expected " + juce::String (expected, 3) + " +/- " + juce::String (tolerance, 3) + ", got " + juce::String (actual, 3));
}

/** No test may see or touch the presets of whoever runs it. */
inline juce::File noPresets()
{
    return juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("barulheira-tests-no-presets");
}

/** The whole plugin, playing.

    With a pedal, only that one is on the board and switched on, and settings go by the pedal's own
    control names. IDs of the plugin itself work too. An empty name keeps the default board.
*/
struct Rig
{
    Rig (const juce::String& pedalName, double rate, int channels, int block, const Settings& settings)
        : plugin (noPresets()), pedal (pedalName), sampleRate (rate), blockSize (block)
    {
        const auto set = channels == 1 ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo();
        juce::AudioProcessor::BusesLayout layout;
        layout.inputBuses.add (set);
        layout.outputBuses.add (set);
        check (plugin.setBusesLayout (layout), "bus layout accepted");

        if (pedal.isNotEmpty())
        {
            plugin.setBoard ({ pedal });
            apply ({ { "on", 1.0f }, { "mono", 0.0f } });
        }

        apply (settings);
        plugin.setRateAndBufferSizeDetails (rate, block);
        plugin.prepareToPlay (rate, block);
    }

    juce::RangedAudioParameter& parameter (const juce::String& id)
    {
        auto* own = plugin.params.getParameter (pedal + "_" + id);
        return own != nullptr ? *own : *plugin.params.getParameter (id);
    }

    void apply (const Settings& settings)
    {
        for (const auto& [id, value] : settings)
        {
            auto& p = parameter (id);
            p.setValueNotifyingHost (p.convertTo0to1 (value));
        }
    }

    void run (Buffer& audio, int from = 0, int to = -1)
    {
        juce::MidiBuffer midi;

        for (int start = from, end = to < 0 ? audio.getNumSamples() : to; start < end; start += blockSize)
        {
            Buffer block (audio.getArrayOfWritePointers(), audio.getNumChannels(), start, juce::jmin (blockSize, end - start));
            plugin.processBlock (block, midi);
        }
    }

    barulheira::Plugin plugin;
    juce::String pedal;
    double sampleRate;
    int blockSize;
};

inline Settings with (Settings base, const Settings& changes)
{
    for (const auto& [id, value] : changes)
        base[id] = value;

    return base;
}

inline Buffer sine (double rate, int channels, double seconds, double hz, double peakDb)
{
    Buffer b (channels, (int) (rate * seconds));
    const auto level = std::pow (10.0, peakDb / 20.0);

    for (int i = 0; i < b.getNumSamples(); ++i)
        for (int ch = 0; ch < channels; ++ch)
            b.setSample (ch, i, (float) (level * std::sin (juce::MathConstants<double>::twoPi * hz * i / rate)));

    return b;
}

inline Buffer noise (int channels, int samples, float level)
{
    Buffer b (channels, samples);
    juce::Random random (1234);

    for (int ch = 0; ch < channels; ++ch)
        for (int i = 0; i < samples; ++i)
            b.setSample (ch, i, level * (random.nextFloat() * 2.0f - 1.0f));

    return b;
}

struct Tone { double levelDb, residualDb; };

/** Fits a sine to the last part of a channel. The residual is everything that is not the sine. */
inline Tone analyse (const Buffer& b, double rate, double hz, double seconds, int ch = 0)
{
    const auto cycles = std::floor (seconds * hz);
    const auto n = (int) std::round (cycles * rate / hz);
    const auto start = b.getNumSamples() - n;
    double ss = 0, cc = 0, sc = 0, xs = 0, xc = 0, total = 0;

    for (int i = 0; i < n; ++i)
    {
        const auto phase = juce::MathConstants<double>::twoPi * hz * (start + i) / rate;
        const auto s = std::sin (phase), c = std::cos (phase), x = (double) b.getSample (ch, start + i);
        ss += s * s; cc += c * c; sc += s * c; xs += x * s; xc += x * c; total += x * x;
    }

    const auto det = ss * cc - sc * sc;
    const auto a = (xs * cc - xc * sc) / det, d = (xc * ss - xs * sc) / det;
    auto residual = 0.0;

    for (int i = 0; i < n; ++i)
    {
        const auto phase = juce::MathConstants<double>::twoPi * hz * (start + i) / rate;
        const auto e = (double) b.getSample (ch, start + i) - a * std::sin (phase) - d * std::cos (phase);
        residual += e * e;
    }

    return { 20.0 * std::log10 (std::sqrt (a * a + d * d) + 1.0e-12),
             10.0 * std::log10 ((residual + 1.0e-30) / (total + 1.0e-30)) };
}

inline double maxDifference (const Buffer& a, const Buffer& b)
{
    auto worst = 0.0;

    for (int ch = 0; ch < a.getNumChannels(); ++ch)
        for (int i = 0; i < a.getNumSamples(); ++i)
            worst = juce::jmax (worst, (double) std::abs (a.getSample (ch, i) - b.getSample (ch, i)));

    return worst;
}

inline double maxStep (const Buffer& b, int from, int to)
{
    auto worst = 0.0;

    for (int i = juce::jmax (1, from); i < to; ++i)
        worst = juce::jmax (worst, (double) std::abs (b.getSample (0, i) - b.getSample (0, i - 1)));

    return worst;
}

//==============================================================================
// Checks every pedal has to pass

/** extreme: the loudest settings. */
inline void robustness (const juce::String& pedal, double rate, const Settings& extreme)
{
    const auto finite = [] (const Buffer& b)
    {
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = 0; i < b.getNumSamples(); ++i)
                if (! std::isfinite (b.getSample (ch, i)))
                    return false;
        return true;
    };

    Rig rig (pedal, rate, 2, 512, extreme);

    for (const auto level : { 0.0f, 1.0e-39f, 1.0f, 100.0f })
    {
        auto audio = noise (2, 16384, level);
        rig.run (audio);
        check (finite (audio), "finite output at input level " + juce::String (level));
    }

    auto broken = noise (2, 512, 0.5f);
    broken.setSample (0, 100, std::numeric_limits<float>::quiet_NaN());
    broken.setSample (1, 101, std::numeric_limits<float>::infinity());
    rig.run (broken);
    auto after = noise (2, 4096, 0.5f);
    rig.run (after);
    check (finite (broken) && finite (after) && after.getMagnitude (0, 4096) > 0.01f, "recovers after NaN and infinity input");
}

inline void blockSizeIndependence (const juce::String& pedal, double rate, const Settings& settings, double tolerance = 0.0)
{
    const auto input = noise (2, 20000, 0.4f);
    auto reference = input;
    Rig (pedal, rate, 2, 512, settings).run (reference);

    for (const auto block : { 1, 7, 64, 2048 })
    {
        auto audio = input;
        Rig (pedal, rate, 2, block, settings).run (audio);
        const auto difference = maxDifference (audio, reference);
        check (difference <= tolerance, "same output with block size " + juce::String (block) + ", difference " + juce::String (juce::Decibels::gainToDecibels (difference, -300.0), 1) + " dB");
    }

    // More samples than announced.
    Rig small (pedal, rate, 2, 64, settings);
    small.blockSize = 1000;
    auto audio = input;
    small.run (audio);
    check (maxDifference (audio, reference) <= tolerance, "same output with a block larger than announced");
}

/** Plays decaying chords with some hiss, different on the left and right, which is the expensive case. */
inline void processingCost (const juce::String& pedal, const juce::String& what, const Settings& settings, double limitPercent)
{
    Rig rig (pedal, 48000.0, 2, 128, settings);
    auto audio = noise (2, 48000 * 10, 0.0005f);

    for (int ch = 0; ch < 2; ++ch)
    {
        for (const auto hz : { 82.4, 123.5, 164.8, 207.7, 659.3, 2093.0 })
        {
            const auto partial = sine (48000.0, 1, 10.0, hz * (1.0 + 0.002 * ch), hz > 300.0 ? -32.0 : -20.0);
            for (int i = 0; i < audio.getNumSamples(); ++i)
                audio.addSample (ch, i, partial.getSample (0, i) * std::exp (-2.0f * (float) (i % 48000) / 48000.0f));
        }
    }

    const auto start = juce::Time::getMillisecondCounterHiRes();
    rig.run (audio);
    const auto percent = (juce::Time::getMillisecondCounterHiRes() - start) / 10000.0 * 100.0;
    std::cout << "CPU: " << juce::String (percent, 2) << "% of one core, stereo 48 kHz, " << what << std::endl;

    // Machines shared with others, like those of GitHub, cannot measure speed. There it is only reported.
    if (juce::SystemStats::getEnvironmentVariable ("CI", {}).isEmpty())
        check (percent < limitPercent, what + " uses less than " + juce::String (limitPercent) + "% of one core");
}

inline bool readWav (const juce::File& file, Buffer& buffer, double& rate)
{
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    const std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));

    if (reader == nullptr)
        return false;

    rate = reader->sampleRate;
    buffer.setSize ((int) reader->numChannels, (int) reader->lengthInSamples);
    return reader->read (&buffer, 0, (int) reader->lengthInSamples, 0, true, true);
}

//==============================================================================
/** Checks that need a sample rate run once for each of theirs, the others once. */
struct TestGroup
{
    juce::String name;
    std::vector<double> rates;              // empty: the function gets 0
    void (*run) (double rate);
};
