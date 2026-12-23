#include "Editor.h"

namespace barulheira
{
Editor::Editor (Plugin& p)
    : AudioProcessorEditor (p), strip (p), board (p), chain (p), bottom (p), tuner (p), plugin (p)
{
    setOpaque (true);

    content.setSize (baseWidth, baseHeight);
    addAndMakeVisible (content);

    for (auto* part : std::initializer_list<juce::Component*> { &strip, &sections, &board, &chain, &bottom })
        content.addAndMakeVisible (part);

    content.addChildComponent (tuner);

    auto area = content.getLocalBounds();
    strip.setBounds (area.removeFromTop (stripHeight));
    sections.setBounds (area.removeFromTop (sectionsHeight));
    bottom.setBounds (area.removeFromBottom (bottomHeight));
    chain.setBounds (area.removeFromBottom (chainHeight));
    board.setBounds (area);
    tuner.setBounds (area);

    setLookAndFeel (&look);     // after adding the parts, which only then hear about it

    sections.onChange = [this] (Section section) { setSection (section); };
    bottom.onTuner = [this] { setTunerOpen (! tuner.isVisible()); };
    tuner.onClose = [this] { setTunerOpen (false); };

    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) baseWidth / baseHeight);
    setResizeLimits (juce::roundToInt (baseWidth * minScale), juce::roundToInt (baseHeight * minScale),
                     juce::roundToInt (baseWidth * maxScale), juce::roundToInt (baseHeight * maxScale));

    const auto scale = juce::jlimit (minScale, maxScale, p.getUiScale());
    ready = true;
    setSize (juce::roundToInt (baseWidth * scale), juce::roundToInt (baseHeight * scale));
    resized();  // setResizeLimits() may have chosen this very size already, and then setSize() does nothing

    changeListenerCallback (nullptr);
    refresh();
    plugin.addChangeListener (this);
    startTimerHz (30);
}

Editor::~Editor()
{
    plugin.removeChangeListener (this);
    setLookAndFeel (nullptr);
}

void Editor::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);
}

void Editor::resized()
{
    if (! ready)
        return;

    const auto scale = (float) getWidth() / (float) baseWidth;
    content.setTransform (juce::AffineTransform::scale (scale));
    plugin.setUiScale (scale);
}

void Editor::setTunerOpen (bool open)
{
    tuner.setOpen (open);
    bottom.refresh (open);
}

void Editor::setSection (Section section)
{
    if (tuner.isVisible())
        setTunerOpen (false);

    sections.setSection (section);
    board.setSection (section);
    chain.setSection (section);
}

void Editor::changeListenerCallback (juce::ChangeBroadcaster*)
{
    board.update();
    chain.update();
    strip.presetBar.refresh();
}

void Editor::refresh()
{
    strip.refresh();
    bottom.refresh (tuner.isVisible());
    board.refresh();
    chain.refresh();
    tuner.refresh();
}
}
