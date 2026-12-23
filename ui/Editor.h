#pragma once

#include "BoardView.h"
#include "ChainBar.h"
#include "TopStrip.h"
#include "TunerView.h"

namespace barulheira
{
/** The plugin window. Everything is laid out once at 1180 x 740 and scaled as a whole. */
class Editor final : public juce::AudioProcessorEditor,
                     private juce::ChangeListener,
                     private juce::Timer
{
public:
    static constexpr int baseWidth = 1180, baseHeight = 740, stripHeight = 128, chainHeight = 96;
    static constexpr float minScale = 0.5f, maxScale = 1.5f;

    explicit Editor (Plugin&);
    ~Editor() override;

    void resized() override;
    void paint (juce::Graphics&) override;

    void setTunerOpen (bool);

    /** One round of what the timer does. */
    void refresh();

    TopStrip strip;
    BoardView board;
    ChainBar chain;
    TunerView tuner;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override                       { refresh(); }

    Plugin& plugin;
    Look look;
    juce::Component content;
    juce::TooltipWindow tooltips { &content, 700 };
    bool ready = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Editor)
};
}
