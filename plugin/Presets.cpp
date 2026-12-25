#include "Presets.h"
#include "Plugin.h"
#include "PresetAssets.h"

namespace barulheira
{
namespace
{
constexpr auto rootTag = "BarulheiraPreset", valueTag = "Value", slotTag = "Slot", sceneTag = "Scene";

struct FactoryPreset
{
    juce::String folder, name, genre;
    juce::StringArray board;
    std::map<juce::String, float> values;
    AmpRig::Choices amps {};
};

juce::StringArray splitBoard (const juce::String& text)
{
    return juce::StringArray::fromTokens (text, ",", {});
}

/** Default first, then what is in presets/, one file for each folder. */
const std::vector<FactoryPreset>& factoryPresets()
{
    static const auto presets = []
    {
        std::vector<FactoryPreset> found { { {}, Presets::defaultName, {}, Board::withAmps (Board::everyPedal()), {}, AmpRig::ofNewProject() } };

        for (int i = 0; i < PresetAssets::namedResourceListSize; ++i)
        {
            auto size = 0;
            const auto* data = PresetAssets::getNamedResource (PresetAssets::namedResourceList[i], size);
            const auto file = juce::JSON::parse (juce::String::fromUTF8 (data, size));
            const auto* list = file["presets"].getArray();
            jassert (list != nullptr);

            for (int k = 0; list != nullptr && k < list->size(); ++k)
            {
                const auto& entry = list->getReference (k);
                FactoryPreset preset { file["folder"].toString(), entry["name"].toString(), entry["genre"].toString(), splitBoard (entry["board"].toString()), {}, {} };

                if (const auto* values = entry["values"].getDynamicObject())
                    for (const auto& value : values->getProperties())
                        preset.values[value.name.toString()] = (float) value.value;

                if (const auto* amps = entry["amps"].getArray())
                    for (int slot = 0; slot < juce::jmin (amps->size(), AmpRig::slots); ++slot)
                        preset.amps[(size_t) slot] = { amps->getReference (slot)["amp"].toString(), amps->getReference (slot)["cab"].toString(), nullptr };

                found.push_back (std::move (preset));
            }
        }

        return found;
    }();

    return presets;
}

/** What the amps were called before version 1.0 was released. */
const std::map<juce::String, juce::String>& formerAmps()
{
    static const std::map<juce::String, juce::String> names {
        { "trovoada", "marechal_800_2203" }, { "protesto", "marechal_800_2205" }, { "vidro", "fenda_dupla" }, { "maresia", "fenda_vibrante" },
        { "quintal", "fenda_principe" }, { "sino", "voz_30" }, { "palito", "sem_igual_30" }, { "lava", "solnado_100" },
        { "bloco", "ervilha_5150" }, { "motim", "helena_5150_3" }, { "marco", "banco_2c" }, { "estrela", "banco_estrelado" },
        { "cordel", "feiticeiro_002" }, { "olhar", "frito_be_100" }, { "baile", "bom_silva" }, { "gelo", "orlando_jc_120" } };
    return names;
}
}

juce::File Presets::defaultFolder()
{
   #if JUCE_MAC
    return juce::File ("~/Library/Audio/Presets/Barulheira");
   #else
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory).getChildFile ("Barulheira/Presets");
   #endif
}

Presets::Presets (Plugin& p, juce::File f) : plugin (p), folder (std::move (f))
{
}

juce::Array<juce::RangedAudioParameter*> Presets::storedParameters (const AmpRig::Choices& choices) const
{
    juce::StringArray left { "input", "limiter", "bypass", Scenes::parameterID };
    if (AmpRig::count (choices) < 2)
        left.add ("mono");

    juce::Array<juce::RangedAudioParameter*> result;

    for (auto* p : plugin.getParameters())
        if (auto* parameter = dynamic_cast<juce::RangedAudioParameter*> (p))
            if (! left.contains (parameter->getParameterID()))
                result.add (parameter);

    return result;
}

