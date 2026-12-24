#include "PresetBrowser.h"
#include "Icons.h"

namespace barulheira
{
namespace
{
/** For searching: small letters without accents. */
juce::String plain (const juce::String& text)
{
    static const auto from = juce::String::fromUTF8 ("áàâãäéèêëíìîïóòôõöúùûüçñ"), to = juce::String ("aaaaaeeeeiiiiooooouuuucn");
    return text.toLowerCase().replaceCharacters (from, to);
}
}

PresetBrowser::Rows::Rows (const juce::String& title)
{
    setTitle (title);
    setModel (this);
    setRowHeight (27);
    setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    getVerticalScrollBar().setColour (juce::ScrollBar::thumbColourId, colour::dim.withAlpha (0.6f));

    // The search field keeps the keyboard.
    setWantsKeyboardFocus (false);
    setMouseClickGrabsKeyboardFocus (false);
}

void PresetBrowser::Rows::paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool)
{
    if (row < getNumRows())
        draw (g, row, { width, height });
}

//==============================================================================
PresetBrowser::PresetBrowser (Plugin& plugin) : presets (plugin.presets)
{
    search.setTitle ("Search presets");
    search.setFont (Look::label (19.0f));
    search.setIndents (10, 7);
    search.setInputRestrictions (60);
    search.onTextChange = [this] { filter(); };

    folders.count = [this] { return (int) groups.size(); };
    folders.draw = [this] (juce::Graphics& g, int row, juce::Rectangle<int> area) { drawGroup (g, row, area); };
    folders.nameOf = [this] (int row) { return juce::isPositiveAndBelow (row, groups.size()) ? groups[(size_t) row].name : juce::String(); };
    folders.onClick = [this] (int row, juce::Point<int>) { setGroup (groups[(size_t) row]); };
    folders.onDoubleClick = [] {};

    list.count = [this] { return (int) shown.size(); };
    list.draw = [this] (juce::Graphics& g, int row, juce::Rectangle<int> area) { drawPreset (g, row, area); };
    list.nameOf = [this] (int row) { return juce::isPositiveAndBelow (row, shown.size()) ? shown[(size_t) row].path() + (shown[(size_t) row].isFavourite ? ", favourite" : "") : juce::String(); };
    list.onClick = [this] (int row, juce::Point<int> at) { click (row, at.x < starWidth); };
    list.onDoubleClick = [this] { setOpen (false); };

    newFolder.onClick = [this] { if (onNewFolder != nullptr) onNewFolder(); };
    close.onClick = [this] { setOpen (false); };

    for (auto* child : std::initializer_list<juce::Component*> { &search, &folders, &list, &newFolder, &close })
        addAndMakeVisible (child);

    setTitle ("Presets");
}

void PresetBrowser::setOpen (bool open)
{
    if (open == isVisible())
        return;

    setVisible (open);

    if (! open)
        return;

    search.setText ({}, false);
    search.setTextToShowWhenEmpty ("Search by name, folder, style or amp", colour::dim);

    if (group.kind != Group::Kind::favourites)
    {
        const auto current = presets.getCurrent();
        group = ! current ? Group { Group::Kind::all, {} }
                          : Group { current->isFactory() ? Group::Kind::factory : Group::Kind::yours, current->folder };

        if (group == Group { Group::Kind::factory, {} })        // only Default
            group = { Group::Kind::all, {} };
    }

    update();
    list.scrollToEnsureRowIsOnscreen (juce::jmax (0, currentRow()));
    search.grabKeyboardFocus();
}

