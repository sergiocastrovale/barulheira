#pragma once

#include "SoundFiles.h"

#include <array>
#include <map>

namespace barulheira
{
/** What a file of a recording holds: the guitar as it came in, what the pedals and amps made of it, that together with the
    track, or something else that somebody put into the folder. */
enum class Part { dry, chain, mix, other };

/** One recording with all its files. */
struct Take
{
    juce::String name;
    juce::Time time;
    double seconds = 0.0;
    std::array<juce::File, 4> files;            // in the order of Part

    bool has (Part part) const                  { return file (part) != juce::File(); }
    const juce::File& file (Part part) const    { return files[(size_t) part]; }
};

/** The folder with the recordings. Everything about them is in the names of the files, like "Take 007 Clean (dry).wav". */
class Takes
{
public:
    /** note: a text file that remembers the folder. All projects share it. */
    explicit Takes (juce::File note);

    static juce::File defaultFolder();
    juce::File getFolder() const                { return folder; }
    /** remember: also next time. */
    void setFolder (const juce::File&, bool remember = true);

    /** Looks at the disk. The latest comes first. */
    std::vector<Take> find();

    /** For the next recording, with the name of the preset in it. */
    juce::String nextName (const juce::String& preset) const;
    juce::File fileFor (const juce::String& name, Part) const;

    static Part partOf (const juce::File&);
    static juce::String nameOf (Part);

    juce::Result rename (const Take&, const juce::String& newName);
    /** To the recycle bin. */
    juce::Result remove (const Take&);

private:
    static juce::String takeOf (const juce::File&);

    const juce::File note;
    juce::File folder;
    std::map<juce::String, double> lengths;     // by path, size and time of the file, because reading them takes time
};
}
