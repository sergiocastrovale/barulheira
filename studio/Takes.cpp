#include "Takes.h"

namespace barulheira
{
namespace
{
juce::String endOf (Part part)      { return " (" + Takes::nameOf (part) + ")"; }
}

Takes::Takes (juce::File n) : note (std::move (n)), folder (defaultFolder())
{
    if (const auto path = note.loadFileAsString().trim(); juce::File::isAbsolutePath (path))
        folder = juce::File (path);
}

juce::File Takes::defaultFolder()
{
    return juce::File::getSpecialLocation (juce::File::userMusicDirectory).getChildFile ("Barulheira");
}

void Takes::setFolder (const juce::File& f, bool remember)
{
    folder = f;

    if (remember && note.getParentDirectory().createDirectory())
        note.replaceWithText (folder.getFullPathName());
}

juce::String Takes::nameOf (Part part)
{
    return std::array { "dry", "chain", "mix", "other" }[(size_t) part];
}

Part Takes::partOf (const juce::File& file)
{
    for (const auto part : { Part::dry, Part::chain, Part::mix })
        if (file.getFileNameWithoutExtension().endsWith (endOf (part)))
            return part;

    return Part::other;
}

juce::String Takes::takeOf (const juce::File& file)
{
    const auto part = partOf (file);
    const auto name = file.getFileNameWithoutExtension();
    return part == Part::other ? name : name.dropLastCharacters (endOf (part).length());
}

std::vector<Take> Takes::find()
{
    std::map<juce::String, Take> found;
    std::map<juce::String, double> known;

    for (const auto& file : folder.findChildFiles (juce::File::findFiles, false, sound_files::formats().getWildcardForAllFormats()))
    {
        const auto key = file.getFullPathName() + "|" + juce::String (file.getSize()) + "|" + juce::String (file.getLastModificationTime().toMilliseconds());
        auto seconds = 0.0;

        if (const auto old = lengths.find (key); old != lengths.end())
            seconds = old->second;
        else if (const std::unique_ptr<juce::AudioFormatReader> reader (sound_files::formats().createReaderFor (file)); reader != nullptr && reader->sampleRate > 0.0)
            seconds = reader->lengthInSamples / reader->sampleRate;

        known[key] = seconds;

        if (seconds <= 0.0)
            continue;           // also one that is still being written

        auto& take = found[takeOf (file)];
        take.name = takeOf (file);
        take.files[(size_t) partOf (file)] = file;
        take.seconds = juce::jmax (take.seconds, seconds);
        take.time = juce::jmax (take.time, file.getLastModificationTime());
    }

    lengths = std::move (known);

    std::vector<Take> takes;
    for (auto& [name, take] : found)
        takes.push_back (std::move (take));

    std::stable_sort (takes.begin(), takes.end(), [] (const Take& a, const Take& b) { return a.time != b.time ? a.time > b.time : a.name.compareNatural (b.name) > 0; });
    return takes;
}

juce::String Takes::nextName (const juce::String& preset) const
{
    auto last = 0;

    for (const auto& file : folder.findChildFiles (juce::File::findFiles, false, "Take *"))
        last = juce::jmax (last, file.getFileName().substring (5).getIntValue());

    return juce::File::createLegalFileName ("Take " + juce::String (last + 1).paddedLeft ('0', 3) + " " + preset).trim();
}

juce::File Takes::fileFor (const juce::String& name, Part part) const
{
    return folder.getChildFile (name + (part == Part::other ? juce::String() : endOf (part)) + ".wav");
}

juce::Result Takes::rename (const Take& take, const juce::String& wanted)
{
    const auto name = juce::File::createLegalFileName (wanted).trim();

    if (name.isEmpty())
        return juce::Result::fail ("Type a name.");

    if (name == take.name)
        return juce::Result::ok();

    const auto target = [&] (const juce::File& file) { return file.getSiblingFile (name + (partOf (file) == Part::other ? juce::String() : endOf (partOf (file))) + file.getFileExtension()); };

    // On Windows and macOS "live" and "Live" are the same file, which is no reason to refuse.
    for (const auto& other : find())
        if (other.name.equalsIgnoreCase (name) && other.name != take.name)
            return juce::Result::fail ("There is a recording with this name.");

    for (const auto& file : take.files)
        if (file != juce::File() && ((target (file).exists() && ! name.equalsIgnoreCase (take.name)) || ! file.moveFileTo (target (file))))
            return juce::Result::fail ("Cannot rename \"" + file.getFileName() + "\".");

    return juce::Result::ok();
}

juce::Result Takes::remove (const Take& take)
{
    for (const auto& file : take.files)
        if (file != juce::File() && ! file.moveToTrash())
            return juce::Result::fail ("Cannot delete \"" + file.getFileName() + "\".");

    return juce::Result::ok();
}
}
