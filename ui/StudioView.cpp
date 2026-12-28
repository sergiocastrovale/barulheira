#include "StudioView.h"

namespace barulheira
{
namespace
{
constexpr int margin = 20, rowHeight = 50, partWidth = 46, partHeight = 20, menuWidth = 28;
constexpr auto trackFiles = "*.wav;*.aif;*.aiff;*.flac;*.ogg;*.opus;*.mp3";

const juce::String inputIsOffText = "The input is off. Switch it on in the audio settings to play and record.";

juce::String timeText (double seconds, bool withTenths = false)
{
    const auto tenths = (juce::int64) (10.0 * juce::jmax (0.0, seconds));
    return juce::String (tenths / 600) + ":" + juce::String (tenths / 10 % 60).paddedLeft ('0', 2) + (withTenths ? "." + juce::String (tenths % 10) : juce::String());
}
}

//==============================================================================
CountView::CountView()
{
    setInterceptsMouseClicks (false, false);
}

void CountView::show (int beats)
{
    setVisible (beats > 0);
    if (std::exchange (count, beats) != beats)
        repaint();
}

void CountView::paint (juce::Graphics& g)
{
    g.setColour (colour::floor.withAlpha (0.82f));
    g.fillRoundedRectangle (getLocalBounds().toFloat(), 8.0f);
    g.setColour (colour::accent);
    g.setFont (Look::label (0.95f * (float) getHeight()));
    g.drawText (juce::String (count), getLocalBounds(), juce::Justification::centred, false);
}

//==============================================================================
StudioView::StudioView (Plugin& p)
    : live (p.studio), trackWave (p.studio),
      drumLane (p.studio, [this] (auto& text, auto& suggestion, auto done) { ask (text, suggestion, std::move (done)); }),
      drumControls (p.studio, drumLane, [this] (auto& text, auto& suggestion, auto done) { ask (text, suggestion, std::move (done)); }),
      guitar ("What to record", { "Dry", "Chain", "Both" }, { "Records the guitar as it comes in, before all pedals", "Records what you hear, without the track", "Records both, each into its own file" }),
      format ("File type", { "WAV", "FLAC", "MP3 320" }, { "Keeps recordings as WAV with 24 bits", "Turns each recording into FLAC: smaller, nothing is lost. It replaces the WAV", "Turns each recording into MP3 with 320 kbit/s. It replaces the WAV" }),
      backing ("Play along with", { "Song", "Drums" }, { "Plays a song or a recording", "Plays drums, at the tempo in the bottom row" }),
      countIn ("Count-in", { "Off", "1", "2" }, { "Starts at once", "Counts one bar first, for playing and recording", "Counts two bars first, for playing and recording" }),
      drumMode ("What the drummer plays", { "One groove", "Song parts" }, { "The same groove until you stop", "Parts one after the other: intro, verse, chorus..." }),
      plugin (p), studio (p.studio)
{
    setTitle ("Studio");

    for (auto* part : std::initializer_list<juce::Component*> { &live, &trackWave, &toStart, &playButton, &record, &guitar, &format, &mix, &loadButton, &unloadButton, &more, &level, &speed, &list, &backing, &countIn, &trainer, &trainerText })
        addAndMakeVisible (part);
    for (auto* part : std::initializer_list<juce::Component*> { &amps, &field, &drumLane, &drumControls, &drumMode, &fillEvery, &count })
        addChildComponent (part);

    for (auto* button : { &mix, &loadButton, &unloadButton, &amps, &more, &trainer, &trainerText, &fillEvery })
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);

    record.setAlert (true);
    toStart.onClick    = [this]
    {
        if (studio.usesDrums())
            studio.getDrums().jumpTo (0);
        else
            studio.seek (studio.getLoop().getStart());
    };
    playButton.onClick = [this] { togglePlay(); };
    record.onClick     = [this] { toggleRecord(); };

