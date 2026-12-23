#pragma once

#include "AmpRig.h"

#include <juce_audio_processors/juce_audio_processors.h>

#include <map>
#include <optional>

namespace barulheira
{
class Plugin;

/** Factory presets, and the user's own presets as files in a folder.

    A preset holds the board, the amps with their cabinets, every knob, gate, doubler and output level. Of an impulse
    response it only keeps where the file is, so nobody passes on a bought one by accident. It leaves alone what
    belongs to the guitar and the audio interface: input level, mono/stereo and the tuner reference. Only with two amps
    does it hold mono/stereo, because that is how they are connected.
*/
class Presets
{
public:
    static constexpr auto defaultName = "Default";
    static constexpr auto fileExtension = ".barulheira";
    static juce::File defaultFolder();

    struct Entry
    {
        juce::String name;
        juce::File file;                        // empty for factory presets
        bool isFactory() const                  { return file == juce::File(); }
    };

    Presets (Plugin&, juce::File folder);

    /** Factory presets first, then the user's in alphabetical order. Looks at the folder again. */
    std::vector<Entry> getEntries() const;

    /** Fails if the preset cannot be read. If only the file of a cabinet is missing, everything else is loaded, and the
        result tells which file it was. */
    juce::Result load (const Entry&);
    /** Loads the next (+1) or previous (-1) preset, going round at the ends. */
    juce::Result step (int direction);

    /** Fails if the name is taken, unless replacing is allowed. Factory presets can never be replaced. */
    juce::Result save (const juce::String& name, bool replace);
    juce::Result remove (const Entry&);
    juce::Result import (const juce::File&);
    juce::Result exportTo (const juce::File&);

    juce::String getCurrentName() const         { return currentName; }
    std::optional<Entry> find (const juce::String& name) const;
    /** True if knobs or board differ from the preset as it was stored. */
    bool isModified() const;
    /** For a loaded project: remembers which preset it started from, without loading it. */
    void setCurrentByName (const juce::String& name);

    juce::File getFolder() const                { return folder; }

    /** Lets presets and projects from before a pedal or a slot got a new name find it. */
    static void updateNames (juce::XmlElement&);

    /** Every parameter that a preset with these amps stores. */
    juce::Array<juce::RangedAudioParameter*> storedParameters (const AmpRig::Choices&) const;

private:
    struct Preset
    {
        juce::StringArray board;
        std::map<juce::String, float> values;   // in the parameters' own units; what is missing gets its default
        AmpRig::Choices amps {};
        juce::String missingFile {};
    };

    static juce::Result read (const juce::File&, Preset&);
    juce::Result read (const Entry&, Preset&) const;
    Preset capture() const;
    juce::Result write (const juce::File&) const;

    Plugin& plugin;
    const juce::File folder;
    juce::String currentName;
    std::optional<Preset> current;              // as stored
};
}
