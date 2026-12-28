#include "TunerView.h"

namespace barulheira
{
namespace
{
constexpr double inTuneCents = 2.0;
constexpr int blockHeight = 506;
}

TunerView::TunerView (Plugin& p) : plugin (p), pitch (p)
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
    if (open && ! plugin.tuner.open)
        pitch.start();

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
    if (isVisible() && pitch.refresh())
        repaint();
}

void TunerView::resized()
{
    auto row = getLocalBounds().withSizeKeepingCentre (getWidth(), blockHeight).removeFromBottom (64).withSizeKeepingCentre (224, 32);
    lower.setBounds (row.removeFromLeft (32));
    higher.setBounds (row.removeFromRight (32));
    close.setBounds (getLocalBounds().removeFromTop (56).removeFromRight (110).withSizeKeepingCentre (Look::widthFor (close.getButtonText(), 32), 32));
}

void TunerView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);

    // As a block in the middle of the height
    const auto area = getLocalBounds().withSizeKeepingCentre (getWidth(), blockHeight).toFloat();
    const auto centre = area.getCentreX();
    const auto reference = plugin.getTunerReference();
    const auto hz = pitch.getHz();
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
        g.drawText (juce::String (note.octave), juce::Rectangle<float> (centre + half + 8.0f, area.getY() + 166.0f, 40.0f, 34.0f), juce::Justification::centredLeft);
    }

    // Scale from 50 cents flat to 50 cents sharp.
    const auto width = 640.0f, top = area.getY() + 262.0f;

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
                area.withTrimmedTop (312.0f).withHeight (28.0f), juce::Justification::centred);

    g.setColour (colour::dim);
    g.setFont (Look::label (17.0f));

    if (active)
        g.drawText (juce::String (hz, 1) + " Hz", area.withTrimmedTop (342.0f).withHeight (24.0f), juce::Justification::centred);

    g.drawText ("Output is silent while the tuner is open", area.withTrimmedTop (398.0f).withHeight (24.0f), juce::Justification::centred);
    g.setColour (colour::text);
    g.drawText ("A = " + juce::String (juce::roundToInt (reference)) + " Hz", area.withTop (area.getBottom() - 64.0f), juce::Justification::centred);
}
}
