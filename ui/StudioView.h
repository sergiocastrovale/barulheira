#pragma once

#include "Icons.h"
#include "Plugin.h"
#include "Rows.h"
#include "WaveView.h"

namespace barulheira
{
/** One of a few texts, side by side. */
class Choice final : public juce::Component
{
public:
    Choice (const juce::String& title, const juce::StringArray& texts, const juce::StringArray& tooltips);

    std::function<void (int)> onChange;
    void setChosen (int);
    juce::TextButton& getButton (int index)                     { return *buttons[(size_t) index]; }
    void resized() override;

private:
    std::vector<std::unique_ptr<juce::TextButton>> buttons;
};

/** The page for recording and for playing along, only in the app. */
class StudioView final : public juce::Component,
                         public juce::FileDragAndDropTarget,
                         private juce::TextEditor::Listener
{
public:
    explicit StudioView (Plugin&);

    void refresh();
    void togglePlay();
    void toggleRecord();

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;

    bool isInterestedInFileDrag (const juce::StringArray&) override;
    void fileDragEnter (const juce::StringArray&, int, int) override;
    void fileDragExit (const juce::StringArray&) override;
    void filesDropped (const juce::StringArray&, int, int) override;

    const std::vector<Take>& getTakes() const                   { return takes; }
    /** What a click at this place of a row does. */
    void clickTake (int row, juce::Point<int>);
    juce::PopupMenu createTakeMenu (int row);
    juce::PopupMenu createMenu();
    static juce::Rectangle<int> partBounds (const Take&, Part, int width);

    /** Enter and Esc in the field. */
    void finishAsking (bool keep);
    juce::TextEditor& getField()                                { return field; }
    juce::String getStatus() const;

    LiveWave live;
    TrackWave trackWave;
    IconButton toStart { Icon::toStart, "Back to start", "Back to the start" }, playButton { Icon::play, "Play", {} }, record { Icon::record, "Record", {} };
    Choice guitar, format;
    juce::TextButton mix { "Mix" }, loadButton { "Load" }, unloadButton { "x" }, amps { "Through the amps" }, more { "..." };
    juce::Slider level { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight }, speed { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };

private:
    void change (const std::function<void (Studio::Settings&)>&);
    void showSettings();
    void drawTake (juce::Graphics&, int row, juce::Rectangle<int>) const;
    void ask (const juce::String& question, const juce::String& text, std::function<void (const juce::String&)> done);
    void show (juce::PopupMenu, juce::Component&);
    void chooseTrack();
    void chooseFolder();
    juce::String getTime() const;

    void textEditorReturnKeyPressed (juce::TextEditor&) override     { finishAsking (true); }
    void textEditorEscapeKeyPressed (juce::TextEditor&) override     { finishAsking (false); }
    void textEditorFocusLost (juce::TextEditor&) override            { finishAsking (false); }

    Plugin& plugin;
    Studio& studio;
    Rows list { "Recordings" };
    std::vector<Take> takes;
    juce::TextEditor field;
    juce::String question, shownStatus, shownTime;
    std::function<void (const juce::String&)> whenAnswered;
    std::unique_ptr<juce::FileChooser> chooser;
    int revision = -1;
    bool dropping = false;
};
}
