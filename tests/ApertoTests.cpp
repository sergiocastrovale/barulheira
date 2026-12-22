// Measures the Aperto pedal through its real processBlock().
// Usage: BarulheiraTests                          run every check
//        BarulheiraTests --screenshot DIR         save the editor at several sizes
//        BarulheiraTests --compare IN OUT         check a DAW render of IN (see scripts/daw_check.sh)

#include "Aperto.h"
#include "PedalEditor.h"

#include <juce_audio_formats/juce_audio_formats.h>

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <map>
#include <new>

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

struct Rig
{
    Rig (double rate, int channels, int block, const Settings& settings) : sampleRate (rate), blockSize (block)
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

    barulheira::Aperto pedal;
    double sampleRate;
    int blockSize;
};

const Settings flat { { "comp_on", 0.0f }, { "boost_on", 0.0f }, { "bass", 0.0f }, { "mid", 0.0f }, { "treble", 0.0f } };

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
Tone analyse (const Buffer& b, double rate, double hz, double seconds, int ch = 0)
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

double maxStep (const Buffer& b, int from, int to)
{
    auto worst = 0.0;

    for (int i = juce::jmax (1, from); i < to; ++i)
        worst = juce::jmax (worst, (double) std::abs (b.getSample (0, i) - b.getSample (0, i - 1)));

    return worst;
}

//==============================================================================
void transparency (double rate, int channels, int block, const juce::String& where)
{
    const auto input = noise (channels, 8192, 0.9f);

    for (const auto& [name, settings] : std::map<juce::String, Settings> {
             { "all off",       flat },
             { "blend 0%",      with (flat, { { "comp_on", 1.0f }, { "comp", 100.0f }, { "blend", 0.0f } }) },
             { "boost at 0 dB", with (flat, { { "boost_on", 1.0f }, { "boost", 0.0f } }) },
             { "comp at 0%",    with (flat, { { "comp_on", 1.0f }, { "comp", 0.0f } }) },
             { "host bypass",   { { "bypass", 1.0f }, { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "bass", 12.0f } } } })
    {
        Rig rig (rate, channels, block, settings);
        auto audio = input;
        rig.run (audio);
        check (maxDifference (audio, input) < 1.0e-6, "transparent with " + name + " " + where);
    }
}

void boostAccuracy (double rate)
{
    for (const auto db : { 1.0f, 6.0f, 12.0f, 24.0f })
    {
        Rig rig (rate, 1, 256, with (flat, { { "boost_on", 1.0f }, { "boost", db } }));
        auto audio = sine (rate, 1, 0.5, 997.0, -30.0);
        rig.run (audio);
        const auto tone = analyse (audio, rate, 997.0, 0.3);
        const auto where = "boost " + juce::String (db) + " dB at " + juce::String (rate);
        checkNear (tone.levelDb, -30.0 + db, 0.1, where);
        check (tone.residualDb < -100.0, where + " distortion " + juce::String (tone.residualDb, 1) + " dB");
    }
}

void equaliser (double rate)
{
    struct Point { const char* id; double hz; double share; };

    // share: how much of the knob's dB value should arrive at that frequency.
    for (const auto& p : { Point { "bass", 20.0, 1.0 },     Point { "bass", 100.0, 0.5 },    Point { "bass", 3000.0, 0.0 },
                           Point { "mid", 650.0, 1.0 },     Point { "mid", 20.0, 0.0 },
                           Point { "treble", 3500.0, 0.5 }, Point { "treble", 16000.0, 1.0 }, Point { "treble", 150.0, 0.0 } })
    {
        for (const auto db : { -12.0f, 12.0f })
        {
            Rig rig (rate, 1, 256, with (flat, { { p.id, db } }));
            auto audio = sine (rate, 1, 1.0, p.hz, -20.0);
            rig.run (audio);
            checkNear (analyse (audio, rate, p.hz, 0.5).levelDb + 20.0, p.share * db, 0.5,
                       juce::String (p.id) + " " + juce::String (db) + " dB at " + juce::String (p.hz) + " Hz, rate " + juce::String (rate));
        }
    }
}

