// The test program.
//
//     (nothing)                every check
//     GROUP [RATE]             one group, or one group at one sample rate
//     --screenshot DIR         save the window at several sizes, with different boards
//     --board PNG PEDAL...     save the window with these pedals on the board, to look at a new one
//     --pictures DOCS          save a picture of every pedal and amp alone, in DOCS/pedals/images and DOCS/amps/images,
//                              and at the full size of its artwork in DOCS/img
//     --compare IN OUT [BOARD ID=VALUE...]
//                              check a DAW render of IN, made with a new instance, or with this board and
//                              these parameters (see scripts/win_check.sh)
//     --render IN OUT [BOARD ID=VALUE...]
//                              what the plugin makes of IN, to compare with a later version
//                              amp1_amp=NAME, amp2_amp=NAME and amp3_amp=NAME choose amps
//     --presets IN DIR [FOLDER]
//                              what every factory preset, or those of one folder, make of IN
//     --parameters             print the ID of every parameter
//     --patterns               print core/dsp/Patterns.h, to be written again after a circuit has changed
//     --plain ...              everything as above, with the circuits for older processors
//     --ranges                 the same with its range, its default and its choices, for writing presets

#include "DrumAssets.h"
#include "Testing.h"

#include <cstdlib>
#include <new>

thread_local bool AllocationCounter::active = false;
thread_local int AllocationCounter::count = 0;

// All forms that a library may use, or memory of one kind of allocator ends up in another.
void* operator new (std::size_t size, const std::nothrow_t&) noexcept
{
    if (AllocationCounter::active)
        ++AllocationCounter::count;

    return std::malloc (size == 0 ? 1 : size);
}

void* operator new (std::size_t size)
{
    if (auto* p = operator new (size, std::nothrow))
        return p;

    throw std::bad_alloc();
}

void* operator new[] (std::size_t size)                                     { return operator new (size); }
void* operator new[] (std::size_t size, const std::nothrow_t&) noexcept     { return operator new (size, std::nothrow); }

void operator delete (void* p) noexcept                             { std::free (p); }
void operator delete (void* p, std::size_t) noexcept                { std::free (p); }
void operator delete (void* p, const std::nothrow_t&) noexcept      { std::free (p); }
void operator delete[] (void* p) noexcept                           { std::free (p); }
void operator delete[] (void* p, std::size_t) noexcept              { std::free (p); }
void operator delete[] (void* p, const std::nothrow_t&) noexcept    { std::free (p); }

std::vector<TestGroup> apertoTests();
std::vector<TestGroup> peloTests();
std::vector<TestGroup> circuitPedalTests();
std::vector<TestGroup> classicPedalTests();
std::vector<TestGroup> morePedalTests();
std::vector<TestGroup> rigPedalTests();
std::vector<TestGroup> timePedalTests();
std::vector<TestGroup> boardTests();
std::vector<TestGroup> stripTests();
std::vector<TestGroup> ampTests();
std::vector<TestGroup> ampCircuitTests();
std::vector<TestGroup> editorTests();
std::vector<TestGroup> patternTests();
std::vector<TestGroup> handsTests();
std::vector<TestGroup> threadTests();
std::vector<TestGroup> studioTests();
std::vector<TestGroup> practiceTests();
std::vector<TestGroup> sceneTests();
std::vector<TestGroup> midiTests();
int saveScreenshots (const juce::File& folder, bool onlyApp);
int saveBoard (const juce::File&, const juce::StringArray& pedals);
int savePictures (const juce::File& docs);
int printPatterns();

namespace
{
/** Plays the audio through the plugin, as a new instance or with a board and parameters. Returns its delay. */
int play (Buffer& audio, double rate, const juce::StringArray& changes)
{
    Settings settings;
    for (const auto& change : changes)
        if (change.contains ("=") && ! change.contains ("_amp="))
            settings[change.upToFirstOccurrenceOf ("=", false, false)] = change.fromFirstOccurrenceOf ("=", false, false).getFloatValue();

    Rig rig ({}, rate, audio.getNumChannels(), 512, settings);

    if (! changes.isEmpty())
    {
        rig.plugin.setBoard (juce::StringArray::fromTokens (changes[0], ",", {}));

        for (int slot = 0; slot < barulheira::AmpRig::slots; ++slot)
            for (const auto& change : changes)
                if (change.startsWith (barulheira::AmpRig::slotID (slot) + "_amp="))
                    rig.plugin.setAmp (slot, change.fromFirstOccurrenceOf ("=", false, false));

        rig.plugin.prepareToPlay (rate, 512);
    }

    rig.run (audio);
    return rig.plugin.getLatencySamples();
}

int saveWav (const Buffer& audio, double rate, const juce::File& outputFile)
{
    outputFile.deleteFile();
    std::unique_ptr<juce::OutputStream> stream = std::make_unique<juce::FileOutputStream> (outputFile);
    const auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions{}.withSampleRate (rate).withNumChannels (audio.getNumChannels()).withBitsPerSample (32)
                                                                                                        .withSampleFormat (juce::AudioFormatWriterOptions::SampleFormat::floatingPoint));
    return writer != nullptr && writer->writeFromAudioSampleBuffer (audio, 0, audio.getNumSamples()) ? 0 : 1;
}

