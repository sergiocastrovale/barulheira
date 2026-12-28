#include "DrumView.h"

#include <map>

namespace barulheira
{
namespace
{
constexpr int inset = 8, plusWidth = 34, gap = 5, narrowest = 66, mostRows = 3;
constexpr auto songEnding = ".drums";

/** What a song of this many parts could go on with. */
DrumSong::Part nextPart (const std::vector<DrumSong::Part>& parts, const juce::String& groove)
{
    static const DrumSong::Part usual[] { { "Intro", {}, 0, 4, true }, { "Verse", {}, 0, 8, true }, { "Chorus", {}, 1, 8, true }, { "Verse", {}, 0, 8, true },
                                          { "Chorus", {}, 1, 8, true }, { "Bridge", {}, 0, 8, true }, { "Chorus", {}, 1, 8, true }, { "Outro", {}, 0, 4, true } };
    auto part = parts.size() < std::size (usual) ? usual[parts.size()] : DrumSong::Part { "Part " + juce::String ((int) parts.size() + 1), {}, 0, 8, true };
    part.groove = parts.empty() ? groove : parts.back().groove;
    return part;
}

juce::String nameOf (const juce::String& groovePath)        { return Groove::find (groovePath).path().replace ("/", ": "); }
}

//==============================================================================
DrumLane::DrumLane (Studio& s, Ask a) : studio (s), ask (std::move (a))
{
    setTitle ("Drums");
}

void DrumLane::change (const std::function<void (DrumSong&)>& what)
{
    auto settings = studio.getSettings();
    what (settings.drums);
    studio.setSettings (settings);
    selected = juce::jlimit (0, juce::jmax (0, (int) song().parts.size() - 1), selected);
    refresh();
}

void DrumLane::select (int part)
{
    selected = juce::jlimit (0, juce::jmax (0, (int) song().parts.size() - 1), part);
    repaint();
}

void DrumLane::refresh()
{
    auto& drums = studio.getDrums();
    const auto plays = studio.isPlaying();
    const Shown now { studio.getRevision(), drums.getPart(), drums.getBar(), plays ? (int) (4.0 * drums.getBeat()) : -1, drums.getWantedPart(), drums.getRepeated(), drums.isInFill(), plays };

    if (! (now == shown))
    {
        shown = now;
        repaint();
        setTooltip (song().usesParts ? "Click a part to go there. Drag it to another place. Right-click for bars, fill, repeat and name" : "What the drummer plays, from the left to the right");
    }
}

//==============================================================================
int DrumLane::rowsOfParts() const
{
    const auto count = (int) song().parts.size();
    for (int rows = 1; rows < mostRows; ++rows)
        if ((getWidth() - 2 * inset - plusWidth) / juce::jmax (1, (count + rows - 1) / rows) >= narrowest + gap)
            return rows;

    return mostRows;
}

/** In rows, wider with more bars. */
juce::Rectangle<int> DrumLane::boundsOf (int part) const
{
    const auto& parts = song().parts;
    const auto count = (int) parts.size(), rows = rowsOfParts(), perRow = juce::jmax (1, (count + rows - 1) / rows);
    const auto row = count == 0 ? 0 : juce::jmin (part, count - 1) / perRow, first = row * perRow, last = juce::jmin (count, first + perRow);
    const auto area = getLocalBounds().reduced (inset);
    const auto height = (area.getHeight() - gap * (rows - 1)) / rows, y = area.getY() + row * (height + gap);

    // Only a full row is as wide as the lane.
    const auto space = area.getWidth() - plusWidth - gap;
    auto weights = 0.0;
    for (int i = first; i < last; ++i)
        weights += std::sqrt (parts[(size_t) i].bars);

    const auto spare = (double) (space - (last - first) * narrowest);
    auto x = (double) area.getX();
    auto width = 0.0;

    for (int i = first; i <= part && i < last; ++i)
    {
        x += width;
        width = juce::jmin (190.0, narrowest + spare * std::sqrt (parts[(size_t) i].bars) / weights);
    }

    if (part < count)
        return juce::Rectangle<int> (juce::roundToInt (x), y, juce::roundToInt (width) - gap, height);

    return { juce::roundToInt (x + width), y, plusWidth, height };
}

int DrumLane::partAt (juce::Point<int> at) const
{
    for (int i = 0; i <= (int) song().parts.size(); ++i)
        if (boundsOf (i).contains (at))
            return i;

    return -1;
}

void DrumLane::addPart()
{
    if ((int) song().parts.size() >= DrumSong::mostParts)
        return;

    change ([] (DrumSong& s) { s.parts.push_back (nextPart (s.parts, s.groove)); });
    select ((int) song().parts.size() - 1);
}

void DrumLane::startSong()
{
    studio.getDrums().repeat (-1);
    change ([] (DrumSong& s)
    {
        s.usesParts = true;
        s.parts.clear();
        for (int i = 0; i < 3; ++i)
            s.parts.push_back (nextPart (s.parts, s.groove));
    });
    select (0);
}

void DrumLane::movePart (int from, int to)
{
    const auto count = (int) song().parts.size();
    if (! juce::isPositiveAndBelow (from, count) || ! juce::isPositiveAndBelow (to, count) || from == to)
        return;

    change ([from, to] (DrumSong& s)
    {
        const auto part = s.parts[(size_t) from];
        s.parts.erase (s.parts.begin() + from);
        s.parts.insert (s.parts.begin() + to, part);
    });
    select (to);
}

void DrumLane::rename (int part)
{
    if (juce::isPositiveAndBelow (part, song().parts.size()))
        ask ("Name of the part. Enter keeps it, Esc does not.", song().parts[(size_t) part].name, [this, part] (const juce::String& name)
        {
            change ([part, &name] (DrumSong& s) { if (juce::isPositiveAndBelow (part, s.parts.size())) s.parts[(size_t) part].name = name.substring (0, 40); });
        });
}

juce::PopupMenu DrumLane::createMenu (int index)
{
    juce::PopupMenu menu, bars;
    if (! juce::isPositiveAndBelow (index, song().parts.size()))
        return menu;

    const auto part = song().parts[(size_t) index];
    const auto edit = [this, index] (std::function<void (DrumSong::Part&)> what)
    {
        change ([index, what = std::move (what)] (DrumSong& s) { if (juce::isPositiveAndBelow (index, s.parts.size())) what (s.parts[(size_t) index]); });
    };

    menu.addSectionHeader (part.name);
    for (const auto count : { 1, 2, 3, 4, 6, 8, 12, 16, 24, 32 })
        bars.addItem (juce::String (count), true, part.bars == count, [edit, count] { edit ([count] (auto& p) { p.bars = count; }); });
    menu.addSubMenu ("Bars", bars);
    menu.addItem ("Fill at the end", true, part.fill, [edit] { edit ([] (auto& p) { p.fill = ! p.fill; }); });
    menu.addItem ("Repeat this part", true, studio.getDrums().getRepeated() == index, [this, index]
    {
        auto& drums = studio.getDrums();
        drums.repeat (drums.getRepeated() == index ? -1 : index);
        refresh();
    });
    menu.addItem ("Rename", [this, index] { rename (index); });
    menu.addItem ("Copy", (int) song().parts.size() < DrumSong::mostParts, false, [this, index, part]
    {
        change ([index, part] (DrumSong& s) { s.parts.insert (s.parts.begin() + juce::jmin (index + 1, (int) s.parts.size()), part); });
        select (index + 1);
    });
    menu.addSeparator();
    menu.addItem ("Remove", song().parts.size() > 1, false, [this, index] { change ([index] (DrumSong& s) { if (juce::isPositiveAndBelow (index, s.parts.size())) s.parts.erase (s.parts.begin() + index); }); });
    return menu;
}

//==============================================================================
void DrumLane::mouseDown (const juce::MouseEvent& e)
{
    dragged = target = -1;

    if (! song().usesParts)
        return;

    const auto part = partAt (e.getPosition());

    if (! juce::isPositiveAndBelow (part, song().parts.size()))
        return;

    select (part);

    if (e.mods.isPopupMenu())
    {
        auto menu = createMenu (part);
        menu.setLookAndFeel (&getLookAndFeel());
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withMousePosition().withDeletionCheck (*this));
        return;
    }

