#include "TunerView.h"

namespace barulheira
{
namespace
{
constexpr double inTuneCents = 2.0;
}

TunerView::TunerView (Plugin& p) : plugin (p)
{
    setTitle ("Tuner");

    for (auto* button : { &lower, &higher, &close })
    {
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        addAndMakeVisible (button);
    }

    lower.setTooltip ("Lower the reference pitch");
    higher.setTooltip ("Raise the reference pitch");
    lower.onClick = [this] { changeReference (-1.0); };
    higher.onClick = [this] { changeReference (1.0); };
    close.onClick = [this] { if (onClose) onClose(); };
}

TunerView::~TunerView()
{
    plugin.tuner.open = false;
}

void TunerView::setOpen (bool open)
{
    // Sound from the last time is of no use.
    while (open && ! plugin.tuner.open && plugin.tuner.pull (samples.data(), (int) samples.size()) > 0) {}

    hz = 0.0;
    detectorRate = 0.0;
    plugin.tuner.open = open;
    setVisible (open);
}

void TunerView::changeReference (double step)
{
    plugin.setTunerReference (plugin.getTunerReference() + step);
    repaint();
}

TunerView::Note TunerView::noteFor (double frequency, double reference)
{
    static const char* const names[] { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    const auto exact = 69.0 + 12.0 * std::log2 (frequency / reference);
    const auto nearest = juce::roundToInt (exact);
    return { names[nearest % 12], nearest / 12 - 1, 100.0 * (exact - nearest) };
}

void TunerView::refresh()
{
    if (! isVisible())
        return;

    if (const auto rate = plugin.getSampleRate(); rate > 0.0 && ! juce::exactlyEqual (rate, detectorRate))
    {
        detectorRate = rate;
        detector.prepare (rate);
    }

    if (detectorRate <= 0.0)
        return;

    while (const auto count = plugin.tuner.pull (samples.data(), (int) samples.size()))
        detector.push (samples.data(), count);

    if (++ticks % 2 != 0)
        return;

    const auto before = hz;

    if (const auto pitch = detector.detect())
    {
        // Follow a new note at once, and calm down small wobbles of the same one.
        const auto sameNote = hz > 0.0 && std::abs (std::log2 (pitch->hz / hz)) < 0.03;
        hz = sameNote ? hz + 0.35 * (pitch->hz - hz) : pitch->hz;
        silentTicks = 0;
    }
    else if (++silentTicks > 12)
    {
        hz = 0.0;
    }

    if (! juce::exactlyEqual (before, hz))
        repaint();
}

void TunerView::resized()
{
    auto row = getLocalBounds().removeFromBottom (64).withSizeKeepingCentre (240, 32);
    lower.setBounds (row.removeFromLeft (40));
    higher.setBounds (row.removeFromRight (40));
    close.setBounds (getLocalBounds().removeFromTop (56).removeFromRight (110).withSizeKeepingCentre (76, 32));
}

void TunerView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);

    const auto area = getLocalBounds().toFloat();
    const auto centre = area.getCentreX();
    const auto reference = plugin.getTunerReference();
    const auto active = hz > 0.0;
    const auto note = active ? noteFor (hz, reference) : Note { "-", 0, 0.0 };
    const auto inTune = active && std::abs (note.cents) <= inTuneCents;
    const auto state = ! active ? colour::dim : inTune ? colour::good : colour::text;

    g.setColour (state);
    g.setFont (Look::label (150.0f));
    g.drawText (note.name, area.withTrimmedTop (62.0f).withHeight (150.0f), juce::Justification::centred);

    if (active)
    {
        g.setFont (Look::label (30.0f));
        const auto half = 0.5f * juce::GlyphArrangement::getStringWidth (Look::label (150.0f), note.name);
        g.drawText (juce::String (note.octave), juce::Rectangle<float> (centre + half + 8.0f, 166.0f, 40.0f, 34.0f), juce::Justification::centredLeft);
    }

    // Scale from 50 cents flat to 50 cents sharp.
    const auto width = 640.0f, top = 262.0f;

    for (int cents = -50; cents <= 50; cents += 5)
    {
        const auto x = centre + width * (float) cents / 100.0f;
        const auto tall = cents % 25 == 0;
        g.setColour (cents == 0 ? state : colour::dim.withAlpha (tall ? 0.8f : 0.4f));
        g.fillRect (juce::Rectangle<float> (cents == 0 ? 3.0f : 1.5f, tall ? 40.0f : 22.0f).withCentre ({ x, top }));
    }

    if (active)
    {
        const auto x = centre + width * (float) (note.cents / 100.0);
        g.setColour (inTune ? colour::good : colour::accent);
        g.fillRoundedRectangle (juce::Rectangle<float> (8.0f, 62.0f).withCentre ({ x, top }), 4.0f);
    }

    g.setFont (Look::label (22.0f));
    g.setColour (active ? colour::text : colour::dim);
    const auto deviation = std::abs (note.cents) < 0.05 ? 0.0 : note.cents;
    g.drawText (! active ? juce::String ("Play one string")
                         : inTune ? juce::String ("In tune")
                                  : juce::String (std::abs (deviation), 1) + (deviation < 0.0 ? " cents flat, tune up" : " cents sharp, tune down"),
                area.withTop (312.0f).withHeight (28.0f), juce::Justification::centred);

    g.setColour (colour::dim);
    g.setFont (Look::label (17.0f));

    if (active)
        g.drawText (juce::String (hz, 1) + " Hz", area.withTop (342.0f).withHeight (24.0f), juce::Justification::centred);

    g.drawText ("Output is silent while the tuner is open", area.withTop (398.0f).withHeight (24.0f), juce::Justification::centred);
    g.setColour (colour::text);
    g.drawText ("A = " + juce::String (juce::roundToInt (reference)) + " Hz", area.withTop (area.getBottom() - 64.0f), juce::Justification::centred);
}
}