    guitar.onChange = [this] (int index) { change ([index] (auto& s) { s.guitar = (Studio::Guitar) index; }); };
    format.onChange = [this] (int index) { change ([index] (auto& s) { s.format = (sound_files::Format) index; }); };
    mix.onClick     = [this] { change ([] (auto& s) { s.mix = ! s.mix; }); };
    amps.onClick    = [this] { change ([] (auto& s) { s.dryThroughAmps = ! s.dryThroughAmps; }); };
    setTarget (record, "record");
    setTarget (playButton, "play");
    backing.onChange  = [this] (int index) { change ([index] (auto& s) { s.backing = (Studio::Backing) index; }); };
    countIn.onChange  = [this] (int bars) { change ([bars] (auto& s) { s.countIn = bars; }); };
    drumMode.onChange = [this] (int index)
    {
        if (index == 1 && studio.getSettings().drums.parts.empty())
            drumLane.startSong();
        else
            change ([index] (auto& s) { s.drums.usesParts = index == 1; });
    };
    drumControls.onExport = [this] { studio.exportDrums (plugin.tempo.get()); };

    trainer.setTooltip ("Starts slowly, and gets faster by itself while you practise");
    trainer.onClick = [this] { change ([] (auto& s) { s.trainer.on = ! s.trainer.on; }); };
    trainerText.setTooltip ("Changes how the trainer gets faster");
    trainerText.setTitle ("Trainer settings");
    trainerText.onClick = [this] { show (createTrainerMenu(), trainerText); };
    fillEvery.setTooltip ("How often the drummer plays a fill by themselves");
    fillEvery.onClick = [this]
    {
        juce::PopupMenu menu;
        for (const auto bars : { 0, 2, 4, 8, 16 })
            menu.addItem (bars == 0 ? juce::String ("Only when you ask for it") : "Every " + juce::String (bars) + " bars", true, studio.getSettings().drums.fillEvery == bars,
                          [this, bars] { change ([bars] (auto& s) { s.drums.fillEvery = bars; }); });
        show (std::move (menu), fillEvery);
    };

    mix.setTooltip ("With a track or drums: also writes one file with everything in it, as you heard it");
    amps.setTooltip ("Sends this dry recording through the pedals and amps, in the place of your guitar");

    loadButton.setTooltip ("Load a song or a recording to play along with");
    loadButton.onClick = [this] { chooseTrack(); };
    unloadButton.setTooltip ("Take the track out");
    unloadButton.setTitle ("Remove track");
    unloadButton.onClick = [this] { studio.unload(); };
    more.setTooltip ("Folder of the recordings, timing");
    more.setTitle ("Studio settings");
    more.onClick = [this] { show (createMenu(), more); };

    level.setTitle ("Track level");
    level.setTooltip ("Level of the track or the drums");
    level.setRange (Studio::Settings::quietestDb, Studio::Settings::loudestDb, 0.5);
    level.setTextValueSuffix (" dB");
    level.setDoubleClickReturnValue (true, 0.0);
    level.onValueChange = [this] { change ([this] (auto& s) { (studio.usesDrums() ? s.drumsDb : s.trackDb) = (float) level.getValue(); }); };

    speed.setTitle ("Track speed");
    speed.setTooltip ("Plays the track slower at the same pitch, to learn it");
    speed.setRange (100.0 * Studio::slowest, 100.0, 5.0);
    speed.setTextValueSuffix (" %");
    speed.setDoubleClickReturnValue (true, 100.0);
    speed.setChangeNotificationOnlyOnRelease (true);
    speed.onValueChange = [this] { studio.setSpeed (0.01 * speed.getValue()); };

    for (auto* slider : { &level, &speed })
        slider->setTextBoxStyle (juce::Slider::TextBoxRight, false, 62, 20);

    list.setRowHeight (rowHeight);
    list.count = [this] { return (int) takes.size(); };
    list.nameOf = [this] (int row) { return juce::isPositiveAndBelow (row, takes.size()) ? takes[(size_t) row].name : juce::String(); };
    list.draw = [this] (juce::Graphics& g, int row, juce::Rectangle<int> area) { drawTake (g, row, area); };
    list.onClick = [this] (int row, juce::Point<int> at) { clickTake (row, at); };
    list.onMenu = [this] (int row) { show (createTakeMenu (row), list); };

    field.setFont (Look::label (18.0f));
    field.setInputRestrictions (80);
    field.addListener (this);
}

void StudioView::change (const std::function<void (Studio::Settings&)>& what)
{
    auto settings = studio.getSettings();
    what (settings);
    studio.setSettings (settings);
    refresh();
}

void StudioView::togglePlay()
{
    plugin.togglePlay();
    refresh();
}