    dragged = part;
}

void DrumLane::mouseDrag (const juce::MouseEvent& e)
{
    if (dragged < 0 || ! e.mouseWasDraggedSinceMouseDown())
        return;

    if (const auto over = partAt (e.getPosition());
        std::exchange (target, over < 0 ? target : juce::jmin (over, (int) song().parts.size() - 1)) != target)
        repaint();
}

void DrumLane::mouseUp (const juce::MouseEvent& e)
{
    const auto from = std::exchange (dragged, -1), to = std::exchange (target, -1);

    if (e.mods.isPopupMenu() || ! song().usesParts)
        return;

    if (e.mouseWasDraggedSinceMouseDown())
    {
        movePart (from, to);
        repaint();
    }
    else if (from >= 0)
    {
        studio.getDrums().jumpTo (from);
        refresh();
    }
    else if (partAt (e.getPosition()) == (int) song().parts.size())
    {
        addPart();
    }
}

void DrumLane::mouseDoubleClick (const juce::MouseEvent& e)
{
    if (song().usesParts)
        rename (partAt (e.getPosition()));
}

//==============================================================================
void DrumLane::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    g.setColour (colour::strip);
    g.fillRoundedRectangle (area, 8.0f);
    g.setColour (colour::line);
    g.drawRoundedRectangle (area.reduced (0.5f), 8.0f, 1.0f);

    if (! studio.hasBacking())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (19.0f));
        g.drawText (studio.isLoading() ? "The drummer is setting up..." : "The drums need an open sound card", area, juce::Justification::centred, false);
        return;
    }

    if (song().usesParts)
        paintParts (g);
    else
        paintGroove (g, area.reduced ((float) inset, 6.0f));
}

