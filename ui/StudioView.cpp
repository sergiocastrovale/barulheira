#include "StudioView.h"

namespace barulheira
{
namespace
{
constexpr int margin = 20, listWidth = 272, rowHeight = 50, partWidth = 46, partHeight = 20, menuWidth = 28;
constexpr auto trackFiles = "*.wav;*.aif;*.aiff;*.flac;*.ogg;*.opus;*.mp3";

const juce::Rectangle<int> liveArea { margin, 12, 848, 210 }, headerArea { margin, 232, 848, 30 }, trackArea { margin, 266, 848, 120 },
                           controlsArea { margin, 400, 848, 44 }, statusArea { margin, 454, 848, 30 };
const juce::Rectangle<int> timeArea { margin + 162, 400, 170, 44 };

const juce::String inputIsOffText = "The input is off. Switch it on in the bottom row to play and record.";

juce::String timeText (double seconds, bool withTenths = false)
{
    const auto tenths = (juce::int64) (10.0 * juce::jmax (0.0, seconds));
    return juce::String (tenths / 600) + ":" + juce::String (tenths / 10 % 60).paddedLeft ('0', 2) + (withTenths ? "." + juce::String (tenths % 10) : juce::String());
}
}

//==============================================================================
Choice::Choice (const juce::String& title, const juce::StringArray& texts, const juce::StringArray& tooltips)
{
    setTitle (title);

    for (int i = 0; i < texts.size(); ++i)
    {
        auto button = std::make_unique<juce::TextButton> (texts[i]);
        button->setTooltip (tooltips[i]);
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        button->onClick = [this, i] { setChosen (i); if (onChange != nullptr) onChange (i); };
        addAndMakeVisible (*button);
        buttons.push_back (std::move (button));
    }
}

void Choice::setChosen (int index)
{
    for (size_t i = 0; i < buttons.size(); ++i)
        buttons[i]->setToggleState ((int) i == index, juce::dontSendNotification);
}

void Choice::resized()
{
    // As wide as their texts, with the rest shared.
    auto sum = 0.0f;
    const auto widthOf = [] (const juce::TextButton& b) { return 16.0f + juce::GlyphArrangement::getStringWidth (Look::label (15.0f), b.getButtonText()); };
    for (const auto& button : buttons)
        sum += widthOf (*button);

    auto x = 0.0f;
    for (const auto& button : buttons)
    {
        const auto width = widthOf (*button) * (float) getWidth() / sum;
        button->setBounds (juce::Rectangle<float> (x, 0.0f, width, (float) getHeight()).toNearestInt().reduced (2, 0));
        x += width;
    }
}

//==============================================================================
StudioView::StudioView (Plugin& p)
    : live (p.studio), trackWave (p.studio),
      guitar ("What to record", { "Dry", "Chain", "Both" }, { "Records the guitar as it comes in, before all pedals", "Records what you hear, without the track", "Records both, each into its own file" }),
      format ("File type", { "WAV", "FLAC", "MP3 320" }, { "Keeps recordings as WAV with 24 bits", "Turns each recording into FLAC: smaller, nothing is lost. It replaces the WAV", "Turns each recording into MP3 with 320 kbit/s. It replaces the WAV" }),
      plugin (p), studio (p.studio)
{
    setTitle ("Studio");

    for (auto* part : std::initializer_list<juce::Component*> { &live, &trackWave, &toStart, &playButton, &record, &guitar, &format, &mix, &loadButton, &unloadButton, &more, &level, &speed, &list })
        addAndMakeVisible (part);
    addChildComponent (amps);
    addChildComponent (field);

    for (auto* button : { &mix, &loadButton, &unloadButton, &amps, &more })
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);

    record.setAlert (true);
    toStart.onClick    = [this] { studio.seek (studio.getLoop().getStart()); };
    playButton.onClick = [this] { togglePlay(); };
    record.onClick     = [this] { toggleRecord(); };