void StudioView::toggleRecord()
{
    plugin.toggleRecord();
    refresh();
}

//==============================================================================
/** Puts what the Studio knows onto the controls. */
void StudioView::showSettings()
{
    const auto& settings = studio.getSettings();
    const auto* track = studio.getTrack();

    guitar.setChosen ((int) settings.guitar);
    format.setChosen ((int) settings.format);
    mix.setToggleState (settings.mix, juce::dontSendNotification);
    mix.setEnabled (studio.hasBacking() && ! studio.isThroughAmps());
    mix.setAlpha (mix.isEnabled() ? 1.0f : 0.4f);
    amps.setToggleState (settings.dryThroughAmps, juce::dontSendNotification);
    level.setValue (studio.usesDrums() ? settings.drumsDb : settings.trackDb, juce::dontSendNotification);

    const auto usesDrums = studio.usesDrums();
    for (auto* part : std::initializer_list<juce::Component*> { &trackWave, &loadButton, &unloadButton, &speed })
        part->setVisible (! usesDrums);
    for (auto* part : std::initializer_list<juce::Component*> { &drumLane, &drumControls, &drumMode })
        part->setVisible (usesDrums);
    amps.setVisible (! usesDrums && track != nullptr && track->isDry);
    fillEvery.setVisible (usesDrums && ! settings.drums.usesParts);
    fillEvery.setButtonText (settings.drums.fillEvery == 0 ? juce::String ("No fills") : "Fill every " + juce::String (settings.drums.fillEvery) + " bars");
    backing.setChosen ((int) settings.backing);
    countIn.setChosen (settings.countIn);
    drumMode.setChosen (settings.drums.usesParts ? 1 : 0);
    trainer.setToggleState (settings.trainer.on, juce::dontSendNotification);
    drumControls.refresh();
    if (! speed.isMouseButtonDown())
        speed.setValue (100.0 * studio.getSpeed(), juce::dontSendNotification);

    for (auto* part : std::initializer_list<juce::Component*> { &unloadButton, &level, &speed, &toStart, &playButton })
    {
        part->setEnabled (studio.hasBacking());
        part->setAlpha (studio.hasBacking() ? 1.0f : 0.4f);
    }

    // What is on the disk should be what comes out.
    for (auto* part : std::initializer_list<juce::Component*> { &guitar, &format, &loadButton, &backing })
        part->setEnabled (! studio.isRecording());
    if (studio.isRecording())
        for (auto* part : std::initializer_list<juce::Component*> { &mix, &unloadButton })
            part->setEnabled (false);
}

void StudioView::visibilityChanged()
{
    if (isVisible())
        revision = -1;                      // somebody may have changed the folder meanwhile
    else
        finishAsking (false);
}

void StudioView::refresh()
{
    live.refresh();

    if (! isVisible())
        return;

    if (std::exchange (revision, studio.getRevision()) != studio.getRevision())
    {
        takes = studio.getTakes().find();
        if (studio.isRecording())
            std::erase_if (takes, [this] (const Take& take) { return take.name == studio.getRecordingName(); });

        list.updateContent();
        list.repaint();
        showSettings();
        repaint (headerArea.getUnion (practiceArea));
    }

    if (studio.usesDrums())
    {
        drumLane.refresh();
        drumControls.refresh();
    }
    else
    {
        trackWave.refresh();
    }

    count.show (studio.getCount());
    trainerText.setButtonText (getTrainerText());

    const auto isBusy = studio.isPlaying() || studio.isRecording() || studio.isCounting();
    playButton.setIcon (isBusy ? Icon::stop : Icon::play);
    playButton.setTooltip (isBusy ? "Stop (space)" : "Play the track or the drums (space)");
    playButton.setEnabled (isBusy || studio.hasBacking());
    playButton.setAlpha (playButton.isEnabled() ? 1.0f : 0.4f);
    record.setToggleState (studio.isRecording(), juce::dontSendNotification);
    record.setTooltip (studio.isRecording() ? "Stop recording" : "Record. A track or the drums start at the same moment");

    if (auto now = getTime(); now != shownTime)
    {
        shownTime = std::move (now);
        repaint (timeArea);
    }

    if (auto now = getStatus(); now != shownStatus)
    {
        shownStatus = std::move (now);
        repaint (statusArea);
    }
}

