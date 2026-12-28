#pragma once

#include "AddPanel.h"
#include "BoardView.h"
#include "BottomBar.h"
#include "ChainBar.h"
#include "LiveView.h"
#include "NameBar.h"
#include "PresetBrowser.h"
#include "RigView.h"
#include "SectionBar.h"
#include "SettingsView.h"
#include "StudioView.h"
#include "TopStrip.h"
#include "TunerView.h"

namespace barulheira
{
/** The plugin window. It is laid out for at least 1180 x 840 and scaled as a whole to one of four sizes. A window of another shape,
    like a maximised one, gets the largest of them that fits. What it has beyond that goes to the parts. */
class Editor final : public juce::AudioProcessorEditor,
                     public ControlMenus,
                     private juce::ChangeListener,
                     private juce::Timer
{
public:
    static constexpr int baseWidth = 1180, baseHeight = 840,
                         stripHeight = 100, sectionsHeight = 60, chainHeight = 116, bottomHeight = 36, nameHeight = 28;
    /** Of all window sizes. The same as in render/geometry.py, which has a set of pictures for each. */
    static constexpr std::array<float, 4> scales { 0.75f, 1.0f, 1.25f, 1.5f };

    static float scaleOf (WindowSize size)                      { return scales[(size_t) size]; }
    static juce::Point<int> pixelsOf (WindowSize);
    /** The largest one for so much room, at most wanted. The smallest if none fits. */
    static WindowSize largestFor (juce::Point<int> room, WindowSize wanted = WindowSize::huge);

    /** room: what there is on the screen. Not given: asks the screens. */
    explicit Editor (Plugin&, std::optional<juce::Point<int>> room = {});
    ~Editor() override;

    void resized() override;
    void paint (juce::Graphics&) override;

    /** Changes the window, and keeps that in the project. */
    void setWindowSize (WindowSize);
    /** The one whose pictures are shown. In a maximised window it may be another than the one of the project. */
    WindowSize getShownSize() const;
    juce::PopupMenu createSizeMenu();
    /** Called before the window gets one of the sizes. The app brings a maximised window back to normal. */
    std::function<void()> onWindowSize;

    void setTunerOpen (bool);
    /** From all controls to the view for the stage, and back. */
    void setLive (bool);
    /** Shows pedals, amps, cabinets or the Studio. Closes the tuner, which would cover them. */
    void setSection (Section);
    void setBrowserOpen (bool);
    /** All pedals, or on the pages of the amps and cabinets all amps, to choose from. */
    void setAddOpen (bool);
    /** The sound card and the foot switches, in the app. */
    void setSettingsOpen (bool, SettingsView::Tab = SettingsView::Tab::audio);
    bool showControlMenu (juce::Component&, const juce::String& target) override;
    /** Esc closes the pedals or amps to choose from. Page Up and Page Down go through the presets. Undo, redo, 1 to 4 for the scenes in the live view, and space to play in the Studio, in the app. A DAW has these keys for itself. */
    bool keyPressed (const juce::KeyPress&) override;
    /** Goes to the page with this pedal and scrolls to it, or to the tab of an amp if it is that of a slot. */
    void show (const juce::String& id);

    /** One round of what the timer does. */
    void refresh();

    TopStrip strip;
    SectionBar sections;
    BoardView board;
    RigView rig;
    ChainBar chain;
    BottomBar bottom;
    NameBar name;
    TunerView tuner;
    AddPanel add;
    AddButton addButton;                                // opens it
    PresetBrowser browser;
    std::unique_ptr<StudioView> studio;                 // only in the app
    LiveView live;
    ViewSwitch viewSwitch;
    SettingsView settings;
    MidiPrompt prompt;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override                       { refresh(); }
    void showPages();
    void showAddButton();
    void arrange();
    /** What there is for the window on the largest screen. Nothing if that is not known. */
    std::optional<juce::Point<int>> findRoom() const;
    void showTargetMenu (const juce::String& target, juce::Component* below);

    Plugin& plugin;
    Look look;
    ChosenRowLook sizeLook;                                     // of the menu of the window sizes
    juce::Component content;
    juce::TooltipWindow tooltips { &content, 700 };
    Section section = Section::pedals;
    std::optional<juce::Point<int>> givenRoom;
    float shownPixels = 0.0f;                           // of the screen, for each one of the layout
    bool ready = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Editor)
};
}