void compressorCurve (double rate)
{
    using Comp = barulheira::dsp::Compressor;

    for (const auto amount : { 25.0f, 50.0f, 100.0f })
    {
        for (const auto level : { -50.0, -30.0, -18.0, -6.0 })
        {
            Rig rig (rate, 2, 256, with (flat, { { "comp_on", 1.0f }, { "comp", amount }, { "blend", 100.0f } }));
            auto audio = sine (rate, 2, 1.5, 997.0, level);
            rig.run (audio);

            const auto curve = Comp::curveFor (amount * 0.01f);
            const auto expected = level + curve.makeupDb - Comp::reductionDb ((float) level, curve.thresholdDb, curve.slope);
            const auto tone = analyse (audio, rate, 997.0, 0.3);
            const auto where = "comp " + juce::String (amount) + "% input " + juce::String (level) + " dB at " + juce::String (rate);
            checkNear (tone.levelDb, expected, 0.3, where);
            check (tone.residualDb < -60.0, where + " distortion " + juce::String (tone.residualDb, 1) + " dB");
        }
    }

    // Low notes are the hard case: the gain must not follow the waveform.
    for (const auto hz : { 30.9, 41.2, 82.4 })
    {
        Rig rig (rate, 1, 256, with (flat, { { "comp_on", 1.0f }, { "comp", 100.0f }, { "blend", 100.0f } }));
        auto audio = sine (rate, 1, 2.0, hz, -10.0);
        rig.run (audio);
        const auto tone = analyse (audio, rate, hz, 1.0);
        check (tone.residualDb < -50.0, "low note " + juce::String (hz) + " Hz distortion " + juce::String (tone.residualDb, 1) + " dB");
    }
}

void compressorTiming (double rate)
{
    using Comp = barulheira::dsp::Compressor;

    // Loud for 0.5 s, then 20 dB quieter. Track the gain through the envelope of a high tone.
    Rig rig (rate, 1, 64, with (flat, { { "comp_on", 1.0f }, { "comp", 100.0f }, { "blend", 100.0f } }));
    const auto hz = rate / 8.0;     // the peak of each cycle always lands on a sample
    auto input = sine (rate, 1, 2.0, hz, -40.0);
    const auto loud = (int) (rate * 0.5), quiet = (int) (rate * 1.0);
    input.applyGain (loud, quiet - loud, 10.0f);
    auto audio = input;
    rig.run (audio);

    const auto gainDb = [&] (int at)
    {
        auto in = 0.0f, out = 0.0f;
        for (int i = at; i < at + 8; ++i)
        {
            in = juce::jmax (in, std::abs (input.getSample (0, i)));
            out = juce::jmax (out, std::abs (audio.getSample (0, i)));
        }
        return 20.0 * std::log10 (out / in);
    };

    const auto rest = gainDb (loud - 16), squeezed = gainDb (quiet - 16);
    check (rest - squeezed > 8.0, "timing test compresses");

    const auto crossing = [&] (int from, double target, bool falling)
    {
        for (int i = from; i < audio.getNumSamples() - 16; ++i)
            if (falling ? gainDb (i) <= target : gainDb (i) >= target)
                return 1000.0 * (i - from) / rate;
        return -1.0;
    };

    const auto depth = rest - squeezed, reached = 1.0 - std::exp (-1.0);
    checkNear (crossing (loud, rest - depth * reached, true), 1000.0 * Comp::attackSeconds, 1.0, "attack ms at " + juce::String (rate));
    checkNear (crossing (quiet, squeezed + depth * reached, false), 1000.0 * (Comp::holdSeconds + Comp::releaseSeconds + Comp::attackSeconds), 8.0, "release incl. hold ms at " + juce::String (rate));
}