juce::String StudioView::getTime() const
{
    if (studio.isRecording())
        return timeText (studio.getRecordedSeconds(), true);

    if (studio.usesDrums())
    {
        const auto& song = studio.getSettings().drums;
        const auto& drums = studio.getDrums();
        const auto bar = juce::String (drums.getBar() + 1);

        if (! studio.isPlaying())
            return song.usesParts ? juce::String (song.getBars()) + " bars" : juce::String();
        if (! song.usesParts || ! juce::isPositiveAndBelow (drums.getPart(), song.parts.size()))
            return "Bar " + bar;

        const auto& part = song.parts[(size_t) drums.getPart()];
        return part.name + "  " + bar + "/" + juce::String (part.bars);
    }

    const auto* track = studio.getTrack();
    return track == nullptr ? timeText (0.0) : timeText (studio.getPosition(), true) + " / " + timeText (track->seconds);
}

/** While it works, where it is. Else what it will do. */
juce::String StudioView::getTrainerText() const
{
    const auto& t = studio.getSettings().trainer;
    const auto percent = [] (double x) { return juce::String (juce::roundToInt (100.0 * x)); };
    const auto number = [] (double x) { return juce::String (x, juce::approximatelyEqual (x, std::round (x)) ? 0 : 1); };
    const auto usesSpeed = ! studio.usesDrums() && studio.getTrack() != nullptr;
    const auto ofAll = usesSpeed ? t.rounds : t.bars;
    const auto unit = juce::String (usesSpeed ? "round" : "bar");

    if (t.on && studio.isRecording())
        return "Waits while you record";

    if (t.on && (studio.isPlaying() || (! usesSpeed && plugin.tempo.metronome)))
    {
        const auto isThere = usesSpeed ? studio.getSpeed() >= t.toSpeed : plugin.tempo.get() >= t.toTempo;
        const auto now = usesSpeed ? percent (studio.getSpeed()) + " %" : number (plugin.tempo.get()) + " BPM";
        return isThere ? now + ", goal reached" : now + ", " + unit + " " + juce::String (juce::jmin (ofAll, studio.getRound() + 1)) + " of " + juce::String (ofAll);
    }

    return (usesSpeed ? percent (t.fromSpeed) + " to " + percent (t.toSpeed) + " %, +" + percent (t.speedStep) + " %" : number (t.fromTempo) + " to " + number (t.toTempo) + " BPM, +" + number (t.tempoStep))
         + " every " + (ofAll == 1 ? unit : juce::String (ofAll) + " " + unit + "s");
}