void PresetBrowser::update()
{
    if (! isVisible())
        return;

    using Kind = Group::Kind;
    entries = presets.getEntries();
    groups = { { Kind::all, "All" }, { Kind::favourites, "Favourites" }, { Kind::title, "Factory" } };
    auto loose = false;

    for (const auto& entry : entries)
    {
        if (entry.isFactory() && entry.folder.isNotEmpty() && groups.back().name != entry.folder)
            groups.push_back ({ Kind::factory, entry.folder });

        loose = loose || (! entry.isFactory() && entry.folder.isEmpty());
    }

    const auto own = presets.getFolders();
    if (loose || ! own.isEmpty())
        groups.push_back ({ Kind::title, "Yours" });
    if (loose)
        groups.push_back ({ Kind::yours, {} });
    for (const auto& folder : own)
        groups.push_back ({ Kind::yours, folder });

    // The names of "All" and "Favourites" are only for reading.
    if (group.kind != Kind::all && group.kind != Kind::favourites && std::find (groups.begin(), groups.end(), group) == groups.end())
        group = { Kind::all, {} };

    folders.updateContent();
    folders.repaint();
    filter();
}

void PresetBrowser::filter()
{
    using Kind = Group::Kind;
    const auto words = juce::StringArray::fromTokens (plain (search.getText()), " ", {});
    shown.clear();

    for (const auto& entry : entries)
    {
        auto fits = true;

        if (! search.isEmpty())
        {
            const auto text = plain (entry.path() + " " + entry.genre + " " + entry.amps);
            for (const auto& word : words)
                fits = fits && text.contains (word);
        }
        else if (group.kind == Kind::favourites)
        {
            fits = entry.isFavourite;
        }
        else if (group.kind != Kind::all)
        {
            fits = entry.isFactory() == (group.kind == Kind::factory) && entry.folder == group.name;
        }

        if (fits)
            shown.push_back (entry);
    }

    list.updateContent();
    list.repaint();
    folders.repaint();
    repaint();
}

void PresetBrowser::setSearch (const juce::String& text)
{
    search.setText (text, false);
    filter();
    list.setVerticalPosition (0.0);
}

void PresetBrowser::setGroup (const Group& wanted)
{
    if (wanted.kind == Group::Kind::title)
        return;

    group = wanted;
    setSearch ({});
}

//==============================================================================
bool PresetBrowser::isCurrent (const Presets::Entry& entry) const
{
    return entry.path().equalsIgnoreCase (presets.getCurrentPath());
}

int PresetBrowser::currentRow() const
{
    const auto found = std::find_if (shown.begin(), shown.end(), [this] (const auto& entry) { return isCurrent (entry); });
    return found != shown.end() ? (int) std::distance (shown.begin(), found) : -1;
}

void PresetBrowser::click (int row, bool onStar)
{
    if (! juce::isPositiveAndBelow (row, shown.size()))
        return;

    const auto entry = shown[(size_t) row];     // a copy, because both may update the list

    if (onStar)
    {
        if (onFavourite != nullptr)
            onFavourite (entry, ! entry.isFavourite);
    }
    else if (onLoad != nullptr)
    {
        onLoad (entry);
    }

    list.repaint();
}

bool PresetBrowser::keyPressed (const juce::KeyPress& key)
{
    if (key.isKeyCode (juce::KeyPress::upKey) || key.isKeyCode (juce::KeyPress::downKey))
    {
        const auto step = key.isKeyCode (juce::KeyPress::upKey) ? -1 : 1;
        const auto now = currentRow();
        const auto row = juce::jlimit (0, juce::jmax (0, (int) shown.size() - 1), now < 0 ? 0 : now + step);

        if (row != now)
            click (row, false);

        list.scrollToEnsureRowIsOnscreen (row);
        return true;
    }

    if (key.isKeyCode (juce::KeyPress::returnKey))
    {
        // After typing, Enter takes the first that was found.
        if (! search.isEmpty() && currentRow() < 0)
            click (0, false);

        setOpen (false);
        return true;
    }

    if (key.isKeyCode (juce::KeyPress::escapeKey))
    {
        if (search.isEmpty())
            setOpen (false);
        else
            setSearch ({});

        return true;
    }

    return false;
}