std::vector<Presets::Entry> Presets::getEntries() const
{
    std::vector<Entry> entries;

    for (const auto& preset : factoryPresets())
    {
        juce::StringArray amps;
        for (const auto& choice : preset.amps)
            if (const auto* type = findAmpType (choice.amp))
                amps.add (type->name);

        entries.push_back ({ preset.name, {}, preset.folder, preset.genre, amps.joinIntoString (" ") });
    }

    const auto add = [&entries] (const juce::File& place, const juce::String& inFolder)
    {
        auto files = place.findChildFiles (juce::File::findFiles, false, juce::String ("*") + fileExtension);
        files.sort();

        for (const auto& file : files)
            entries.push_back ({ file.getFileNameWithoutExtension(), file, inFolder, {} });
    };

    add (folder, {});
    for (const auto& name : getFolders())
        add (folder.getChildFile (name), name);

    const auto favourites = getFavourites();
    for (auto& entry : entries)
        entry.isFavourite = favourites.contains (entry.path(), true);

    return entries;
}

juce::StringArray Presets::getFavourites() const
{
    juce::StringArray paths;
    paths.addLines (folder.getChildFile (favouritesFile).loadFileAsString());
    paths.trim();
    paths.removeEmptyStrings();
    return paths;
}

juce::Result Presets::setFavourites (const juce::StringArray& paths) const
{
    const auto file = folder.getChildFile (favouritesFile);

    if (const auto made = folder.createDirectory(); made.failed())
        return made;

    return file.replaceWithText (paths.joinIntoString ("\n") + "\n") ? juce::Result::ok() : juce::Result::fail ("Cannot write \"" + file.getFullPathName() + "\".");
}

juce::Result Presets::setFavourite (const Entry& entry, bool wanted)
{
    auto paths = getFavourites();
    paths.removeString (entry.path(), true);

    if (wanted)
        paths.add (entry.path());

    const auto result = setFavourites (paths);
    plugin.sendChangeMessage();
    return result;
}

juce::StringArray Presets::getFolders() const
{
    juce::StringArray names;

    for (const auto& place : folder.findChildFiles (juce::File::findDirectories, false))
        if (! place.isHidden() && ! place.getFileName().startsWithChar ('.'))
            names.add (place.getFileName());

    names.sortNatural();
    return names;
}

std::optional<Presets::Entry> Presets::find (const juce::String& pathOrName) const
{
    const auto entries = getEntries();

    for (const auto& entry : entries)
        if (entry.path().equalsIgnoreCase (pathOrName))
            return entry;

    for (const auto& entry : entries)
        if (entry.name.equalsIgnoreCase (pathOrName))
            return entry;

    return {};
}

std::optional<Presets::Entry> Presets::getCurrent() const
{
    for (const auto& entry : getEntries())
        if (entry.path().equalsIgnoreCase (currentPath))
            return entry;

    return {};
}

