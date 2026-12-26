#include "MidiView.h"

namespace barulheira
{
namespace
{
constexpr int rowHeight = 34, sourceWidth = 170, howWidth = 210;

juce::RangedAudioParameter* parameterOf (Plugin& plugin, const juce::String& target)
{
    return plugin.params.getParameter (target.fromFirstOccurrenceOf (":", false, false));
}

/** Like the knob shows it. */
juce::String valueAt (Plugin& plugin, const juce::String& target, float position)
{
    const auto* parameter = parameterOf (plugin, target);
    if (parameter == nullptr)
        return {};

    const auto text = parameter->getText (position, 0);
    return juce::CharacterFunctions::isDigit (text.getLastCharacter()) ? (text + " " + parameter->getLabel()).trim() : text;
}
}

juce::PopupMenu createMidiMenu (Plugin& plugin, const juce::String& target)
{
    auto& midi = plugin.midi;
    const auto* found = midi.find (target);
    juce::PopupMenu menu;

    if (found == nullptr)
    {
        menu.addItem ("Assign MIDI", [&midi, target] { midi.learn (target); });
        return menu;
    }

    menu.addItem ("Assign again", [&midi, target] { midi.learn (target); });

    if (midi.isKnob (target))
    {
        for (const auto end : { &MidiControl::Assignment::lowest, &MidiControl::Assignment::highest })
        {
            juce::PopupMenu values;
            const auto set = [&midi, target, end] (float value) { midi.change (target, [end, value] (auto& a) { a.*end = value; }); };
            values.addItem ("Where the knob is now", [&plugin, target, set] { set (parameterOf (plugin, target)->getValue()); });
            values.addSeparator();

            for (int step = 0; step <= 10; ++step)
                values.addItem (valueAt (plugin, target, 0.1f * (float) step), true, std::abs (found->*end - 0.1f * (float) step) < 0.005f, [set, step] { set (0.1f * (float) step); });

            menu.addSubMenu ((end == &MidiControl::Assignment::lowest ? "Pedal up: " : "Pedal down: ") + valueAt (plugin, target, found->*end), values);
        }

        menu.addItem ("Reverse", [&midi, target] { midi.change (target, [] (auto& a) { std::swap (a.lowest, a.highest); }); });
    }
    else if (found->source.kind != MidiControl::Source::Kind::program)
    {
        menu.addItem ("The switch also sends when it is let go", true, ! found->everyMessage, [&midi, target] { midi.change (target, [] (auto& a) { a.everyMessage = ! a.everyMessage; }); });
    }

    menu.addItem ("Remove", [&midi, target] { midi.remove (target); });
    return menu;
}

void addMidiItems (juce::PopupMenu& menu, Plugin& plugin, const juce::String& target)
{
    if (! plugin.isApp())
        return;

    if (const auto* found = plugin.midi.find (target))
        menu.addSubMenu ("MIDI: " + found->source.toText(), createMidiMenu (plugin, target));
    else
        menu.addItem ("Assign MIDI", [&midi = plugin.midi, target] { midi.learn (target); });
}

//==============================================================================
MidiView::MidiView (Plugin& p) : plugin (p), midi (p.midi)
{
    setTitle ("MIDI foot control");

    list.setRowHeight (rowHeight);
    list.count = [this] { return (int) midi.get().size(); };
    list.nameOf = [this] (int row)
    {
        if (! juce::isPositiveAndBelow (row, midi.get().size()))
            return juce::String();

        const auto& assignment = midi.get()[(size_t) row];
        return midi.nameOf (assignment.target) + ", " + assignment.source.toText() + ", " + describe (assignment);
    };
    list.draw = [this] (juce::Graphics& g, int row, juce::Rectangle<int> area)
    {
        const auto& assignment = midi.get()[(size_t) row];
        g.setColour (colour::line);
        g.fillRect (area.removeFromBottom (1));
        auto text = area.reduced (10, 0);
        g.setFont (Look::label (17.0f));
        g.setColour (colour::dim);
        g.drawText ("...", text.removeFromRight (24), juce::Justification::centredRight, false);
        g.drawText (describe (assignment), text.removeFromRight (howWidth), juce::Justification::centredLeft, true);
        g.setColour (colour::accent);
        g.drawText (assignment.source.toText(), text.removeFromRight (sourceWidth), juce::Justification::centredLeft, true);
        g.setColour (colour::text);
        g.drawText (midi.nameOf (assignment.target), text, juce::Justification::centredLeft, true);
    };
    list.onClick = [this] (int row, juce::Point<int>) { show (createMidiMenu (plugin, midi.get()[(size_t) row].target), list); };
    list.onMenu = [this] (int row) { list.onClick (row, {}); };

    assign.setTooltip ("Scenes, presets, tempo, recording and drums. For a knob or a switch, right-click it");
    assign.onClick = [this] { show (createActionMenu(), assign); };
    again.setTooltip ("Tries to open the devices that another program was using");
    again.onClick = [this] { if (midi.onLookAgain != nullptr) midi.onLookAgain(); };
    close.onClick = [this] { setOpen (false); };

    for (auto* child : std::initializer_list<juce::Component*> { &list, &assign, &again, &close })
        addAndMakeVisible (child);
}

void MidiView::setOpen (bool open)
{
    setVisible (open);
    revision = -1;

    if (open)
    {
        if (midi.onLookAgain != nullptr)
            midi.onLookAgain();

        refresh();
    }
}

juce::String MidiView::describe (const MidiControl::Assignment& a) const
{
    if (midi.isKnob (a.target))
        return valueAt (plugin, a.target, a.lowest) + " to " + valueAt (plugin, a.target, a.highest);

    if (const auto* parameter = a.target.startsWith ("parameter:") ? parameterOf (plugin, a.target) : nullptr)
        return parameter->getNumSteps() > 2 ? "each press: the next one" : "each press: on or off";

    return "each press";
}

juce::PopupMenu MidiView::createActionMenu()
{
    juce::PopupMenu menu;

    for (const auto& action : MidiControl::actions())
    {
        if (action.id == "next_preset" || action.id == "tap" || action.id == "record")
            menu.addSeparator();

        const auto* found = midi.find (action.id);
        menu.addItem (action.name + (found != nullptr ? "   (" + found->source.toText() + ")" : juce::String()), [this, id = action.id] { midi.learn (id); });
    }

    return menu;
}

juce::String MidiView::getStatus() const
{
    const auto open = midi.getDevices().isEmpty() ? juce::String ("No MIDI device is connected") : "Connected: " + midi.getDevices().joinIntoString (", ");
    return midi.getBusyDevices().isEmpty() ? open : open + ". Cannot open " + midi.getBusyDevices().joinIntoString (", ") + ": another program may be using it";
}

void MidiView::show (juce::PopupMenu menu, juce::Component& below)
{
    menu.setLookAndFeel (&getLookAndFeel());
    auto options = juce::PopupMenu::Options().withDeletionCheck (*this);
    menu.showMenuAsync (&below == &list ? options.withMousePosition() : options.withTargetComponent (below));
}

void MidiView::refresh()
{
    if (! isVisible())
        return;

    if (std::exchange (revision, midi.getRevision()) != midi.getRevision())
    {
        list.updateContent();
        again.setVisible (! midi.getBusyDevices().isEmpty());
        repaint();
    }

    if (std::exchange (messages, midi.getMessages()) != midi.getMessages())
        repaint();
}

bool MidiView::keyPressed (const juce::KeyPress& key)
{
    if (! key.isKeyCode (juce::KeyPress::escapeKey))
        return false;

    setOpen (false);
    return true;
}

void MidiView::mouseDown (const juce::MouseEvent& e)
{
    if (! panel.contains (e.getPosition()))
        setOpen (false);
}

void MidiView::resized()
{
    panel = getLocalBounds().withTrimmedTop (6).withSizeKeepingCentre (juce::jlimit (820, 1100, getWidth() * 6 / 10), juce::jmin (juce::jmax (560, getHeight() - 138), getHeight() - 12)).withY (6);
    auto area = panel.reduced (18);
    auto top = area.removeFromTop (30);
    again.setBounds (top.removeFromRight (100));
    auto bottom = area.removeFromBottom (28);
    assign.setBounds (bottom.removeFromLeft (110));
    close.setBounds (bottom.removeFromRight (90));
    area.removeFromTop (34);
    area.removeFromBottom (12);
    list.setBounds (area);
}

void MidiView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor.withAlpha (0.72f));
    g.setColour (colour::raised);
    g.fillRoundedRectangle (panel.toFloat(), 9.0f);
    g.setColour (colour::line.brighter (0.15f));
    g.drawRoundedRectangle (panel.toFloat().reduced (0.5f), 9.0f, 1.0f);

    auto area = panel.reduced (18);
    g.setColour (colour::text);
    g.setFont (Look::label (22.0f));
    g.drawText ("MIDI foot control", area.removeFromTop (30), juce::Justification::centredLeft, false);
    g.setColour (midi.getBusyDevices().isEmpty() ? colour::dim : colour::bad);
    g.setFont (Look::label (16.0f));
    g.drawText (getStatus(), area.removeFromTop (24), juce::Justification::centredLeft, true);

    const auto isError = midi.getError().isNotEmpty();
    g.setColour (isError ? colour::bad : colour::dim);
    g.drawText (isError ? midi.getError() : midi.getLastMessage().isEmpty() ? juce::String ("Nothing has arrived yet") : "Last message: " + midi.getLastMessage(),
                assign.getBounds().withLeft (assign.getRight() + 16).withRight (close.getX() - 16), juce::Justification::centredLeft, true);

    if (midi.get().empty())
    {
        g.setColour (colour::text);
        g.setFont (Look::label (18.0f));
        g.drawFittedText ("Right-click a knob, a switch, a scene or a preset, and choose \"Assign MIDI\".\nThen press your foot switch, or move your pedal.", list.getBounds().reduced (30, 0), juce::Justification::centred, 3);
    }
}