juce::PopupMenu StudioView::createTrainerMenu()
{
    const auto t = studio.getSettings().trainer;
    const auto usesSpeed = ! studio.usesDrums() && studio.getTrack() != nullptr;
    const auto edit = [this] (std::function<void (Trainer&)> what) { change ([&what] (auto& s) { what (s.trainer); }); };
    juce::PopupMenu menu, from, to, step, every;

    if (usesSpeed)
    {
        for (int p = 50; p <= 100; p += 5)
        {
            const auto share = 0.01 * p;
            from.addItem (juce::String (p) + " %", p < 100, juce::roundToInt (100.0 * t.fromSpeed) == p, [edit, share] { edit ([share] (auto& x) { x.fromSpeed = share; x.toSpeed = juce::jmax (x.toSpeed, share); }); });
            to.addItem (juce::String (p) + " %", p > 50, juce::roundToInt (100.0 * t.toSpeed) == p, [edit, share] { edit ([share] (auto& x) { x.toSpeed = share; x.fromSpeed = juce::jmin (x.fromSpeed, share); }); });
        }
        for (const auto p : { 1, 2, 3, 5, 10 })
            step.addItem (juce::String (p) + " %", true, juce::roundToInt (100.0 * t.speedStep) == p, [edit, p] { edit ([p] (auto& x) { x.speedStep = 0.01 * p; }); });
        for (const auto rounds : { 1, 2, 3, 4, 6, 8 })
            every.addItem (rounds == 1 ? juce::String ("1 round") : juce::String (rounds) + " rounds", true, t.rounds == rounds, [edit, rounds] { edit ([rounds] (auto& x) { x.rounds = rounds; }); });

        menu.addSubMenu ("From", from);
        menu.addSubMenu ("To", to);
    }
    else
    {
        const auto askFor = [this, edit] (const juce::String& text, double now, std::function<void (Trainer&, double)> what)
        {
            ask (text, juce::String (now, 0), [edit, what] (const juce::String& typed)
            {
                if (const auto bpm = typed.replaceCharacter (',', '.').getDoubleValue(); bpm > 0.0)
                    edit ([what, bpm] (auto& x) { what (x, juce::jlimit (Tempo::slowest, Tempo::fastest, bpm)); });
            });
        };

        menu.addItem ("From " + juce::String (t.fromTempo, 0) + " BPM...", [askFor, t] { askFor ("Slowest tempo in BPM", t.fromTempo, [] (auto& x, double bpm) { x.fromTempo = bpm; x.toTempo = juce::jmax (x.toTempo, bpm); }); });
        menu.addItem ("To " + juce::String (t.toTempo, 0) + " BPM...", [askFor, t] { askFor ("Fastest tempo in BPM", t.toTempo, [] (auto& x, double bpm) { x.toTempo = bpm; x.fromTempo = juce::jmin (x.fromTempo, bpm); }); });
        for (const auto bpm : { 1, 2, 3, 5, 10, 20 })
            step.addItem (juce::String (bpm) + " BPM", true, juce::roundToInt (t.tempoStep) == bpm, [edit, bpm] { edit ([bpm] (auto& x) { x.tempoStep = bpm; }); });
        for (const auto bars : { 1, 2, 4, 8, 16 })
            every.addItem (bars == 1 ? juce::String ("1 bar") : juce::String (bars) + " bars", true, t.bars == bars, [edit, bars] { edit ([bars] (auto& x) { x.bars = bars; }); });
    }

    menu.addSubMenu ("Faster by", step);
    menu.addSubMenu ("Every", every);
    return menu;
}

juce::String StudioView::getStatus() const
{
    if (question.isNotEmpty())
        return question;

    const auto& message = studio.getMessage();
    return studio.inputIsOff && ! message.isError && ! studio.isRecording() && ! studio.isSaving() ? inputIsOffText : message.text;
}

//==============================================================================
juce::Rectangle<int> StudioView::partBounds (const Take& take, Part part, int width)
{
    if (! take.has (part))
        return {};

    auto after = 0;
    for (const auto other : { Part::dry, Part::chain, Part::mix, Part::other })
        after += other > part && take.has (other) ? 1 : 0;

    return { width - 6 - (after + 1) * partWidth, rowHeight - partHeight - 5, partWidth - 4, partHeight };
}

void StudioView::drawTake (juce::Graphics& g, int row, juce::Rectangle<int> area) const
{
    if (! juce::isPositiveAndBelow (row, takes.size()))
        return;

    const auto& take = takes[(size_t) row];
    const auto* track = studio.getTrack();
    const auto isTrack = [track] (const juce::File& file) { return track != nullptr && track->file == file; };
    const auto isLoaded = std::any_of (take.files.begin(), take.files.end(), [&] (const juce::File& file) { return file != juce::File() && isTrack (file); });

    if (isLoaded)
    {
        g.setColour (colour::raised);
        g.fillRoundedRectangle (area.toFloat().reduced (1.0f), 6.0f);
    }

    g.setColour (isLoaded ? colour::accent : colour::text);
    g.setFont (Look::label (17.0f));
    g.drawText (take.name, area.withTrimmedLeft (10).withTrimmedRight (menuWidth).withHeight (26), juce::Justification::centredLeft, true);

    g.setColour (colour::dim);
    g.setFont (Look::label (14.0f));
    g.drawText (timeText (take.seconds) + "   " + take.time.formatted ("%d %b %H:%M"), area.withTrimmedLeft (10).withTop (25).withHeight (partHeight), juce::Justification::centredLeft, true);

    for (int i = 0; i < 3; ++i)
        g.fillEllipse (juce::Rectangle<float> (3.0f, 3.0f).withCentre ({ (float) area.getRight() - 20.0f + 5.0f * (float) i, 13.0f }));

    for (const auto part : { Part::dry, Part::chain, Part::mix, Part::other })
    {
        const auto box = partBounds (take, part, area.getWidth()).toFloat();
        if (box.isEmpty())
            continue;

        const auto on = isTrack (take.file (part));
        g.setColour (on ? colour::accent : colour::line.brighter (0.15f));
        g.drawRoundedRectangle (box.reduced (0.5f), 4.0f, 1.0f);
        g.setColour (on ? colour::accent : colour::dim);
        g.setFont (Look::label (13.0f));
        g.drawText (part == Part::other ? take.file (part).getFileExtension().trimCharactersAtStart (".") : Takes::nameOf (part), box, juce::Justification::centred, false);
    }
}