/** A dot for each hit, larger when it is louder. */
void DrumLane::paintGroove (juce::Graphics& g, juce::Rectangle<float> area) const
{
    const auto& groove = Groove::find (song().groove);
    const auto& bars = groove.ways[(size_t) song().way];

    std::vector<Drum> rows;
    for (const auto drum : { Drum::china, Drum::crash2, Drum::crash1, Drum::bell, Drum::ride, Drum::open, Drum::hat, Drum::tom1, Drum::tom2, Drum::tom3, Drum::tom4, Drum::snare, Drum::kick })
        for (const auto& bar : bars)
            if (std::any_of (bar.begin(), bar.end(), [drum] (const Groove::Hit& hit) { return hit.drum == drum; }) && (rows.empty() || rows.back() != drum))
                rows.push_back (drum);

    if (rows.empty())
        return;

    static const std::map<Drum, const char*> names { { Drum::kick, "KICK" }, { Drum::snare, "SNARE" }, { Drum::hat, "HI-HAT" }, { Drum::open, "OPEN" }, { Drum::tom1, "TOM 1" }, { Drum::tom2, "TOM 2" }, { Drum::tom3, "TOM 3" },
                                                     { Drum::tom4, "TOM 4" }, { Drum::crash1, "CRASH" }, { Drum::crash2, "CRASH 2" }, { Drum::ride, "RIDE" }, { Drum::bell, "BELL" }, { Drum::china, "CHINA" } };
    const auto labels = area.removeFromLeft (64.0f);
    const auto height = area.getHeight() / (float) rows.size(), barWidth = area.getWidth() / (float) bars.size(), beatWidth = barWidth / (float) groove.beats;
    const auto radius = juce::jmin (7.0f, 0.36f * height);

    for (int b = 0; b <= groove.beats * (int) bars.size(); ++b)
    {
        g.setColour (b % groove.beats == 0 ? colour::line.brighter (0.25f) : colour::line);
        g.fillRect (area.getX() + (float) b * beatWidth, area.getY(), 1.0f, area.getHeight());
    }

    const auto plays = studio.isPlaying();
    const auto nowBar = shown.bar >= 0 ? shown.bar % (int) bars.size() : 0;

    if (plays)
    {
        g.setColour (colour::accent.withAlpha (0.18f));
        g.fillRect (area.getX() + (float) nowBar * barWidth + 0.25f * (float) shown.step * beatWidth, area.getY(), 0.25f * beatWidth, area.getHeight());
    }

    for (size_t r = 0; r < rows.size(); ++r)
    {
        const auto y = area.getY() + ((float) r + 0.5f) * height;
        g.setColour (colour::dim);
        g.setFont (Look::label (juce::jmin (15.0f, height)));
        g.drawText (names.at (rows[r]), labels.withY (y - 9.0f).withHeight (18.0f), juce::Justification::centredLeft, false);

        for (size_t b = 0; b < bars.size(); ++b)
        {
            for (const auto& hit : bars[b])
            {
                if (hit.drum != rows[r])
                    continue;

                const auto x = area.getX() + (float) b * barWidth + ((float) hit.beat + 0.125f) * beatWidth;
                const auto isNow = plays && (int) b == nowBar && shown.step == (int) (4.0 * hit.beat);
                g.setColour (isNow ? colour::accent : colour::text.withAlpha (0.35f + 0.65f * hit.strength));
                g.fillEllipse (juce::Rectangle<float> (2.0f * radius, 2.0f * radius).withCentre ({ x, y }).reduced (radius * (1.0f - hit.strength) * 0.6f));
            }
        }
    }

    if (plays && (shown.fill || studio.getDrums().isFillComing()))
    {
        g.setColour (shown.fill ? colour::accent : colour::dim);
        g.setFont (Look::label (34.0f));
        g.drawText ("FILL", area, juce::Justification::centred, false);
    }
}