//==============================================================================
void Presets::updateNames (juce::XmlElement& xml)
{
    // Pelo was called Hairy before version 1.0 was released.
    auto board = juce::StringArray::fromTokens (xml.getStringAttribute ("board"), ",", {});
    if (const auto at = board.indexOf ("hairy"); at >= 0)
    {
        board.set (at, "pelo");
        xml.setAttribute ("board", board.joinIntoString (","));
    }

    for (auto* child : xml.getChildIterator())
        if (const auto id = child->getStringAttribute ("id"); id.startsWith ("hairy_"))
            child->setAttribute ("id", "pelo_" + id.fromFirstOccurrenceOf ("_", false, false));

    // Amps had three slots before version 1.0 was released: left, centre and right. The first two in use are kept.
    juce::StringArray used;
    for (const juce::String slot : { "left", "centre", "right" })
        if (const auto* child = xml.getChildByAttribute ("name", slot); xml.getStringAttribute (slot + "_amp").isNotEmpty() || (child != nullptr && child->hasTagName (slotTag)))
            used.add (slot);

    for (int i = 0; i < juce::jmin (AmpRig::slots, used.size()); ++i)
    {
        const auto now = AmpRig::slotID (i);

        for (const auto* what : { "_amp", "_cab", "_file", "_sound" })
            if (xml.hasAttribute (used[i] + what))
                xml.setAttribute (now + what, xml.getStringAttribute (used[i] + what));

        for (auto* child : xml.getChildIterator())
        {
            if (child->hasTagName (slotTag) && child->getStringAttribute ("name") == used[i])
                child->setAttribute ("name", now);
            else if (const auto id = child->getStringAttribute ("id"); id.startsWith (used[i] + "_"))
                child->setAttribute ("id", now + id.substring (used[i].length()));
        }
    }

    // The amps got other names before version 1.0 was released.
    const auto rename = [] (juce::XmlElement& element, const juce::String& attribute)
    {
        if (const auto found = formerAmps().find (element.getStringAttribute (attribute)); found != formerAmps().end())
            element.setAttribute (attribute, found->second);
    };

    for (int i = 0; i < AmpRig::slots; ++i)
        rename (xml, AmpRig::slotID (i) + "_amp");

    for (auto* child : xml.getChildIterator())
    {
        if (child->hasTagName (slotTag))
            rename (*child, "amp");

        // Like amp1_vidro_volume
        const auto id = child->getStringAttribute ("id");
        const auto slot = id.upToFirstOccurrenceOf ("_", true, false), rest = id.substring (slot.length());
        const auto found = formerAmps().find (rest.upToFirstOccurrenceOf ("_", false, false));

        if (found != formerAmps().end() && (slot == "amp1_" || slot == "amp2_"))
            child->setAttribute ("id", slot + found->second + rest.fromFirstOccurrenceOf ("_", true, false));
    }

    const auto set = [&xml] (const juce::String& id, double value)
    {
        auto* child = xml.getChildByAttribute ("id", id);

        if (child == nullptr)
        {
            child = xml.createNewChildElement (xml.hasTagName (rootTag) ? valueTag : "PARAM");
            child->setAttribute ("id", id);
        }

        child->setAttribute ("value", value);
    };

    // Two of them always played side by side, which now takes stereo.
    if (used.size() > 1)
        set ("mono", 0.0);

    // Before amps had a Pan, the first of two was always left and the second right.
    const auto isLoaded = [&xml] (const juce::String& slot)
    {
        const auto* child = xml.getChildByAttribute ("name", slot);
        return xml.getStringAttribute (slot + "_amp").isNotEmpty() || (child != nullptr && child->hasTagName (slotTag));
    };

    if (isLoaded (AmpRig::slotID (0)) && isLoaded (AmpRig::slotID (1)) && xml.getChildByAttribute ("id", "amp1_pan") == nullptr)
    {
        set ("amp1_pan", -100.0);
        set ("amp2_pan", 100.0);
    }
}

juce::Result Presets::read (const juce::File& file, Preset& preset)
{
    const auto xml = juce::parseXML (file);

    if (xml == nullptr || ! xml->hasTagName (rootTag))
        return juce::Result::fail ("\"" + file.getFileName() + "\" is not a Barulheira preset, or it is damaged.");

    updateNames (*xml);
    preset.board = splitBoard (xml->getStringAttribute ("board"));

    const auto readValues = [] (const juce::XmlElement& parent, Values& values)
    {
        for (const auto* child : parent.getChildWithTagNameIterator (valueTag))
            if (const auto value = child->getDoubleAttribute ("value"); std::isfinite (value))
                values[child->getStringAttribute ("id")] = (float) value;
    };

    readValues (*xml, preset.values);

    for (const auto* child : xml->getChildWithTagNameIterator (sceneTag))
    {
        const auto scene = child->getIntAttribute ("number") - 1;

        if (! juce::isPositiveAndBelow (scene, Scenes::count))
            continue;

        preset.sceneNames[(size_t) scene] = child->getStringAttribute ("name");

        if (scene > 0)
        {
            preset.otherScenes[(size_t) scene] = preset.values;
            readValues (*child, preset.otherScenes[(size_t) scene]);
        }
    }

    for (const auto* child : xml->getChildWithTagNameIterator (slotTag))
    {
        for (int slot = 0; slot < AmpRig::slots; ++slot)
        {
            if (child->getStringAttribute ("name") != AmpRig::slotID (slot))
                continue;

            auto& choice = preset.amps[(size_t) slot];
            choice = { child->getStringAttribute ("amp"), child->getStringAttribute ("cab"), nullptr };

            if (choice.cab == CabFile::cabID)
            {
                const auto path = child->getStringAttribute ("file");
                juce::String why;
                choice.file = juce::File::isAbsolutePath (path) ? CabFile::read (juce::File (path), why) : nullptr;

                // Without a cabinet an amp only sounds harsh, so it gets the one that goes with it.
                if (choice.file == nullptr)
                {
                    preset.missingFile = path;
                    const auto* type = findAmpType (choice.amp);
                    choice.cab = type != nullptr ? type->cab : juce::String();
                }
            }
        }
    }

    return juce::Result::ok();
}

