#pragma once

#include "Choice.h"
#include "ControlMenu.h"
#include "studio/Studio.h"

namespace barulheira
{
/** Asks for a text: the question, a suggestion, and what to do with the answer. */
using Ask = std::function<void (const juce::String&, const juce::String&, std::function<void (const juce::String&)>)>;

/** What the drummer plays: the steps of a groove, or the parts of a song. A click on a part goes there, dragging moves it. */
class DrumLane final : public juce::Component,
                       public juce::SettableTooltipClient
{
public:
    DrumLane (Studio&, Ask);

    void refresh();
    /** The part that the controls work on. */
    int getSelected() const                                     { return selected; }
    void select (int part);
    /** Of a part, or of the plus sign behind the last one. */
    juce::Rectangle<int> boundsOf (int part) const;
    int partAt (juce::Point<int>) const;

    void addPart();
    /** Of a song: an intro, a verse and a chorus. */
    void startSong();
    void movePart (int from, int to);
    void rename (int part);
    juce::PopupMenu createMenu (int part);

    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;

private:
    const DrumSong& song() const                                { return studio.getSettings().drums; }
    void change (const std::function<void (DrumSong&)>&);
    void paintGroove (juce::Graphics&, juce::Rectangle<float>) const;
    void paintParts (juce::Graphics&) const;
    int rowsOfParts() const;

    Studio& studio;
    Ask ask;
    int selected = 0, dragged = -1, target = -1;                // target: where the dragged part would go
    struct Shown { int revision = -1, part = -1, bar = -1, step = -1, wanted = -1, repeated = -1; bool fill = false, playing = false; bool operator== (const Shown&) const = default; } shown;
};

/** Chooses what the lane shows: groove, variation, fill, and whole songs. */
class DrumControls final : public juce::Component
{
public:
    DrumControls (Studio&, DrumLane&, Ask);

    void refresh();
    void resized() override;

    juce::PopupMenu createGrooveMenu();
    juce::PopupMenu createSongMenu();
    juce::File getSongFolder() const                            { return studio.getTakes().getFolder().getChildFile ("Drum songs"); }

    std::function<void()> onExport;

    juce::TextButton groove, songs { "Songs" };
    WithMenu<juce::TextButton> fill { "Fill" };
    Choice way { "Variation", { "A", "B" }, { "The groove as it is", "Its louder brother, for the chorus" } };

private:
    /** Of the selected part, or of the only groove. */
    void change (const std::function<void (juce::String& groove, int& way)>&);
    void show (juce::PopupMenu, juce::Component&);
    void save (const juce::File&);

    Studio& studio;
    DrumLane& lane;
    Ask ask;
    juce::File opened;
};
}