void StudioView::clickTake (int row, juce::Point<int> at)
{
    if (! juce::isPositiveAndBelow (row, takes.size()))
        return;

    const auto take = takes[(size_t) row];
    const auto width = list.getVisibleRowWidth();

    if (at.x > width - menuWidth && at.y < 26)
        return show (createTakeMenu (row), list);

    // The name stands for the most complete file.
    juce::File chosen;
    for (const auto part : { Part::dry, Part::other, Part::chain, Part::mix })
        if (take.has (part))
            chosen = take.file (part);
    for (const auto part : { Part::dry, Part::other, Part::chain, Part::mix })
        if (partBounds (take, part, width).contains (at))
            chosen = take.file (part);

    if (const auto* track = studio.getTrack(); track != nullptr && track->file == chosen && ! studio.isRecording())
    {
        if (studio.isPlaying())
        {
            studio.stop();
        }
        else
        {
            studio.seek (0.0);
            studio.play (false);
        }
        return;
    }

    studio.load (chosen, true);
}

juce::PopupMenu StudioView::createTakeMenu (int row)
{
    juce::PopupMenu menu;

    if (! juce::isPositiveAndBelow (row, takes.size()))
        return menu;

    const auto take = takes[(size_t) row];
    auto wavs = 0, files = 0;
    juce::File any;

    for (const auto& file : take.files)
    {
        if (file == juce::File())
            continue;

        any = file;
        ++files;
        wavs += file.hasFileExtension ("wav") ? 1 : 0;
    }

    menu.addSectionHeader (take.name);
    menu.addItem ("Rename", [this, take]
    {
        ask ("New name. Enter keeps it, Esc does not.", take.name, [this, take] (const juce::String& name)
        {
            const auto result = studio.getTakes().rename (take, name);
            studio.say (result.wasOk() ? juce::String ("Renamed") : result.getErrorMessage(), result.failed());
        });
    });

    juce::PopupMenu convert;
    convert.addItem ("FLAC", [this, take] { studio.convert (take, sound_files::Format::flac); });
    convert.addItem ("MP3 320", [this, take] { studio.convert (take, sound_files::Format::mp3); });
    menu.addSubMenu ("Convert and replace the WAV", convert, wavs > 0);
    menu.addItem ("Show in folder", [any] { any.revealToUser(); });

    juce::PopupMenu confirm;
    confirm.addItem (files == 1 ? juce::String ("Yes, move the file to the recycle bin") : "Yes, move all " + juce::String (files) + " files to the recycle bin", [this, take]
    {
        const auto result = studio.getTakes().remove (take);
        studio.say (result.wasOk() ? juce::String ("Moved to the recycle bin") : result.getErrorMessage(), result.failed());
    });
    menu.addSeparator();
    menu.addSubMenu ("Delete", confirm);
    return menu;
}

juce::PopupMenu StudioView::createMenu()
{
    auto& folder = studio.getTakes();
    juce::PopupMenu menu;
    menu.addSectionHeader ("Recordings are in " + folder.getFolder().getFullPathName());
    menu.addItem ("Show the folder", [this]
    {
        studio.getTakes().getFolder().createDirectory();
        studio.getTakes().getFolder().startAsProcess();
    });
    menu.addItem ("Choose another folder...", ! studio.isRecording(), false, [this] { chooseFolder(); });
    if (folder.getFolder() != Takes::defaultFolder())
        menu.addItem ("Use the folder in Music again", ! studio.isRecording(), false, [this] { studio.getTakes().setFolder (Takes::defaultFolder()); studio.say ({}); });

    menu.addSeparator();
    menu.addItem ("Timing: " + juce::String (studio.getSettings().timingMs, 1) + " ms...", [this]
    {
        ask ("Milliseconds. If the guitar is late in the mix, more. If it is early, less, also below 0.", juce::String (studio.getSettings().timingMs, 1), [this] (const juce::String& text)
        {
            change ([&text] (auto& s) { s.timingMs = juce::jlimit (-Studio::Settings::mostTimingMs, Studio::Settings::mostTimingMs, text.replaceCharacter (',', '.').getDoubleValue()); });
            studio.say ("Timing is " + juce::String (studio.getSettings().timingMs, 1) + " ms");
        });
    });
    return menu;
}