void clicks (double rate)
{
    // Switching must not create a step much larger than the tone's own slope.
    for (const auto* id : { "comp_on", "boost_on", "bypass" })
    {
        const auto settings = with (flat, { { "comp", 100.0f }, { "blend", 100.0f }, { "boost", 12.0f }, { "bass", 6.0f }, { "bypass", 0.0f } });
        Rig rig (rate, 1, 64, settings);
        auto audio = sine (rate, 1, 1.0, 110.0, -20.0);
        const auto third = audio.getNumSamples() / 3 / 64 * 64;
        rig.run (audio, 0, third);
        rig.apply ({ { id, 1.0f } });
        rig.run (audio, third, 2 * third);
        rig.apply ({ { id, 0.0f } });
        rig.run (audio, 2 * third);

        const auto steady = juce::jmax (maxStep (audio, third / 2, third), maxStep (audio, 2 * third - third / 4, 2 * third));
        const auto toggled = juce::jmax (maxStep (audio, third - 1, third + third / 4), maxStep (audio, 2 * third - 1, 2 * third + third / 4));
        const auto fadeLimit = 0.1 * 4.0 / (0.010 * rate);   // full fade of the loudest signal over 10 ms
        check (toggled <= steady + fadeLimit, juce::String ("no click on ") + id + " at " + juce::String (rate)
                                                  + ": step " + juce::String (toggled, 5) + ", limit " + juce::String (steady + fadeLimit, 5));
    }
}

void robustness (double rate)
{
    const Settings extreme { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "comp", 100.0f }, { "blend", 100.0f },
                             { "boost", 24.0f }, { "bass", 12.0f }, { "mid", 12.0f }, { "treble", 12.0f } };
    const auto finite = [] (const Buffer& b)
    {
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = 0; i < b.getNumSamples(); ++i)
                if (! std::isfinite (b.getSample (ch, i)))
                    return false;
        return true;
    };

    Rig rig (rate, 2, 512, extreme);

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

    // More samples than announced.
    Rig small (rate, 2, 64, flat);
    small.blockSize = 1000;
    const auto input = noise (2, 5000, 0.5f);
    auto audio = input;
    small.run (audio);
    check (maxDifference (audio, input) < 1.0e-6, "block larger than announced");
}

void blockSizeIndependence (double rate)
{
    const Settings settings { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "comp", 60.0f }, { "blend", 70.0f }, { "bass", 5.0f }, { "treble", -4.0f } };
    const auto input = noise (2, 20000, 0.4f);
    auto reference = input;
    Rig (rate, 2, 512, settings).run (reference);

    for (const auto block : { 1, 7, 64, 2048 })
    {
        auto audio = input;
        Rig (rate, 2, block, settings).run (audio);
        check (juce::exactlyEqual (maxDifference (audio, reference), 0.0), "same output with block size " + juce::String (block));
    }
}

