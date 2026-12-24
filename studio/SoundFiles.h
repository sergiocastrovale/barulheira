#pragma once

#include <juce_audio_formats/juce_audio_formats.h>

#include <functional>
#include <vector>

/** Work on whole sound files. All of it takes a while, so it belongs on a background thread. */
namespace barulheira::sound_files
{
enum class Format { wav, flac, mp3 };

constexpr int bits = 24;

/** Asked now and then. True: give up. */
using Stop = std::function<bool()>;

juce::AudioFormatManager& formats();
juce::String endingOf (Format);

/** Null if the file cannot be made. */
std::unique_ptr<juce::AudioFormatWriter> writeWav (const juce::File&, double sampleRate, int channels);

/** Reads a file into two channels at another sample rate. Longer ones than allowed are refused. */
juce::Result read (const juce::File&, double sampleRate, double longestSeconds, juce::AudioBuffer<float>&, const Stop&);

/** Another sample rate for the same sound. */
juce::AudioBuffer<float> resample (const juce::AudioBuffer<float>&, double from, double to, const Stop&);

/** Plays slower with the same pitch. speed: 0.5 takes twice as long. */
juce::AudioBuffer<float> slowDown (const juce::AudioBuffer<float>&, double sampleRate, double speed, const Stop&);

/** The lowest and highest value in each of so many parts. */
std::vector<juce::Range<float>> overview (const juce::AudioBuffer<float>&, int parts);

/** Adds up two files that start together, and keeps the sum below -1 dB. */
juce::Result mix (const juce::File& guitar, const juce::File& track, const juce::File& target, const Stop&);

/** Writes a WAV file in another format beside it, reads it back to be sure, and only then deletes the WAV. If anything
    goes wrong the WAV stays and nothing else is left. converted: the new file. */
juce::Result convert (const juce::File& wav, Format, juce::File& converted, const Stop&);
}