void StudioView::show (juce::PopupMenu menu, juce::Component& target)
{
    menu.setLookAndFeel (&getLookAndFeel());
    const auto options = juce::PopupMenu::Options().withTargetComponent (target).withDeletionCheck (*this);
    menu.showMenuAsync (&target == &list ? options.withMousePosition() : options);
}

//==============================================================================
void StudioView::ask (const juce::String& text, const juce::String& suggestion, std::function<void (const juce::String&)> done)
{
    question = text;
    whenAnswered = std::move (done);
    field.setTitle (text);
    field.setText (suggestion, false);
    field.setVisible (true);
    field.selectAll();
    field.grabKeyboardFocus();
    refresh();
}

void StudioView::finishAsking (bool keep)
{
    // Hiding the field takes the keyboard away from it, which leads here again.
    const auto done = std::exchange (whenAnswered, nullptr);
    question.clear();
    field.setVisible (false);

    if (done != nullptr && keep)
        done (field.getText().trim());

    refresh();
}

void StudioView::chooseTrack()
{
    chooser = std::make_unique<juce::FileChooser> ("Load a track", juce::File::getSpecialLocation (juce::File::userMusicDirectory), trackFiles);
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this] (const juce::FileChooser& c)
    {
        if (c.getResult() != juce::File())
            studio.load (c.getResult());
    });
}

void StudioView::chooseFolder()
{
    chooser = std::make_unique<juce::FileChooser> ("Folder for recordings", studio.getTakes().getFolder());
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories, [this] (const juce::FileChooser& c)
    {
        if (c.getResult() == juce::File() || studio.isRecording())
            return;

        studio.getTakes().setFolder (c.getResult());
        studio.say ({});
    });
}

bool StudioView::isInterestedInFileDrag (const juce::StringArray& files)
{
    return files.size() == 1 && juce::File (files[0]).hasFileExtension (juce::String (trackFiles).removeCharacters ("*"));
}

void StudioView::fileDragEnter (const juce::StringArray&, int, int)     { dropping = true; repaint(); }
void StudioView::fileDragExit (const juce::StringArray&)                { dropping = false; repaint(); }

void StudioView::filesDropped (const juce::StringArray& files, int, int)
{
    dropping = false;
    repaint();
    studio.load (juce::File (files[0]));
}

