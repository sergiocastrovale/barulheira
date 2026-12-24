#include "TempoBar.h"

namespace barulheira
{
namespace
{
// Shares of the height
constexpr float dotShare = 0.55f, numberShare = 2.9f, tapShare = 1.65f, metronomeShare = 1.3f, gapShare = 0.24f;
constexpr juce::uint32 blinkMs = 110;

int part (float share, int height)      { return juce::roundToInt (share * (float) height); }
}

//==============================================================================
TempoBar::Number::Number (Tempo& t) : tempo (t)
{
    setTitle ("Tempo");
    setMinimumHorizontalScale (1.0f);
    setBorderSize ({});
    setJustificationType (juce::Justification::centredLeft);
    setColour (juce::Label::textColourId, colour::text);
    setColour (juce::Label::outlineWhenEditingColourId, colour::accent);

    onEditorShow = [this]
    {
        if (auto* typing = getCurrentTextEditor())
        {
            typing->setInputRestrictions (6, "0123456789.,");
            typing->setText (juce::String (tempo.get(), 1), false);
            typing->selectAll();
        }
    };

    onTextChange = [this]
    {
        if (const auto typed = getText().replaceCharacter (',', '.').getDoubleValue(); typed > 0.0)
            tempo.set (typed);
        refresh();
    };
}

void TempoBar::Number::refresh()
{
    if (isBeingEdited())
        return;

    const auto now = tempo.getPlayed();
    setText (now > 0.0 ? juce::String (isEditable() ? tempo.get() : now, 1) + " BPM" : juce::String ("- BPM"), juce::dontSendNotification);
}

void TempoBar::Number::mouseDown (const juce::MouseEvent& e)
{
    atMouseDown = tempo.get();
    Label::mouseDown (e);
}

void TempoBar::Number::mouseDrag (const juce::MouseEvent& e)
{
    if (! isEditable() || isBeingEdited() || ! e.mouseWasDraggedSinceMouseDown())
        return;

    // Whole numbers, or tenths with Shift.
    const auto way = -e.getDistanceFromDragStartY();
    tempo.set (e.mods.isShiftDown() ? atMouseDown + 0.1 * (way / 3) : std::round (atMouseDown + way / 3));
    refresh();
}

void TempoBar::Number::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    // A touchpad sends many small ones.
    const auto now = juce::Time::getMillisecondCounter();
    if (! isEditable() || isBeingEdited() || juce::approximatelyEqual (wheel.deltaY, 0.0f) || now - lastWheel < 30)
        return;

    lastWheel = now;
    tempo.set (std::round (10.0 * tempo.get() + (wheel.deltaY > 0.0f ? 1.0 : -1.0) * (e.mods.isShiftDown() ? 1.0 : 10.0)) / 10.0);
    refresh();
}

//==============================================================================
TempoBar::TempoBar (Plugin& p) : number (p.tempo), plugin (p), beats (p.tempo.beats)
{
    const auto inApp = plugin.isApp();
    number.setEditable (inApp);
    number.setMouseCursor (inApp ? juce::MouseCursor::UpDownResizeCursor : juce::MouseCursor::NormalCursor);
    number.setTooltip (inApp ? "Tempo for the metronome and for pedals with SYNC. Click to type, or drag up and down. Shift: finer" : "Tempo of the song in your DAW");
    addAndMakeVisible (number);

    // A tap counts when the finger comes down.
    tap.setTriggeredOnMouseDown (true);
    tap.setTooltip ("Click in time with the music. Four or five clicks are enough");
    tap.setMouseCursor (juce::MouseCursor::PointingHandCursor);
    tap.onClick = [this]
    {
        plugin.tempo.tap (juce::Time::getMillisecondCounterHiRes());
        number.refresh();
    };

    metronome.onClick = [this]
    {
        plugin.tempo.metronome = ! plugin.tempo.metronome;
        refresh();
    };
    metronome.onMenu = [this] { createMenu().showMenuAsync (juce::PopupMenu::Options().withTargetComponent (metronome).withDeletionCheck (*this)); };

    if (inApp)
    {
        addAndMakeVisible (tap);
        addAndMakeVisible (metronome);
    }

    refresh();
}

int TempoBar::widthFor (int height, bool inApp)
{
    return part (dotShare, height) + part (numberShare, height) + (inApp ? part (tapShare, height) + part (gapShare, height) + part (metronomeShare, height) : 0);
}

juce::PopupMenu TempoBar::createMenu()
{
    auto& tempo = plugin.tempo;
    juce::PopupMenu menu, bar, level;
    menu.setLookAndFeel (&getLookAndFeel());

    for (int count = Tempo::fewestBeats; count <= Tempo::mostBeats; ++count)
        bar.addItem (count == 1 ? juce::String ("1 (no accent)") : juce::String (count), true, tempo.beatsPerBar == count, [&tempo, count] { tempo.beatsPerBar = count; });

    for (const auto db : { 0, -6, -12, -18, -24, -30 })
        level.addItem (juce::String (db) + " dB", true, juce::roundToInt (tempo.levelDb.load()) == db, [&tempo, db] { tempo.levelDb = (float) db; });

    menu.addSectionHeader ("Metronome");
    menu.addSubMenu ("Beats in a bar", bar);
    menu.addSubMenu ("Level", level);
    return menu;
}

void TempoBar::refresh()
{
    number.refresh();
    metronome.setToggleState (plugin.tempo.metronome, juce::dontSendNotification);

    const auto now = juce::Time::getMillisecondCounter();
    if (const auto count = plugin.tempo.beats.load(); std::exchange (beats, count) != count)
        litUntil = now + blinkMs;

    if (const auto on = now < litUntil; std::exchange (lit, on) != on)
        repaint (dotBounds().expanded (2.0f).toNearestInt());
}

juce::Rectangle<float> TempoBar::dotBounds() const
{
    const auto height = (float) getHeight();
    return juce::Rectangle<float> (0.28f * height, 0.28f * height).withCentre ({ 0.2f * height, 0.5f * height });
}

void TempoBar::resized()
{
    const auto height = getHeight();
    auto row = getLocalBounds();
    row.removeFromLeft (part (dotShare, height));
    number.setFont (Look::label (0.62f * (float) height));
    number.setBounds (row.removeFromLeft (part (numberShare, height)));
    tap.setBounds (row.removeFromLeft (part (tapShare, height)));
    row.removeFromLeft (part (gapShare, height));
    metronome.setBounds (row.removeFromLeft (part (metronomeShare, height)));
}

void TempoBar::paint (juce::Graphics& g)
{
    g.setColour (lit ? colour::accent : colour::line);
    g.fillEllipse (dotBounds());

    if (metronome.isVisible())
    {
        g.setColour (colour::line);
        g.drawRoundedRectangle (metronome.getBounds().toFloat().reduced (0.5f), 6.0f, 1.0f);
    }
}
}
