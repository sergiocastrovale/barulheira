// Helpers and checks shared by the test programs of all pedals. Include it in one source file per program.
#pragma once

#include "PedalEditor.h"

#include <juce_audio_formats/juce_audio_formats.h>

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <map>
#include <new>
#include <vector>

// Per thread, so background threads of the framework are not counted.
static thread_local bool countAllocations = false;
static thread_local int allocations = 0;

void* operator new (std::size_t size)
{
    if (countAllocations)
        ++allocations;

    if (auto* p = std::malloc (size == 0 ? 1 : size))
        return p;

    throw std::bad_alloc();
}

void operator delete (void* p) noexcept                 { std::free (p); }
void operator delete (void* p, std::size_t) noexcept    { std::free (p); }

namespace
{
using Settings = std::map<juce::String, float>;
using Buffer = juce::AudioBuffer<float>;

int failures = 0, checks = 0;

void check (bool ok, const juce::String& what)
{
    ++checks;

    if (! ok)
    {
        ++failures;
        std::cout << "FAIL  " << what << std::endl;
    }
}

void checkNear (double actual, double expected, double tolerance, const juce::String& what)
{
    check (std::abs (actual - expected) <= tolerance,
           what + ": expected " + juce::String (expected, 3) + " +/- " + juce::String (tolerance, 3) + ", got " + juce::String (actual, 3));
}

template <typename Pedal>
struct PedalRig
{
    PedalRig (double rate, int channels, int block, const Settings& settings) : sampleRate (rate), blockSize (block)
    {
        const auto set = channels == 1 ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo();
        juce::AudioProcessor::BusesLayout layout;
        layout.inputBuses.add (set);
        layout.outputBuses.add (set);
        check (pedal.setBusesLayout (layout), "bus layout accepted");
        apply (settings);
        pedal.setRateAndBufferSizeDetails (rate, block);
        pedal.prepareToPlay (rate, block);
    }

    void apply (const Settings& settings)
    {
        for (const auto& [id, value] : settings)
        {
            auto* p = pedal.params.getParameter (id);
            p->setValueNotifyingHost (p->convertTo0to1 (value));
        }
    }

    void run (Buffer& audio, int from = 0, int to = -1)
    {
        juce::MidiBuffer midi;

        for (int start = from, end = to < 0 ? audio.getNumSamples() : to; start < end; start += blockSize)
        {
            Buffer block (audio.getArrayOfWritePointers(), audio.getNumChannels(), start, juce::jmin (blockSize, end - start));
            pedal.processBlock (block, midi);
        }
    }

    Pedal pedal;
    double sampleRate;
    int blockSize;
};

Settings with (Settings base, const Settings& changes)
{
    for (const auto& [id, value] : changes)
        base[id] = value;

    return base;
}

Buffer sine (double rate, int channels, double seconds, double hz, double peakDb)
{
    Buffer b (channels, (int) (rate * seconds));
    const auto level = std::pow (10.0, peakDb / 20.0);

    for (int i = 0; i < b.getNumSamples(); ++i)
        for (int ch = 0; ch < channels; ++ch)
            b.setSample (ch, i, (float) (level * std::sin (juce::MathConstants<double>::twoPi * hz * i / rate)));

    return b;
}

Buffer noise (int channels, int samples, float level)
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
[[maybe_unused]] Tone analyse (const Buffer& b, double rate, double hz, double seconds, int ch = 0)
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

double maxDifference (const Buffer& a, const Buffer& b)
{
    auto worst = 0.0;

    for (int ch = 0; ch < a.getNumChannels(); ++ch)
        for (int i = 0; i < a.getNumSamples(); ++i)
            worst = juce::jmax (worst, (double) std::abs (a.getSample (ch, i) - b.getSample (ch, i)));

    return worst;
}

[[maybe_unused]] double maxStep (const Buffer& b, int from, int to)
{
    auto worst = 0.0;

    for (int i = juce::jmax (1, from); i < to; ++i)
        worst = juce::jmax (worst, (double) std::abs (b.getSample (0, i) - b.getSample (0, i - 1)));

    return worst;
}

//==============================================================================
// Checks every pedal has to pass

/** extreme: the loudest settings. */
template <typename Pedal>
void robustness (double rate, const Settings& extreme)
{
    const auto finite = [] (const Buffer& b)
    {
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = 0; i < b.getNumSamples(); ++i)
                if (! std::isfinite (b.getSample (ch, i)))
                    return false;
        return true;
    };

