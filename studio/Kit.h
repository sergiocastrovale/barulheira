#pragma once

#include "SoundFiles.h"

#include <array>
#include <memory>

namespace barulheira
{
enum class Drum : juce::uint8 { kick, snare, hat, open, tom1, tom2, tom3, tom4, crash1, crash2, ride, bell, china };
constexpr int drumCount = 13;

/** The recorded drum kit: a few hits of different strength for each drum. See scripts/make_kit.py. */
class Kit
{
public:
    /** Gives a file by its name in the program, or null. Only the app has the kit, so the plugin does not get bigger. */
    using Files = const char* (*) (const char* name, int& bytes);
    static void setFiles (Files);
    static bool exists();
    static juce::String readText (const char* name);

    /** Takes about a second. Null if there is no kit, or if told to give up. */
    static std::shared_ptr<const Kit> load (double sampleRate, const sound_files::Stop&);

    struct Hit
    {
        const juce::int16* audio = nullptr;     // left and right in turn
        int length = 0;
        float gain = 0.0f;                      // to what is in the kit
    };

    /** Its sounds play at the right speed only with this one. */
    double getSampleRate() const                { return sampleRate; }

    /** strength: 0 to 1. any: chooses between hits that are equally strong. */
    Hit get (Drum, float strength, juce::uint32 any) const;

    static juce::String nameOf (Drum);

private:
    struct Sample { int start, length; float gain; };
    struct Layer { float level = 0.0f; std::vector<Sample> samples; };      // level: in dB, of all its hits
    struct Sounds { std::vector<juce::int16> audio; std::vector<Layer> layers; };

    std::array<Sounds, drumCount> sounds;
    double sampleRate = 0.0;
};
}
