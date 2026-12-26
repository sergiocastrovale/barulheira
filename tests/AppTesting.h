// The plugin as it is in the app, with its recordings in a folder of its own.

#pragma once

#include "Testing.h"

#include <filesystem>

/** The next plugin is one in the app. */
struct AsApp
{
    AsApp()     { juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Standalone); }
};

/** A folder that is gone afterwards. */
struct TemporaryFolder
{
    TemporaryFolder() : folder (make())     {}
    ~TemporaryFolder()                      { folder.deleteRecursively(); }

    /** Tests that start at the same moment can come up with the same name. Only one of them makes the folder. */
    static juce::File make()
    {
        for (;;)
            if (const auto wanted = juce::File::createTempFile ({}); std::filesystem::create_directory (reinterpret_cast<const char8_t*> (wanted.getFullPathName().toRawUTF8())))
                return wanted;
    }

    const juce::File folder;
};

struct AppRig : private AsApp, TemporaryFolder, Rig
{
    AppRig (const juce::String& name, double rate, int block, const Settings& settings) : Rig (name, rate, 2, block, settings)
    {
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);

        if (pedal.isEmpty())
        {
            plugin.setBoard ({});
            plugin.prepareToPlay (rate, block);
        }

        studio().getTakes().setFolder (folder, false);
        studio().bufferSeconds = 20.0;      // sound comes here faster than any disk writes it
    }

    barulheira::Studio& studio()                { return plugin.studio; }

    void set (std::function<void (barulheira::Studio::Settings&)> change)
    {
        auto s = studio().getSettings();
        change (s);
        studio().setSettings (s);
    }

    Buffer file (barulheira::Part part)
    {
        Buffer b;
        auto fileRate = 0.0;
        const auto takes = studio().getTakes().find();
        check (! takes.empty() && takes.front().has (part) && readWav (takes.front().file (part), b, fileRate) && juce::exactlyEqual (fileRate, sampleRate),
               "there is a file with the " + barulheira::Takes::nameOf (part));
        return b;
    }

    /** Loads audio as a track. */
    void loadTrack (const Buffer& audio, double rate, const juce::String& name = "song.wav")
    {
        const auto target = folder.getChildFile (name);
        barulheira::sound_files::writeWav (target, rate, audio.getNumChannels())->writeFromAudioSampleBuffer (audio, 0, audio.getNumSamples());
        studio().load (target);
        studio().wait();
        check (studio().getTrack() != nullptr && ! studio().isLoading(), "loads the track: " + studio().getMessage().text);
    }
};