//==============================================================================
MidiPrompt::MidiPrompt (Plugin& p) : plugin (p)
{
    cancel.onClick = [this]
    {
        target.clear();
        plugin.midi.stopLearning();
        setVisible (false);
    };
    addAndMakeVisible (cancel);
}

void MidiPrompt::say (const juce::String& what, juce::uint32 milliseconds, bool bad)
{
    text = what;
    isError = bad;
    until = milliseconds > 0 ? juce::Time::getMillisecondCounter() + milliseconds : 0;
    cancel.setVisible (milliseconds == 0);
    setVisible (true);
    repaint();
}

void MidiPrompt::refresh()
{
    auto& midi = plugin.midi;
    const auto& learning = midi.getLearning();

    if (learning.isNotEmpty())
    {
        const auto name = "\"" + midi.nameOf (learning) + "\"";
        const auto now = midi.getDevices().isEmpty() ? juce::String ("No MIDI device is connected. Plug it in, it will be found.") : juce::String();

        const auto isNew = std::exchange (target, learning) != learning, hasChanged = std::exchange (note, now) != now;

        if (isNew || hasChanged)
            say (midi.isKnob (learning) ? "Move the pedal for " + name : "Press the foot switch for " + name + " once, and let go", 0);
    }
    else if (const auto done = std::exchange (target, {}); done.isNotEmpty())
    {
        note.clear();

        if (const auto* found = midi.find (done); found != nullptr && midi.getError().isEmpty())
            say (midi.nameOf (done) + ": " + found->source.toText(), 2500);
        else
            setVisible (false);
    }

    if (const auto& error = midi.getError(); std::exchange (shownError, error) != error && error.isNotEmpty())
        say (error, 5000, true);

    if (isVisible() && until != 0 && juce::Time::getMillisecondCounter() > until)
        setVisible (false);
}

void MidiPrompt::resized()
{
    cancel.setBounds (getLocalBounds().removeFromRight (100).withSizeKeepingCentre (80, 30));
}

void MidiPrompt::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    g.setColour (colour::raised);
    g.fillRoundedRectangle (area, 9.0f);
    g.setColour (isError ? colour::bad : colour::accent);
    g.drawRoundedRectangle (area.reduced (1.0f), 9.0f, 2.0f);

    auto inside = getLocalBounds().reduced (20, 6);
    if (cancel.isVisible())
        inside.setRight (cancel.getX() - 10);

    g.setColour (colour::text);
    g.setFont (Look::label (20.0f));
    g.drawText (text, note.isEmpty() ? inside : inside.removeFromTop (inside.getHeight() * 3 / 5), juce::Justification::centredLeft, true);

    if (note.isNotEmpty())
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (16.0f));
        g.drawText (note, inside, juce::Justification::centredLeft, true);
    }
}
}