juce::Result Presets::read (const Entry& entry, Preset& preset) const
{
    if (! entry.isFactory())
        return read (entry.file, preset);

    for (const auto& factory : factoryPresets())
    {
        if (entry.name == factory.name)
        {
            preset = { factory.board, factory.values, factory.amps };
            return juce::Result::ok();
        }
    }

    return juce::Result::fail ("There is no preset called \"" + entry.name + "\".");
}

Presets::Values Presets::valuesOf (const std::vector<float>& settings, const AmpRig::Choices& amps) const
{
    Values values;

    for (const auto* p : storedParameters (amps))
        values[p->getParameterID()] = p->convertFrom0to1 (plugin.scenes.belongs (p->getParameterIndex()) ? settings[(size_t) p->getParameterIndex()] : p->getValue());

    return values;
}

std::vector<float> Presets::settingsOf (const Preset& preset, int scene) const
{
    const auto& other = preset.otherScenes[(size_t) scene];
    const auto& values = other.empty() ? preset.values : other;
    std::vector<float> settings;

    for (const auto* p : plugin.getParameters())
        settings.push_back (p->getValue());

    for (const auto* p : storedParameters (preset.amps))
    {
        const auto stored = values.find (p->getParameterID());
        settings[(size_t) p->getParameterIndex()] = stored != values.end() ? p->convertTo0to1 (stored->second) : p->getDefaultValue();
    }

    return settings;
}

Presets::Preset Presets::capture() const
{
    Preset preset { plugin.getBoard().getOrder(), {}, plugin.getAmps().get() };
    preset.values = valuesOf (*plugin.scenes.get (0), preset.amps);

    for (int scene = 0; scene < Scenes::count; ++scene)
    {
        preset.sceneNames[(size_t) scene] = plugin.scenes.getName (scene);

        if (const auto settings = scene > 0 ? plugin.scenes.get (scene) : nullptr)
            preset.otherScenes[(size_t) scene] = valuesOf (*settings, preset.amps);
    }

    return preset;
}

juce::Result Presets::write (const juce::File& file) const
{
    const auto preset = capture();
    juce::XmlElement xml (rootTag);
    xml.setAttribute ("version", 1);
    xml.setAttribute ("board", preset.board.joinIntoString (","));

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        if (const auto& choice = preset.amps[(size_t) slot]; choice.amp.isNotEmpty())
        {
            auto* child = xml.createNewChildElement (slotTag);
            child->setAttribute ("name", AmpRig::slotID (slot));
            child->setAttribute ("amp", choice.amp);
            child->setAttribute ("cab", choice.cab);
            if (choice.file != nullptr)
                child->setAttribute ("file", choice.file->path);
        }
    }

    const auto add = [] (juce::XmlElement& parent, const juce::String& id, float value)
    {
        auto* child = parent.createNewChildElement (valueTag);
        child->setAttribute ("id", id);
        child->setAttribute ("value", value);
    };

    for (const auto& [id, value] : preset.values)
        add (xml, id, value);

    // Versions before 1.3 do not look at these, and play the first scene.
    for (int scene = 0; scene < Scenes::count; ++scene)
    {
        const auto& name = preset.sceneNames[(size_t) scene];
        const auto& values = preset.otherScenes[(size_t) scene];

        if (name.isEmpty() && values.empty())
            continue;

        auto* child = xml.createNewChildElement (sceneTag);
        child->setAttribute ("number", scene + 1);
        child->setAttribute ("name", name);

        for (const auto& [id, value] : values)
            if (! juce::exactlyEqual (value, preset.values.at (id)))
                add (*child, id, value);
    }

    if (const auto made = file.getParentDirectory().createDirectory(); made.failed())
        return made;

    return xml.writeTo (file) ? juce::Result::ok() : juce::Result::fail ("Cannot write \"" + file.getFullPathName() + "\".");
}