    PedalRig<Pedal> rig (rate, 2, 512, extreme);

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

template <typename Pedal>
void blockSizeIndependence (double rate, const Settings& settings, double tolerance = 0.0)
{
    const auto input = noise (2, 20000, 0.4f);
    auto reference = input;
    PedalRig<Pedal> (rate, 2, 512, settings).run (reference);

    for (const auto block : { 1, 7, 64, 2048 })
    {
        auto audio = input;
        PedalRig<Pedal> (rate, 2, block, settings).run (audio);
        const auto difference = maxDifference (audio, reference);
        check (difference <= tolerance, "same output with block size " + juce::String (block) + ", difference " + juce::String (juce::Decibels::gainToDecibels (difference, -300.0), 1) + " dB");
    }

    // More samples than announced.
    PedalRig<Pedal> small (rate, 2, 64, settings);
    small.blockSize = 1000;
    auto audio = input;
    small.run (audio);
    check (maxDifference (audio, reference) <= tolerance, "same output with a block larger than announced");
}

template <typename Pedal>
void monoToStereo()
{
    Pedal pedal;
    juce::AudioProcessor::BusesLayout layout;
    layout.inputBuses.add (juce::AudioChannelSet::mono());
    layout.outputBuses.add (juce::AudioChannelSet::stereo());
    check (pedal.setBusesLayout (layout), "mono to stereo accepted");
    pedal.setRateAndBufferSizeDetails (48000.0, 512);
    pedal.prepareToPlay (48000.0, 512);
    auto audio = noise (2, 512, 0.5f);
    juce::MidiBuffer midi;
    pedal.processBlock (audio, midi);
    auto worst = 0.0f;
    for (int i = 0; i < 512; ++i)
        worst = juce::jmax (worst, std::abs (audio.getSample (0, i) - audio.getSample (1, i)));
    check (juce::exactlyEqual (worst, 0.0f) && audio.getMagnitude (0, 512) > 0.01f, "mono input fills both outputs");
}

/** Turns every knob while playing and counts memory allocations. */
template <typename Pedal>
void realtimeSafety (int expectedLatency)
{
    PedalRig<Pedal> rig (48000.0, 2, 256, {});
    auto audio = noise (2, 256, 0.5f);
    juce::MidiBuffer midi;
    allocations = 0;

    for (int i = 0; i < 200; ++i)
    {
        for (auto* p : rig.pedal.getParameters())
            p->setValueNotifyingHost ((float) ((i * 7 + p->getParameterIndex() * 3) % 11) / 10.0f);

        countAllocations = true;
        rig.pedal.processBlock (audio, midi);
        countAllocations = false;
    }

    check (allocations == 0, "no memory allocation while processing, found " + juce::String (allocations));
    check (rig.pedal.getLatencySamples() == expectedLatency, "latency is " + juce::String (rig.pedal.getLatencySamples()));
}

/** settings: a value other than the default for every parameter. */
template <typename Pedal>
void savedState (const Settings& settings)
{
    PedalRig<Pedal> first (48000.0, 2, 512, settings);
    first.pedal.setUiScale (1.25f);
    juce::MemoryBlock saved;
    first.pedal.getStateInformation (saved);

    Pedal second;
    second.setStateInformation (saved.getData(), (int) saved.getSize());

    for (const auto& [id, value] : settings)
        checkNear (*second.params.getRawParameterValue (id), value, 0.051, "restored " + id);

    checkNear (second.getUiScale(), 1.25, 0.001, "restored window size");
    check ((int) settings.size() == second.getParameters().size(), "state test covers every parameter");

    second.setStateInformation ("garbage", 7);
    const auto& [id, value] = *settings.begin();
    checkNear (*second.params.getRawParameterValue (id), value, 0.051, "invalid state is ignored");
}

template <typename Pedal>
void editorLayout (int expectedControls)
{
    Pedal pedal;

    for (const auto scale : { 0.5f, 0.75f, 1.0f, 1.5f })
    {
        pedal.setUiScale (scale);
        const std::unique_ptr<juce::AudioProcessorEditor> editor (pedal.createEditor());
        const auto where = " at " + juce::String (juce::roundToInt (scale * 100.0f)) + "%";
        auto controls = 0;

        checkNear (editor->getWidth(), 504.0 * scale, 1.0, "window width" + where);

        for (auto* child : editor->getChildren())
        {
            if (dynamic_cast<barulheira::Knob*> (child) == nullptr && dynamic_cast<barulheira::Footswitch*> (child) == nullptr
                && dynamic_cast<barulheira::Led*> (child) == nullptr && dynamic_cast<barulheira::Toggle*> (child) == nullptr)
                continue;

            ++controls;
            check (child->getWidth() > 30.0f * scale && editor->getLocalBounds().contains (child->getBounds()), "control is placed" + where);
        }

        check (controls == expectedControls, "every control is there" + where);
        checkNear (pedal.getUiScale(), scale, 0.01, "opening the window keeps its size" + where);
    }
}

/** Plays decaying chords with some hiss, different on the left and right, which is the expensive case. */
template <typename Pedal>
void processingCost (const Settings& settings, double limitPercent)
{
    PedalRig<Pedal> rig (48000.0, 2, 128, settings);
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
    std::cout << "CPU: " << juce::String (percent, 2) << "% of one core, stereo 48 kHz" << std::endl;
    check (percent < limitPercent, "uses less than " + juce::String (limitPercent) + "% of one core");
}

//==============================================================================
template <typename Pedal>
int saveScreenshots (const juce::File& folder, const Settings& settings)
{
    folder.createDirectory();
    PedalRig<Pedal> rig (48000.0, 2, 512, settings);
    auto& pedal = rig.pedal;

    for (const auto scale : { 0.5f, 1.0f, 1.5f })
    {
        pedal.setUiScale (scale);
        const std::unique_ptr<juce::AudioProcessorEditor> editor (pedal.createEditor());
        const auto image = editor->createComponentSnapshot (editor->getLocalBounds());
        const auto file = folder.getChildFile (pedal.getName().toLowerCase() + "_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png");
        file.deleteFile();
        juce::FileOutputStream stream (file);

        if (! juce::PNGImageFormat().writeImageToStream (image, stream))
            return 1;

        std::cout << file.getFullPathName() << " " << image.getWidth() << "x" << image.getHeight() << std::endl;
    }

    return 0;
}

bool readWav (const juce::File& file, Buffer& buffer, double& rate)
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

/** Compares a DAW render made with default settings against the same settings run here. */
template <typename Pedal>
int compareRender (const juce::File& inputFile, const juce::File& renderedFile)
{
    Buffer input, rendered;
    double inputRate = 0, renderedRate = 0;

    if (! readWav (inputFile, input, inputRate) || ! readWav (renderedFile, rendered, renderedRate))
    {
        std::cout << "FAIL  cannot read the audio files" << std::endl;
        return 1;
    }

    check (juce::exactlyEqual (inputRate, renderedRate), "same sample rate");
    check (input.getNumChannels() == rendered.getNumChannels(), "same channel count");
    const auto length = juce::jmin (input.getNumSamples(), rendered.getNumSamples());
    check (length > inputRate, "render is long enough");
    const Buffer dry (input.getArrayOfWritePointers(), input.getNumChannels(), length);
    const Buffer daw (rendered.getArrayOfWritePointers(), rendered.getNumChannels(), length);
    check (maxDifference (dry, daw) > 0.01, "the DAW render was processed");

    Buffer expected;
    expected.makeCopyOf (dry);
    PedalRig<Pedal> rig (inputRate, input.getNumChannels(), 512, {});
    rig.run (expected);

    // The DAW has already moved a delayed plugin back into time.
    const auto delay = rig.pedal.getLatencySamples(), overlap = length - delay;
    const Buffer ours (expected.getArrayOfWritePointers(), expected.getNumChannels(), delay, overlap);
    const auto difference = maxDifference (ours, Buffer (rendered.getArrayOfWritePointers(), rendered.getNumChannels(), overlap));
    std::cout << "largest difference to DAW render: " << juce::String (juce::Decibels::gainToDecibels (difference, -200.0), 1) << " dB" << std::endl;
    check (difference < 1.0e-4, "DAW render matches");
    return failures;
}

/** Shared command line:
        (nothing)                run every check
        RATE                     run only the checks at that sample rate, 0 for those without one
        --screenshot DIR         save the editor at several sizes
        --compare IN OUT         check a DAW render of IN, made with default settings (see scripts/win_check.sh) */
template <typename Pedal>
int runTests (int argc, char** argv, const Settings& screenshotSettings, void (*generalChecks)(), void (*checksAt) (double rate), const std::vector<double>& rates)
{
    const juce::ScopedJuceInitialiser_GUI juce;
    const juce::StringArray args (argv + 1, argc - 1);
    const auto path = [] (const juce::String& p) { return juce::File::getCurrentWorkingDirectory().getChildFile (p); };

    if (args[0] == "--screenshot")
        return saveScreenshots<Pedal> (path (args[1]), screenshotSettings);

    if (args[0] == "--compare")
        return compareRender<Pedal> (path (args[1]), path (args[2]));

    if (args.isEmpty() || args[0] == "0")
        generalChecks();

    for (const auto rate : rates)
        if (args.isEmpty() || juce::exactlyEqual (args[0].getDoubleValue(), rate))
            checksAt (rate);

    check (checks > 0, "there is something to check for " + args[0]);
    std::cout << checks - failures << " of " << checks << " checks passed" << std::endl;
    return failures == 0 ? 0 : 1;
}
}
