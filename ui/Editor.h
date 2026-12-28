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
/** The plugin window. It is laid out for at least 1180 x 840 and scaled as a whole, up to one and a half times. What a larger
    window, or one of another shape, has beyond that goes to the parts. */
class Editor final : public juce::AudioProcessorEditor,
                     public ControlMenus,
                     private juce::ChangeListener,
                     private juce::Timer
{
public:
    static constexpr int baseWidth = 1180, baseHeight = 840,
                         stripHeight = 100, sectionsHeight = 46, chainHeight = 116, bottomHeight = 36, nameHeight = 28;
    static constexpr float minScale = 0.5f, maxScale = 1.5f;
    static constexpr int largestWidth = 3440, largestHeight = 1440;

    explicit Editor (Plugin&);
    ~Editor() override;

    void resized() override;
    void paint (juce::Graphics&) override;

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
    void showTargetMenu (const juce::String& target, juce::Component* below);

    Plugin& plugin;
    Look look;
    juce::Component content;
    juce::TooltipWindow tooltips { &content, 700 };
    Section section = Section::pedals;
    bool ready = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Editor)
};
}