void DrumLane::paintParts (juce::Graphics& g) const
{
    const auto& parts = song().parts;
    const auto plays = studio.isPlaying();
    const auto repeated = studio.getDrums().getRepeated(), wanted = studio.getDrums().getWantedPart();

    for (int i = 0; i < (int) parts.size(); ++i)
    {
        const auto& part = parts[(size_t) i];
        const auto box = boundsOf (i).toFloat();
        const auto isNow = plays && shown.part == i;
        g.setColour (isNow ? colour::accent.withAlpha (0.20f) : colour::raised);
        g.fillRoundedRectangle (box, 6.0f);

        if (isNow)
        {
            g.saveState();
            g.reduceClipRegion (box.withWidth (box.getWidth() * (float) (shown.bar + 1) / (float) part.bars).toNearestInt());
            g.setColour (colour::accent.withAlpha (0.35f));
            g.fillRoundedRectangle (box, 6.0f);
            g.restoreState();
        }

        g.setColour (i == target ? colour::text : i == selected ? colour::accent : colour::line.brighter (0.2f));
        g.drawRoundedRectangle (box.reduced (0.5f), 6.0f, i == selected || i == target ? 2.0f : 1.0f);

        auto inside = box.reduced (7.0f, 4.0f);
        const auto isTall = box.getHeight() > 44.0f;
        auto top = inside.removeFromTop (juce::jmin (24.0f, inside.getHeight()));
        g.setColour (colour::text);
        g.setFont (Look::label (18.0f));
        g.drawText (juce::String (part.bars), top.removeFromRight (20.0f), juce::Justification::centredRight, false);
        g.drawText (part.name, top, juce::Justification::centredLeft, true);

        if (isTall)
        {
            const auto& groove = Groove::find (part.groove);
            g.setColour (colour::dim);
            g.setFont (Look::label (14.0f));
            g.drawText (groove.style + (part.way == 0 ? " A" : " B"), inside.removeFromTop (17.0f), juce::Justification::centredLeft, true);

            if (inside.getHeight() > 34.0f)
            {
                g.drawText (groove.name, inside.removeFromTop (17.0f), juce::Justification::centredLeft, true);
                g.drawText (part.fill ? "with fill" : "no fill", inside.removeFromTop (17.0f), juce::Justification::centredLeft, true);
            }
        }

        // What comes next, and what repeats
        if (i == wanted || i == repeated)
        {
            g.setColour (colour::good);
            g.fillRoundedRectangle (box.withTop (box.getBottom() - 4.0f).reduced (6.0f, 0.0f), 2.0f);
        }
    }

    if ((int) parts.size() < DrumSong::mostParts)
    {
        const auto plus = boundsOf ((int) parts.size()).toFloat();
        g.setColour (colour::line.brighter (0.2f));
        g.drawRoundedRectangle (plus.reduced (0.5f), 6.0f, 1.0f);
        g.setColour (colour::dim);
        g.fillRect (juce::Rectangle<float> (14.0f, 2.0f).withCentre (plus.getCentre()));
        g.fillRect (juce::Rectangle<float> (2.0f, 14.0f).withCentre (plus.getCentre()));
    }
}