void monoToStereo()
{
    barulheira::Aperto pedal;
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

void realtimeSafety()
{
    Rig rig (48000.0, 2, 256, {});
    auto audio = noise (2, 256, 0.5f);
    juce::MidiBuffer midi;
    allocations = 0;

    for (int i = 0; i < 200; ++i)
    {
        rig.apply ({ { "comp_on", (float) (i % 2) }, { "bass", (float) (i % 12) }, { "boost", (float) (i % 24) } });
        countAllocations = true;
        rig.pedal.processBlock (audio, midi);
        countAllocations = false;
    }

    check (allocations == 0, "no memory allocation while processing, found " + juce::String (allocations));
    check (rig.pedal.getLatencySamples() == 0, "zero latency");
}

void savedState()
{
    const Settings settings { { "comp_on", 0.0f }, { "boost_on", 1.0f }, { "comp", 73.0f }, { "blend", 21.0f }, { "boost", 13.5f },
                              { "bass", -7.0f }, { "mid", 3.2f }, { "treble", 11.0f }, { "bypass", 1.0f } };
    Rig first (48000.0, 2, 512, settings);
    first.pedal.setUiScale (1.25f);
    juce::MemoryBlock saved;
    first.pedal.getStateInformation (saved);

    barulheira::Aperto second;
    second.setStateInformation (saved.getData(), (int) saved.getSize());

    for (const auto& [id, value] : settings)
        checkNear (*second.params.getRawParameterValue (id), value, 0.051, "restored " + id);

    checkNear (second.getUiScale(), 1.25, 0.001, "restored window size");
    check ((int) settings.size() == second.getParameters().size(), "state test covers every parameter");

    second.setStateInformation ("garbage", 7);
    checkNear (*second.params.getRawParameterValue ("comp"), 73.0, 0.051, "invalid state is ignored");
}

void editorLayout()
{
    barulheira::Aperto pedal;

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
                && dynamic_cast<barulheira::Led*> (child) == nullptr)
                continue;

            ++controls;
            check (child->getWidth() > 30.0f * scale && editor->getLocalBounds().contains (child->getBounds()), "control is placed" + where);
        }

        check (controls == 10, "6 knobs, 2 switches and 2 lights" + where);
        checkNear (pedal.getUiScale(), scale, 0.01, "opening the window keeps its size" + where);
    }
}

void processingCost()
{
    Rig rig (48000.0, 2, 128, { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "bass", 6.0f } });
    auto audio = noise (2, 48000 * 20, 0.3f);
    const auto start = juce::Time::getMillisecondCounterHiRes();
    rig.run (audio);
    const auto percent = (juce::Time::getMillisecondCounterHiRes() - start) / 20000.0 * 100.0;
    std::cout << "CPU: " << juce::String (percent, 2) << "% of one core, stereo 48 kHz" << std::endl;
    check (percent < 5.0, "uses less than 5% of one core");
}

//==============================================================================
int saveScreenshots (const juce::File& folder)
{
    folder.createDirectory();
    barulheira::Aperto pedal;
    pedal.params.getParameter ("boost_on")->setValueNotifyingHost (1.0f);

    for (const auto scale : { 0.5f, 1.0f, 1.5f })
    {
        pedal.setUiScale (scale);
        const std::unique_ptr<juce::AudioProcessorEditor> editor (pedal.createEditor());
        const auto image = editor->createComponentSnapshot (editor->getLocalBounds());
        const auto file = folder.getChildFile ("aperto_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png");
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
    Rig (inputRate, input.getNumChannels(), 512, {}).run (expected);
    const auto difference = maxDifference (expected, daw);
    std::cout << "largest difference to DAW render: " << juce::String (juce::Decibels::gainToDecibels (difference, -200.0), 1) << " dB" << std::endl;
    check (difference < 1.0e-4, "DAW render matches");
    return failures;
}
}

int main (int argc, char** argv)
{
    const juce::ScopedJuceInitialiser_GUI juce;
    const juce::StringArray args (argv + 1, argc - 1);
    const auto path = [] (const juce::String& p) { return juce::File::getCurrentWorkingDirectory().getChildFile (p); };

    if (args[0] == "--screenshot")
        return saveScreenshots (path (args[1]));

    if (args[0] == "--compare")
        return compareRender (path (args[1]), path (args[2]));

    for (const auto rate : { 44100.0, 48000.0, 96000.0 })
    {
        for (const auto channels : { 1, 2 })
            for (const auto block : { 1, 32, 512, 2048 })
                transparency (rate, channels, block, "at " + juce::String (rate) + ", " + juce::String (channels) + " ch, block " + juce::String (block));

        boostAccuracy (rate);
        equaliser (rate);
        compressorCurve (rate);
        compressorTiming (rate);
        clicks (rate);
        robustness (rate);
        blockSizeIndependence (rate);
    }

    monoToStereo();
    realtimeSafety();
    savedState();
    editorLayout();
    processingCost();

    std::cout << checks - failures << " of " << checks << " checks passed" << std::endl;
    return failures == 0 ? 0 : 1;
}