void PresetBrowser::mouseDown (const juce::MouseEvent& e)
{
    if (! panel.contains (e.getPosition()))
        setOpen (false);
}

//==============================================================================
void PresetBrowser::resized()
{
    panel = getLocalBounds().withTrimmedTop (6).withSizeKeepingCentre (700, juce::jmin (560, getHeight() - 12)).withY (6);

    auto area = panel.reduced (14);
    search.setBounds (area.removeFromTop (36));
    area.removeFromTop (12);

    auto left = area.removeFromLeft (180);
    auto buttons = area.removeFromBottom (28);
    left.removeFromBottom (38);
    area.removeFromBottom (10);
    area.removeFromLeft (14);

    newFolder.setBounds (panel.getX() + 14, buttons.getY(), 120, 28);
    close.setBounds (buttons.removeFromRight (90));
    folders.setBounds (left);
    list.setBounds (area);
}

void PresetBrowser::drawGroup (juce::Graphics& g, int row, juce::Rectangle<int> area) const
{
    const auto& entry = groups[(size_t) row];
    const auto text = area.reduced (10, 0);

    if (entry.kind == Group::Kind::title)
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (14.0f));
        g.drawText (entry.name.toUpperCase(), text.withTrimmedTop (6), juce::Justification::centredLeft);
        return;
    }

    const auto isPlain = entry.kind == Group::Kind::all || entry.kind == Group::Kind::favourites;
    const auto chosen = ! search.isEmpty() ? entry.kind == Group::Kind::all : isPlain ? entry.kind == group.kind : entry == group;

    if (chosen)
    {
        g.setColour (colour::line);
        g.fillRoundedRectangle (area.reduced (0, 1).toFloat(), 5.0f);
    }

    g.setColour (chosen ? colour::accent : colour::text);
    g.setFont (Look::label (17.0f));
    g.drawText (entry.name.isEmpty() ? juce::String ("No folder") : entry.name, text, juce::Justification::centredLeft);
}

void PresetBrowser::drawPreset (juce::Graphics& g, int row, juce::Rectangle<int> area) const
{
    const auto& entry = shown[(size_t) row];
    const auto current = isCurrent (entry);

    if (current)
    {
        g.setColour (colour::line);
        g.fillRoundedRectangle (area.reduced (0, 1).toFloat(), 5.0f);
    }

    auto rest = area;
    g.setColour (entry.isFavourite ? colour::accent : colour::dim.withAlpha (0.6f));
    drawIcon (g, entry.isFavourite ? Icon::fullStar : Icon::star, rest.removeFromLeft (starWidth).withSizeKeepingCentre (15, 15).toFloat());
    rest.removeFromRight (10);

    // Where it is from, if the list is of more than one folder.
    auto note = entry.genre;
    if (! search.isEmpty() || group.kind == Group::Kind::all || group.kind == Group::Kind::favourites)
        note = entry.folder + (entry.folder.isNotEmpty() && note.isNotEmpty() ? ", " : "") + note;

    g.setFont (Look::label (15.0f));
    g.setColour (colour::dim);
    g.drawText (note, rest.removeFromRight (190), juce::Justification::centredRight);
    g.setFont (Look::label (17.0f));
    g.setColour (current ? colour::accent : colour::text);
    g.drawText (entry.name, rest, juce::Justification::centredLeft);
}

void PresetBrowser::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor.withAlpha (0.72f));
    g.setColour (colour::raised);
    g.fillRoundedRectangle (panel.toFloat(), 9.0f);
    g.setColour (colour::line.brighter (0.15f));
    g.drawRoundedRectangle (panel.toFloat().reduced (0.5f), 9.0f, 1.0f);

    if (shown.empty())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (17.0f));
        g.drawText (! search.isEmpty() ? "Nothing found" : group.kind == Group::Kind::favourites ? "No favourites yet. Click the star of a preset." : "This folder is empty",
                    list.getBounds().removeFromTop (60), juce::Justification::centred);
    }
}
}