//==============================================================================
juce::Result Presets::load (const Entry& entry)
{
    Preset preset;

    if (const auto result = read (entry, preset); result.failed())
        return result;

    const auto settings = settingsOf (preset, 0);

    for (auto* p : storedParameters (preset.amps))
        if (const auto value = settings[(size_t) p->getParameterIndex()]; ! juce::approximatelyEqual (value, p->getValue()))
            turn (*p, value);

    Scenes::State scenes;
    scenes.names = preset.sceneNames;
    for (int scene = 1; scene < Scenes::count; ++scene)
        if (! preset.otherScenes[(size_t) scene].empty())
            scenes.others[(size_t) scene] = std::make_shared<const std::vector<float>> (settingsOf (preset, scene));

    plugin.scenes.setState (scenes);

    if (preset.board != plugin.getBoard().getOrder() || preset.amps != plugin.getAmps().get())
        plugin.setBoard (preset.board, preset.amps);

    const auto missing = preset.missingFile;

    currentPath = entry.path();
    current = std::move (preset);
    plugin.sendChangeMessage();
    return missing.isEmpty() ? juce::Result::ok()
                             : juce::Result::fail ("The preset is loaded, but \"" + missing + "\" is missing. The usual cabinet of the amp takes its place.");
}

juce::Result Presets::step (int direction)
{
    const auto entries = getEntries();
    const auto count = (int) entries.size();
    auto at = direction > 0 ? -1 : 0;

    for (int i = 0; i < count; ++i)
        if (entries[(size_t) i].path().equalsIgnoreCase (currentPath))
            at = i;

    return load (entries[(size_t) ((at + direction + count) % count)]);
}

/** Empty if nothing of it can be the name of a file. */
juce::String Presets::legalName (const juce::String& wanted)
{
    // Windows takes away dots at the end, and folders with one in front are hidden elsewhere.
    return juce::File::createLegalFileName (wanted.trim()).substring (0, 60).trimCharactersAtStart (". ").trimCharactersAtEnd (". ");
}

