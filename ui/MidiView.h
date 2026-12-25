#pragma once

#include "Plugin.h"
#include "Rows.h"

namespace barulheira
{
/** What can be done with the MIDI of a target: assign it, change how it works, remove it. */
juce::PopupMenu createMidiMenu (Plugin&, const juce::String& target);
/** Adds that to another menu. Does nothing in a DAW. */
void addMidiItems (juce::PopupMenu&, Plugin&, const juce::String& target);

/** All foot switches and pedals of the app, with what they do. */
class MidiView final : public juce::Component
{
public:
    explicit MidiView (Plugin&);

    void setOpen (bool);
    void refresh();

    /** Everything that has no control in the window, or not always. */
    juce::PopupMenu createActionMenu();
    /** What a pedal does, for people. */
    juce::String describe (const MidiControl::Assignment&) const;
    juce::String getStatus() const;

    bool keyPressed (const juce::KeyPress&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void paint (juce::Graphics&) override;
    void resized() override;

    juce::TextButton assign { "Assign..." }, again { "Look again" }, close { "Close" };

private:
    void show (juce::PopupMenu, juce::Component&);

    Plugin& plugin;
    MidiControl& midi;
    Rows list { "MIDI" };
    juce::Rectangle<int> panel;
    int revision = -1, messages = -1;
};

/** Asks for the foot switch while one is being assigned, and says for a moment which one it is. Above everything else. */
class MidiPrompt final : public juce::Component
{
public:
    explicit MidiPrompt (Plugin&);

    void refresh();
    juce::String getText() const                                { return text; }
    void paint (juce::Graphics&) override;
    void resized() override;

    juce::TextButton cancel { "Cancel" };

private:
    void say (const juce::String&, juce::uint32 milliseconds, bool isError = false);

    Plugin& plugin;
    juce::String target, text, note, shownError;
    juce::uint32 until = 0;
    bool isError = false;
};
}
