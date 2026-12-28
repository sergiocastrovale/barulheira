#pragma once

#include "AmpRig.h"
#include "Scenes.h"

#include <juce_audio_processors/juce_audio_processors.h>

#include <map>
#include <optional>

namespace barulheira
{
class Plugin;

/** Factory presets, and the user's own presets as files in a folder. Both are sorted into folders, one level deep.
    The factory presets are in presets/.

    A preset holds the board, the amps with their cabinets, every knob, gate, doubler and output level, and that for up to
    four scenes. Loading one starts with the first scene. Of an impulse
    response it only keeps where the file is, so nobody passes on a bought one by accident. It leaves alone what
    belongs to the guitar and the audio interface: input level, limiter, mono/stereo and the tuner reference. Only with several amps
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
        juce::String folder {}, genre {};       // genre: only of factory presets
        juce::String amps {};                   // their names, only of factory presets
        bool isFavourite = false;
        bool isFactory() const                  { return file == juce::File(); }
        /** Tells it from others of the same name. */
        juce::String path() const               { return folder.isEmpty() ? name : folder + "/" + name; }
    };

    Presets (Plugin&, juce::File folder);

    /** Factory presets first, then the user's: those without a folder, then folder by folder in alphabetical order.
        Looks at the disk again. */
    std::vector<Entry> getEntries() const;
    /** Those of the user, also empty ones. */
    juce::StringArray getFolders() const;

    /** Paths of presets. They are in a text file beside the presets, so all projects share them. */
    juce::StringArray getFavourites() const;
    juce::Result setFavourite (const Entry&, bool);

    /** Fails if the preset cannot be read. If only the file of a cabinet is missing, everything else is loaded, and the
        result tells which file it was. */
    juce::Result load (const Entry&);
    /** Loads the next (+1) or previous (-1) preset, going round at the ends. */
    juce::Result step (int direction);

    /** Fails if the name is taken in this folder, unless replacing is allowed. The names of factory presets are never free.
        Makes the folder if there is none. */
    juce::Result save (const juce::String& name, bool replace, const juce::String& inFolder = {});
    juce::Result remove (const Entry&);
    /** To another folder of the user, or out of all folders with an empty name. */
    juce::Result move (const Entry&, const juce::String& toFolder);
    juce::Result createFolder (const juce::String& name);
    /** With everything in it. */
    juce::Result removeFolder (const juce::String& name);
    /** What a preset or a folder is called on the disk. Empty if that is not possible. */
    static juce::String legalName (const juce::String&);
    juce::Result import (const juce::File&);
    juce::Result exportTo (const juce::File&);

    juce::String getCurrentName() const         { return currentPath.fromLastOccurrenceOf ("/", false, false); }
    juce::String getCurrentFolder() const       { return currentPath.contains ("/") ? currentPath.upToLastOccurrenceOf ("/", false, false) : juce::String(); }
    juce::String getCurrentPath() const         { return currentPath; }
    /** Nothing if it was deleted. */
    std::optional<Entry> getCurrent() const;
    /** By "folder/name", or else the first one with this name. */
    std::optional<Entry> find (const juce::String& pathOrName) const;
    /** True if knobs, scenes or board differ from the preset as it was stored. */
    bool isModified() const;
    /** Makes a scene again what it is in the preset. One that is not there becomes a copy of the first one. */
    void resetScene (int scene);
    bool canResetScene() const                  { return current.has_value(); }
    /** For a loaded project: remembers which preset it started from, without loading it. */
    void setCurrentByPath (const juce::String& path);

    juce::File getFolder() const                { return folder; }

    /** Lets presets and projects from before a pedal or a slot got a new name find it. */
    static void updateNames (juce::XmlElement&);

    /** Every parameter that a preset with these amps stores. */
    juce::Array<juce::RangedAudioParameter*> storedParameters (const AmpRig::Choices&) const;

private:
    static constexpr auto favouritesFile = "Favourites.txt";
    juce::Result setFavourites (const juce::StringArray&) const;

    using Values = std::map<juce::String, float>;   // in the parameters' own units

    struct Preset
    {
        juce::StringArray board;
        Values values;                          // of the first scene. What is missing gets its default
        AmpRig::Choices amps {};
        juce::String missingFile {};
        std::array<juce::String, Scenes::count> sceneNames {};
        std::array<Values, Scenes::count> otherScenes {};       // only of those in use. What is missing is as in the first one
    };

    Values valuesOf (const std::vector<float>&, const AmpRig::Choices&) const;
    /** Of all parameters, 0 to 1. Those that a preset does not store are as they are now. */
    std::vector<float> settingsOf (const Preset&, int scene) const;

    static juce::Result read (const juce::File&, Preset&);
    juce::Result read (const Entry&, Preset&) const;
    Preset capture() const;
    juce::Result write (const juce::File&) const;

    Plugin& plugin;
    const juce::File folder;
    juce::String currentPath;
    std::optional<Preset> current;              // as stored
};
}