juce::Result Presets::save (const juce::String& wantedName, bool replace, const juce::String& inFolder)
{
    const auto name = legalName (wantedName);

    if (name.isEmpty())
        return juce::Result::fail ("Please type a name.");

    for (const auto& factory : factoryPresets())
        if (factory.name.equalsIgnoreCase (name))
            return juce::Result::fail ("\"" + factory.name + "\" is a factory preset. Please choose another name.");

    const Entry entry { name, folder.getChildFile (inFolder).getChildFile (name + fileExtension), inFolder, {} };

    if (entry.file.existsAsFile() && ! replace)
        return juce::Result::fail ("\"" + entry.path() + "\" already exists.");

    if (const auto result = write (entry.file); result.failed())
        return result;

    currentPath = entry.path();
    current = capture();
    plugin.sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Presets::createFolder (const juce::String& wantedName)
{
    const auto name = legalName (wantedName);

    if (name.isEmpty())
        return juce::Result::fail ("Please type a name.");

    if (getFolders().contains (name, true))
        return juce::Result::fail ("There is already a folder called \"" + name + "\".");

    const auto result = folder.getChildFile (name).createDirectory();
    plugin.sendChangeMessage();
    return result;
}

juce::Result Presets::removeFolder (const juce::String& name)
{
    const auto place = folder.getChildFile (name);

    if (! getFolders().contains (name))
        return juce::Result::fail ("There is no folder called \"" + name + "\".");

    // Only to the recycle bin, because there may be more in it than we know of. An empty one can go at once.
    if (! place.moveToTrash() && (place.getNumberOfChildFiles (juce::File::findFilesAndDirectories) > 0 || ! place.deleteFile()))
        return juce::Result::fail ("Cannot move \"" + place.getFullPathName() + "\" to the recycle bin.");

    auto favourites = getFavourites();
    const auto count = favourites.size();
    for (int i = count; --i >= 0;)
        if (favourites[i].startsWithIgnoreCase (name + "/"))
            favourites.remove (i);
    if (favourites.size() != count)
        setFavourites (favourites);

    if (! getCurrent())
        current.reset();

    plugin.sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Presets::move (const Entry& entry, const juce::String& toFolder)
{
    if (entry.isFactory())
        return juce::Result::fail ("Factory presets stay where they are.");

    const Entry moved { entry.name, folder.getChildFile (toFolder).getChildFile (entry.file.getFileName()), toFolder, {} };

    if (moved.file == entry.file)
        return juce::Result::ok();

    if (moved.file.exists())
        return juce::Result::fail ("\"" + moved.path() + "\" already exists.");

    if (! entry.file.moveFileTo (moved.file))
        return juce::Result::fail ("Cannot move \"" + entry.file.getFullPathName() + "\".");

    if (auto favourites = getFavourites(); favourites.contains (entry.path(), true))
    {
        favourites.set (favourites.indexOf (entry.path(), true), moved.path());
        setFavourites (favourites);
    }

    if (entry.path() == currentPath)
        currentPath = moved.path();

    plugin.sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Presets::remove (const Entry& entry)
{
    if (entry.isFactory())
        return juce::Result::fail ("Factory presets cannot be deleted.");

    // To the recycle bin, so a slip of the mouse can be undone.
    if (! entry.file.moveToTrash() && ! entry.file.deleteFile())
        return juce::Result::fail ("Cannot delete \"" + entry.file.getFullPathName() + "\".");

    if (auto favourites = getFavourites(); favourites.contains (entry.path(), true))
    {
        favourites.removeString (entry.path(), true);
        setFavourites (favourites);
    }

    if (entry.path() == currentPath)
        current.reset();

    plugin.sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Presets::import (const juce::File& file)
{
    Preset preset;

    if (const auto result = read (file, preset); result.failed())
        return result;

    auto name = file.getFileNameWithoutExtension();

    if (find (name))
        name = folder.getNonexistentChildFile (name + " imported", fileExtension).getFileNameWithoutExtension();

    const auto copy = folder.getChildFile (name + fileExtension);

    if (const auto made = folder.createDirectory(); made.failed())
        return made;

    if (! file.copyFileTo (copy))
        return juce::Result::fail ("Cannot write \"" + copy.getFullPathName() + "\".");

    return load ({ name, copy, {}, {} });
}

juce::Result Presets::exportTo (const juce::File& file)
{
    return write (file.withFileExtension (fileExtension));
}

//==============================================================================
bool Presets::isModified() const
{
    if (! current)
        return true;

    if (current->board != plugin.getBoard().getOrder() || current->amps != plugin.getAmps().get())
        return true;

    const auto stored = storedParameters (current->amps);

    for (int scene = 0; scene < Scenes::count; ++scene)
    {
        if (current->sceneNames[(size_t) scene] != plugin.scenes.getName (scene) || (scene > 0 && current->otherScenes[(size_t) scene].empty() == plugin.scenes.isUsed (scene)))
            return true;

        if (const auto now = plugin.scenes.get (scene))
        {
            const auto settings = settingsOf (*current, scene);

            for (const auto* p : stored)
            {
                const auto index = (size_t) p->getParameterIndex();

                if (std::abs (settings[index] - (plugin.scenes.belongs ((int) index) ? (*now)[index] : p->getValue())) > 0.0015f)
                    return true;
            }
        }
    }

    return false;
}

void Presets::resetScene (int scene)
{
    if (! current)
        return;

    const auto isStored = scene == 0 || ! current->otherScenes[(size_t) scene].empty();
    auto values = isStored ? std::make_shared<const std::vector<float>> (settingsOf (*current, scene)) : nullptr;

    // One that is not in the preset, but plays, goes on as the first one.
    if (! isStored && scene == plugin.scenes.getCurrent())
        plugin.scenes.set (scene, plugin.scenes.get (0));

    plugin.scenes.set (scene, values);
    plugin.scenes.setName (scene, current->sceneNames[(size_t) scene]);
}

void Presets::setCurrentByPath (const juce::String& path)
{
    currentPath = path;
    current.reset();

    // Projects from before there were folders only know the name.
    if (const auto entry = find (path))
    {
        currentPath = entry->path();

        if (Preset preset; read (*entry, preset).wasOk())
            current = std::move (preset);
    }
}
}