//==============================================================================
DrumControls::DrumControls (Studio& s, DrumLane& l, Ask a) : studio (s), lane (l), ask (std::move (a))
{
    for (auto* button : std::initializer_list<juce::Button*> { &groove, &fill, &songs })
    {
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        addAndMakeVisible (button);
    }

    addAndMakeVisible (way);
    groove.setTooltip ("Chooses a groove, with the tempo that it is good for");
    groove.onClick = [this] { show (createGrooveMenu(), groove); };
    way.onChange = [this] (int index) { change ([index] (auto&, int& chosen) { chosen = index; }); };
    setTarget (fill, "drum_fill");
    fill.setTooltip ("Plays a fill in the next bar");
    fill.onClick = [this] { studio.getDrums().playFill(); lane.refresh(); };
    songs.setTooltip ("Opens and saves songs of the drummer, and writes them as WAV");
    songs.onClick = [this] { show (createSongMenu(), songs); };
    refresh();
}

void DrumControls::change (const std::function<void (juce::String&, int&)>& what)
{
    auto settings = studio.getSettings();
    auto& song = settings.drums;

    if (song.usesParts && ! song.parts.empty())
    {
        auto& part = song.parts[(size_t) juce::jlimit (0, (int) song.parts.size() - 1, lane.getSelected())];
        what (part.groove, part.way);
    }
    else
    {
        what (song.groove, song.way);
    }

    studio.setSettings (settings);
    refresh();
}

void DrumControls::refresh()
{
    const auto& song = studio.getSettings().drums;
    const auto usesPart = song.usesParts && ! song.parts.empty();
    const auto part = usesPart ? song.parts[(size_t) juce::jlimit (0, (int) song.parts.size() - 1, lane.getSelected())] : DrumSong::Part { {}, song.groove, song.way };
    groove.setButtonText (nameOf (part.groove));
    way.setChosen (part.way);
    fill.setToggleState (studio.getDrums().isFillComing() || (studio.isPlaying() && studio.getDrums().isInFill()), juce::dontSendNotification);
}

void DrumControls::resized()
{
    // The longest groove, so that nothing moves when another one is chosen
    const auto height = getHeight();
    auto longest = 0;
    for (const auto& g : Groove::all())
        longest = juce::jmax (longest, Look::widthFor (nameOf (g.path()), height));

    auto row = getLocalBounds();
    const auto ofSongs = Look::widthFor (songs.getButtonText(), height), ofFill = Look::widthFor (fill.getButtonText(), height), ofWay = way.getNeededWidth (height);
    groove.setBounds (row.removeFromLeft (juce::jmin (longest, row.getWidth() - ofSongs - ofFill - ofWay - 22)));
    row.removeFromLeft (6);
    way.setBounds (row.removeFromLeft (ofWay));
    row.removeFromLeft (8);
    fill.setBounds (row.removeFromLeft (ofFill));
    row.removeFromLeft (8);
    songs.setBounds (row.removeFromLeft (ofSongs));
}

