#pragma once

#include "Look.h"
#include "Plugin.h"

namespace barulheira
{
/** All presets in one place: folders at the left, presets at the right, a search field on top. Covers everything below
    the strip while it is open. A click on a preset loads it and leaves the browser open, to listen to one after the other. */
class PresetBrowser final : public juce::Component
{
public:
    explicit PresetBrowser (Plugin&);

    std::function<void (const Presets::Entry&)> onLoad;
    std::function<void (const Presets::Entry&, bool)> onFavourite;
    std::function<void()> onNewFolder;

    /** Opens at the folder of the current preset, or at the favourites if they were shown last. */
    void setOpen (bool);
    /** Looks at the presets again, if it is open. */
    void update();

    /** Words that have to be in the name, folder, style or amps of a preset. Searches in all folders. */
    void setSearch (const juce::String&);

    struct Group
    {
        enum class Kind { all, favourites, title, factory, yours };
        Kind kind;
        juce::String name;                      // of the folder. Empty: presets without one
        bool operator== (const Group& o) const  { return kind == o.kind && name == o.name; }
    };

    const std::vector<Group>& getGroups() const                 { return groups; }
    void setGroup (const Group&);
    /** What the list shows now. */
    const std::vector<Presets::Entry>& getShown() const         { return shown; }

    /** A click on the preset in this row, or on its star. */
    void click (int row, bool onStar);
    /** Up and down load the neighbours, Enter closes, Esc empties the search field or closes. */
    bool keyPressed (const juce::KeyPress&) override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;

private:
    /** A list that asks functions what to do. */
    struct Rows final : public juce::ListBox,
                        private juce::ListBoxModel
    {
        explicit Rows (const juce::String& title);

        std::function<int()> count;
        std::function<void (juce::Graphics&, int row, juce::Rectangle<int>)> draw;
        std::function<juce::String (int row)> nameOf;
        std::function<void (int row, juce::Point<int>)> onClick;
        std::function<void()> onDoubleClick;

        int getNumRows() override                                                   { return count != nullptr ? count() : 0; }
        juce::String getNameForRow (int row) override                               { return nameOf (row); }
        void paintListBoxItem (int row, juce::Graphics&, int width, int height, bool) override;
        void listBoxItemClicked (int row, const juce::MouseEvent& e) override       { onClick (row, e.getPosition()); }
        void listBoxItemDoubleClicked (int, const juce::MouseEvent&) override       { onDoubleClick(); }
    };

    struct SearchField final : public juce::TextEditor
    {
        explicit SearchField (PresetBrowser& b) : browser (b) {}
        bool keyPressed (const juce::KeyPress& key) override                        { return browser.keyPressed (key) || juce::TextEditor::keyPressed (key); }
        PresetBrowser& browser;
    };

    static constexpr int starWidth = 34;

    void filter();
    bool isCurrent (const Presets::Entry&) const;
    int currentRow() const;
    void drawGroup (juce::Graphics&, int row, juce::Rectangle<int>) const;
    void drawPreset (juce::Graphics&, int row, juce::Rectangle<int>) const;

    Presets& presets;
    std::vector<Presets::Entry> entries, shown;
    std::vector<Group> groups;
    Group group { Group::Kind::all, {} };

    SearchField search { *this };
    Rows folders { "Folders" }, list { "Presets" };
    juce::TextButton newFolder { "New folder..." }, close { "Close" };
    juce::Rectangle<int> panel;
};
}