//==============================================================================
void StudioView::resized()
{
    // Everything above the other in one column, and the list beside it. The two waveforms share what the height leaves.
    const auto listWidth = juce::jlimit (272, 460, getWidth() * 23 / 100);
    const auto spare = juce::jmax (0, getHeight() - 506);
    auto column = getLocalBounds().withTrimmedLeft (margin).withTrimmedRight (2 * margin + listWidth).withTrimmedTop (12);
    const auto next = [&column] (int height, int gap) { const auto row = column.removeFromTop (height); column.removeFromTop (gap); return row; };
    const auto forLive = spare * 6 / 10;
    const auto liveArea = next (172 + forLive, 10);
    headerArea = next (30, 6);
    trackArea = next (120 + spare - forLive, 10);
    practiceArea = next (30, 14);
    const auto controlsArea = next (44, 10);
    statusArea = next (30, 0);
    timeArea = controlsArea.withTrimmedLeft (162).withWidth (170);

    live.setBounds (liveArea);
    for (auto* part : std::initializer_list<juce::Component*> { &trackWave, &drumLane, &count })
        part->setBounds (trackArea);

    const auto widthOf = [] (const juce::TextButton& button, int height) { return Look::widthFor (button.getButtonText(), height); };
    auto header = headerArea;
    backing.setBounds (header.removeFromLeft (backing.getNeededWidth (30)));
    header.removeFromLeft (10);
    drumControls.setBounds (header.withTrimmedRight (222));
    loadButton.setBounds (header.removeFromLeft (widthOf (loadButton, 30)));
    header.removeFromLeft (6);
    unloadButton.setBounds (header.removeFromLeft (30));
    level.setBounds (header.removeFromRight (160));
    header.removeFromRight (52);
    amps.setBounds (header.removeFromRight (widthOf (amps, 30)));

    auto practice = practiceArea;
    practice.removeFromLeft (72);
    countIn.setBounds (practice.removeFromLeft (countIn.getNeededWidth (30)));
    practice.removeFromLeft (24);
    drumMode.setBounds (practice.withWidth (drumMode.getNeededWidth (30)));
    fillEvery.setBounds (practice.withTrimmedLeft (drumMode.getWidth() + 8).withWidth (Look::widthFor ("Fill every 16 bars", 30)));
    speed.setBounds (practice.withTrimmedLeft (46).withWidth (180));
    trainerText.setBounds (practice.removeFromRight (Look::widthFor ("300 to 300 BPM, +10 every 16 bars", 30)));
    practice.removeFromRight (4);
    trainer.setBounds (practice.removeFromRight (widthOf (trainer, 30)));

    auto controls = controlsArea;
    toStart.setBounds (controls.removeFromLeft (46));
    playButton.setBounds (controls.removeFromLeft (50));
    record.setBounds (controls.removeFromLeft (54));
    controls = controls.withSizeKeepingCentre (controls.getWidth(), 32);
    format.setBounds (controls.removeFromRight (format.getNeededWidth (32)));
    controls.removeFromRight (16);
    mix.setBounds (controls.removeFromRight (widthOf (mix, 32)));
    controls.removeFromRight (16);
    guitar.setBounds (controls.removeFromRight (guitar.getNeededWidth (32)));

    auto side = getLocalBounds().withLeft (getWidth() - margin - listWidth).withTrimmedRight (margin).withTrimmedTop (12).withTrimmedBottom (20);
    more.setBounds (side.removeFromTop (30).removeFromRight (widthOf (more, 30)));
    side.removeFromTop (6);
    list.setBounds (side);

    field.setBounds (statusArea.withLeft (statusArea.getRight() - 300));
}

void StudioView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);

    const auto* track = studio.getTrack();
    g.setFont (Look::label (18.0f));
    g.setColour (track != nullptr ? colour::text : colour::dim);
    const auto nameEnd = (amps.isVisible() ? amps.getX() : amps.getRight()) - 10;
    if (! studio.usesDrums())
        g.drawText (track != nullptr ? track->name + (studio.isLoading() ? "  (calculating...)" : "") : juce::String ("No track"),
                    headerArea.withLeft (unloadButton.getRight() + 12).withRight (nameEnd), juce::Justification::centredLeft, true);

    g.setColour (colour::dim);
    g.setFont (Look::label (15.0f));
    g.drawText ("COUNT-IN", practiceArea.withWidth (66), juce::Justification::centredLeft, false);
    for (const auto& [slider, name] : { std::pair (&level, "LEVEL"), { &speed, "SPEED" } })
        if (slider->isVisible())
            g.drawText (name, slider->getBounds().withX (slider->getX() - 50).withWidth (46), juce::Justification::centredRight, false);

    g.setColour (studio.isRecording() ? colour::bad : colour::text);
    g.setFont (Look::label (24.0f));
    g.drawText (shownTime, timeArea, juce::Justification::centredLeft, false);

    g.setColour (question.isEmpty() && (studio.getMessage().isError || shownStatus == inputIsOffText) ? colour::accent : colour::dim);
    g.setFont (Look::label (17.0f));
    g.drawFittedText (shownStatus, field.isVisible() ? statusArea.withRight (field.getX() - 12) : statusArea, juce::Justification::centredLeft, 1, 0.8f);

    g.setColour (colour::text);
    g.setFont (Look::label (19.0f));
    g.drawText ("Recordings", list.getBounds().withY (12).withHeight (30), juce::Justification::centredLeft, false);

    if (takes.empty())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (17.0f));
        g.drawFittedText ("Nothing recorded yet.\nPress the red button and play.", list.getBounds().withHeight (120), juce::Justification::centred, 3);
    }

    if (dropping)
    {
        g.setColour (colour::accent);
        g.drawRoundedRectangle (trackArea.toFloat().expanded (3.0f), 10.0f, 2.0f);
    }
}
}