int saveRender (const juce::File& inputFile, const juce::File& outputFile, const juce::StringArray& changes)
{
    Buffer audio;
    double rate = 0;

    if (! readWav (inputFile, audio, rate))
        return 1;

    play (audio, rate, changes);
    return saveWav (audio, rate, outputFile);
}

int savePresets (const juce::File& inputFile, const juce::File& folder, const juce::String& presetFolder)
{
    Buffer input;
    double rate = 0;

    if (! readWav (inputFile, input, rate) || folder.createDirectory().failed())
        return 1;

    auto failed = 0;

    for (const auto& entry : barulheira::Plugin (noPresets()).presets.getEntries())
    {
        if (presetFolder.isNotEmpty() && entry.folder != presetFolder)
            continue;

        Rig rig ({}, rate, input.getNumChannels(), 512, {});
        rig.plugin.presets.load (entry);
        rig.plugin.prepareToPlay (rate, 512);
        Buffer audio;
        audio.makeCopyOf (input);
        rig.run (audio);
        failed += saveWav (audio, rate, folder.getChildFile (entry.name + ".wav"));
    }

    return failed;
}

/** Compares a DAW render against the same run here. */
int compareRender (const juce::File& inputFile, const juce::File& renderedFile, const juce::StringArray& changes)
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
    // The DAW has already moved a delayed plugin back into time.
    const auto delay = play (expected, inputRate, changes), overlap = length - delay;
    const Buffer ours (expected.getArrayOfWritePointers(), expected.getNumChannels(), delay, overlap);
    const auto difference = maxDifference (ours, Buffer (rendered.getArrayOfWritePointers(), rendered.getNumChannels(), overlap));
    std::cout << "largest difference to DAW render: " << juce::String (juce::Decibels::gainToDecibels (difference, -200.0), 1) << " dB" << std::endl;
    check (difference < 1.0e-4, "DAW render matches");
    return failures;
}
}

int main (int argc, char** argv)
{
    const juce::ScopedJuceInitialiser_GUI juce;
    barulheira::Kit::setFiles (DrumAssets::getNamedResource);
    juce::StringArray args (argv + 1, argc - 1);
    const auto path = [] (const juce::String& p) { return juce::File::getCurrentWorkingDirectory().getChildFile (p); };

    if (args[0] == "--plain")
    {
        barulheira::useFastCircuits() = false;
        args.remove (0);
    }

    if (args[0] == "--patterns")
        return printPatterns();

    if (args[0] == "--screenshot")
        return saveScreenshots (path (args[1]), args[2] == "app");

    if (args[0] == "--board")
        return saveBoard (path (args[1]), { args.begin() + 2, args.size() - 2 });

    if (args[0] == "--pictures")
        return savePictures (path (args[1]));

    if (args[0] == "--compare")
        return compareRender (path (args[1]), path (args[2]), { args.begin() + 3, args.size() - 3 });

    if (args[0] == "--render")
        return saveRender (path (args[1]), path (args[2]), { args.begin() + 3, args.size() - 3 });

    if (args[0] == "--presets")
        return savePresets (path (args[1]), path (args[2]), args[3]);

    if (args[0] == "--parameters")
    {
        const barulheira::Plugin plugin (noPresets());
        for (const auto* p : plugin.getParameters())
            std::cout << dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID << std::endl;
        return 0;
    }

    if (args[0] == "--ranges")
    {
        const barulheira::Plugin plugin (noPresets());
        for (const auto* p : plugin.getParameters())
        {
            const auto& parameter = dynamic_cast<const juce::RangedAudioParameter&> (*p);
            const auto* choice = dynamic_cast<const juce::AudioParameterChoice*> (p);
            const auto range = parameter.getNormalisableRange();
            std::cout << parameter.paramID << " " << range.start << " to " << range.end << parameter.getLabel() << ", " << parameter.convertFrom0to1 (parameter.getDefaultValue())
                      << (choice != nullptr ? " of " + choice->choices.joinIntoString (" | ") : juce::String()) << std::endl;
        }
        return 0;
    }

    for (const auto& groups : { apertoTests(), peloTests(), circuitPedalTests(), classicPedalTests(), morePedalTests(), rigPedalTests(), timePedalTests(), ampCircuitTests(), ampTests(), boardTests(), stripTests(), studioTests(), practiceTests(), sceneTests(), midiTests(), editorTests(), patternTests(), handsTests(), threadTests() })
    {
        for (const auto& group : groups)
        {
            if (! args.isEmpty() && args[0] != group.name)
                continue;

            if (group.rates.empty())
                group.run (0.0);

            for (const auto rate : group.rates)
                if (args.size() < 2 || juce::exactlyEqual (args[1].getDoubleValue(), rate))
                    group.run (rate);
        }
    }

    check (checks > 0, "there is something to check for " + args.joinIntoString (" "));
    std::cout << checks - failures << " of " << checks << " checks passed" << std::endl;
    return failures == 0 ? 0 : 1;
}
