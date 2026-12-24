#pragma once

#include "BoardView.h"
#include "BottomBar.h"
#include "ChainBar.h"
#include "LiveView.h"
#include "PresetBrowser.h"
#include "RigView.h"
#include "SectionBar.h"
#include "StudioView.h"
#include "TopStrip.h"
#include "TunerView.h"

namespace barulheira
{
/** The plugin window. Everything is laid out once at 1180 x 780 and scaled as a whole. */
class Editor final : public juce::AudioProcessorEditor,
                     private juce::ChangeListener,
                     private juce::Timer
{
public:
    static constexpr int baseWidth = 1180, baseHeight = 780,
                         stripHeight = 100, sectionsHeight = 42, chainHeight = 88, bottomHeight = 44;
    static constexpr float minScale = 0.5f, maxScale = 1.5f;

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
    /** Undo, redo, and space to play in the Studio, in the app. A DAW has these keys for itself. */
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
    TunerView tuner;
    PresetBrowser browser;
    std::unique_ptr<StudioView> studio;                 // only in the app
    LiveView live;
    LiveSwitch liveSwitch;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override                       { refresh(); }
    void showPages();

    Plugin& plugin;
    Look look;
    juce::Component content;
    juce::TooltipWindow tooltips { &content, 700 };
    Section section = Section::pedals;
    bool ready = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Editor)
};
}