    guitar.onChange = [this] (int index) { change ([index] (auto& s) { s.guitar = (Studio::Guitar) index; }); };
    format.onChange = [this] (int index) { change ([index] (auto& s) { s.format = (sound_files::Format) index; }); };
    mix.onClick     = [this] { change ([] (auto& s) { s.mix = ! s.mix; }); };
    amps.onClick    = [this] { change ([] (auto& s) { s.dryThroughAmps = ! s.dryThroughAmps; }); };
    mix.setTooltip ("With a track: also writes one file with everything in it, as you heard it");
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
    level.setTooltip ("Level of the track");
    level.setRange (Studio::Settings::quietestDb, Studio::Settings::loudestDb, 0.5);
    level.setTextValueSuffix (" dB");
    level.setDoubleClickReturnValue (true, 0.0);
    level.onValueChange = [this] { change ([this] (auto& s) { s.trackDb = (float) level.getValue(); }); };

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
    if (studio.isRecording() || studio.isPlaying())
        studio.stop();
    else
        studio.play();

    refresh();
}

void StudioView::toggleRecord()
{
    if (studio.isRecording())
        studio.stop();
    else
        plugin.record();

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
    mix.setEnabled (track != nullptr && ! studio.isThroughAmps());
    mix.setAlpha (mix.isEnabled() ? 1.0f : 0.4f);
    amps.setToggleState (settings.dryThroughAmps, juce::dontSendNotification);
    amps.setVisible (track != nullptr && track->isDry);
    level.setValue (settings.trackDb, juce::dontSendNotification);
    if (! speed.isMouseButtonDown())
        speed.setValue (100.0 * studio.getSpeed(), juce::dontSendNotification);

    for (auto* part : std::initializer_list<juce::Component*> { &unloadButton, &level, &speed, &toStart, &playButton })
    {
        part->setEnabled (track != nullptr);
        part->setAlpha (track != nullptr ? 1.0f : 0.4f);
    }

    // What is on the disk should be what comes out.
    for (auto* part : std::initializer_list<juce::Component*> { &guitar, &format, &loadButton })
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
        repaint (headerArea);
    }

    trackWave.refresh();

    const auto isBusy = studio.isPlaying() || studio.isRecording();
    playButton.setIcon (isBusy ? Icon::stop : Icon::play);
    playButton.setTooltip (isBusy ? "Stop (space)" : "Play the track (space)");
    playButton.setEnabled (isBusy || studio.getTrack() != nullptr);
    playButton.setAlpha (playButton.isEnabled() ? 1.0f : 0.4f);
    record.setToggleState (studio.isRecording(), juce::dontSendNotification);
    record.setTooltip (studio.isRecording() ? "Stop recording" : "Record. A track starts at the same moment");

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

    const auto* track = studio.getTrack();
    return track == nullptr ? timeText (0.0) : timeText (studio.getPosition(), true) + " / " + timeText (track->seconds);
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
            studio.play();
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
    live.setBounds (liveArea);
    trackWave.setBounds (trackArea);

    auto header = headerArea;
    loadButton.setBounds (header.removeFromLeft (64));
    header.removeFromLeft (6);
    unloadButton.setBounds (header.removeFromLeft (30));
    speed.setBounds (header.removeFromRight (160));
    header.removeFromRight (52);
    level.setBounds (header.removeFromRight (160));
    header.removeFromRight (52);
    amps.setBounds (header.removeFromRight (124));

    auto controls = controlsArea;
    toStart.setBounds (controls.removeFromLeft (46));
    playButton.setBounds (controls.removeFromLeft (50));
    record.setBounds (controls.removeFromLeft (54));
    controls = controls.withSizeKeepingCentre (controls.getWidth(), 32);
    format.setBounds (controls.removeFromRight (196));
    controls.removeFromRight (16);
    mix.setBounds (controls.removeFromRight (54));
    controls.removeFromRight (16);
    guitar.setBounds (controls.removeFromRight (180));

    auto side = getLocalBounds().withLeft (getWidth() - margin - listWidth).withTrimmedRight (margin).withTrimmedTop (12).withTrimmedBottom (20);
    more.setBounds (side.removeFromTop (30).removeFromRight (44));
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
    g.drawText (track != nullptr ? track->name + (studio.isLoading() ? "  (calculating...)" : "") : juce::String ("No track"),
                headerArea.withLeft (unloadButton.getRight() + 12).withRight (nameEnd), juce::Justification::centredLeft, true);

    g.setColour (colour::dim);
    g.setFont (Look::label (15.0f));
    for (const auto& [slider, name] : { std::pair (&level, "LEVEL"), { &speed, "SPEED" } })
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