juce::PopupMenu DrumControls::createGrooveMenu()
{
    juce::PopupMenu menu;
    std::vector<std::pair<juce::String, juce::PopupMenu>> styles;

    for (const auto& g : Groove::all())
    {
        if (styles.empty() || styles.back().first != g.style)
            styles.push_back ({ g.style, {} });

        const auto path = g.path();
        styles.back().second.addItem (g.name + "   " + juce::String (g.slowest) + "-" + juce::String (g.fastest) + " BPM", true, groove.getButtonText() == nameOf (path), [this, path] { change ([&path] (auto& chosen, int&) { chosen = path; }); });
    }

    for (const auto& [style, grooves] : styles)
        menu.addSubMenu (style, grooves);

    return menu;
}

juce::PopupMenu DrumControls::createSongMenu()
{
    const auto& song = studio.getSettings().drums;
    juce::PopupMenu menu, open, confirm;
    auto files = getSongFolder().findChildFiles (juce::File::findFiles, false, juce::String ("*") + songEnding);
    files.sort();

    for (const auto& file : files)
    {
        open.addItem (file.getFileNameWithoutExtension(), [this, file]
        {
            auto settings = studio.getSettings();
            settings.drums = DrumSong::fromVar (juce::JSON::parse (file));
            studio.getDrums().repeat (-1);
            studio.setSettings (settings);
            lane.select (0);
            opened = file;
            studio.say ("Opened \"" + file.getFileNameWithoutExtension() + "\"");
        });

        confirm.addItem (file.getFileNameWithoutExtension(), [this, file]
        {
            const auto gone = file.moveToTrash();
            studio.say (gone ? "\"" + file.getFileNameWithoutExtension() + "\" is in the recycle bin" : "Cannot remove " + file.getFullPathName(), ! gone);
        });
    }

    menu.addSubMenu ("Open", open, ! files.isEmpty());
    menu.addItem (opened == juce::File() ? juce::String ("Save") : "Save \"" + opened.getFileNameWithoutExtension() + "\"", opened != juce::File(), false, [this] { save (opened); });
    menu.addItem ("Save as...", [this]
    {
        ask ("Name of the song. Enter keeps it, Esc does not.", "Song " + juce::String (getSongFolder().getNumberOfChildFiles (juce::File::findFiles) + 1), [this] (const juce::String& name)
        {
            const auto file = getSongFolder().getChildFile (juce::File::createLegalFileName (name).trim() + songEnding);

            if (file.getFileNameWithoutExtension().isEmpty() || file.exists())
                studio.say ("There is a song with this name already.", true);
            else
                save (file);
        });
    });
    menu.addItem ("New", song.usesParts, false, [this] { opened = juce::File(); lane.startSong(); });
    menu.addSubMenu ("Move to the recycle bin", confirm, ! files.isEmpty());
    menu.addSeparator();
    menu.addItem ("Write as WAV into the recordings", studio.hasBacking(), false, [this] { if (onExport != nullptr) onExport(); });
    return menu;
}

void DrumControls::save (const juce::File& file)
{
    const auto ok = getSongFolder().createDirectory().wasOk() && file.replaceWithText (juce::JSON::toString (studio.getSettings().drums.toVar()));
    studio.say (ok ? "Saved \"" + file.getFileNameWithoutExtension() + "\"" : "Cannot write " + file.getFullPathName(), ! ok);

    if (ok)
        opened = file;
}

void DrumControls::show (juce::PopupMenu menu, juce::Component& button)
{
    menu.setLookAndFeel (&getLookAndFeel());
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (button).withDeletionCheck (*this));
}
}
