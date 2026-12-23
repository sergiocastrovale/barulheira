#include "PedalEditor.h"

namespace barulheira
{
namespace
{
constexpr float minScale = 0.5f, maxScale = 1.5f;

juce::Rectangle<int> scaledBounds (juce::Point<float> centre, juce::Point<int> size, float scale)
{
    return juce::Rectangle<float> ((float) size.x * scale, (float) size.y * scale)
               .withCentre (centre * scale).toNearestInt();
}
}

PedalEditor::Look::Look()
{
    setColour (juce::BubbleComponent::backgroundColourId, juce::Colour (0xf0101216));
    setColour (juce::BubbleComponent::outlineColourId,    juce::Colour (0xff3a4048));
    setColour (juce::TooltipWindow::textColourId,         juce::Colours::white);
}

juce::Font PedalEditor::Look::getSliderPopupFont (juce::Slider&)
{
    return juce::Font (juce::FontOptions (15.0f, juce::Font::bold));
}

//==============================================================================
PedalEditor::PedalEditor (BaseProcessor& p)
    : AudioProcessorEditor (p), pedal (p), enclosure (p.createLayout().enclosure)
{
    setLookAndFeel (&look);
    setOpaque (true);

    const auto layout = p.createLayout();
    baseSize = { enclosure.getWidth() / 2, enclosure.getHeight() / 2 };

    for (const auto& spec : layout.knobs)
    {
        auto* parameter = p.params.getParameter (spec.parameterID);
        jassert (parameter != nullptr);

        KnobItem item;
        item.centre = spec.centre;
        item.knob = std::make_unique<Knob> (*art);
        item.knob->setTitle (parameter->getName (64));
        item.knob->setPopupDisplayEnabled (true, true, this, 1200);
        item.knob->setTextValueSuffix (" " + parameter->getLabel());
        addAndMakeVisible (*item.knob);
        item.attachment = std::make_unique<State::SliderAttachment> (p.params, spec.parameterID, *item.knob);
        item.knob->setDoubleClickReturnValue (true, parameter->convertFrom0to1 (parameter->getDefaultValue()));
        knobs.push_back (std::move (item));
    }

    for (const auto& spec : layout.footswitches)
    {
        auto* parameter = p.params.getParameter (spec.parameterID);
        jassert (parameter != nullptr);

        SwitchItem item;
        item.centre = spec.centre;
        item.ledCentre = spec.led;
        item.brightness = spec.brightness;
        item.led = std::make_unique<Led> (*art);
        item.button = std::make_unique<Footswitch> (*art);
        item.button->setTitle (parameter->getName (64));
        addAndMakeVisible (*item.led);
        addAndMakeVisible (*item.button);
        item.attachment = std::make_unique<State::ButtonAttachment> (p.params, spec.parameterID, *item.button);
        switches.push_back (std::move (item));
    }

    for (const auto& spec : layout.toggles)
    {
        auto* parameter = p.params.getParameter (spec.parameterID);
        jassert (parameter != nullptr);

        ToggleItem item;
        item.centre = spec.centre;
        item.toggle = std::make_unique<Toggle> (*art);
        item.toggle->setTitle (parameter->getName (64));
        addAndMakeVisible (*item.toggle);
        item.attachment = std::make_unique<State::ButtonAttachment> (p.params, spec.parameterID, *item.toggle);
        toggles.push_back (std::move (item));
    }

    const auto limit = [this] (float scale) { return baseSize.toFloat() * scale; };
    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio ((double) baseSize.x / (double) baseSize.y);
    setResizeLimits (juce::roundToInt (limit (minScale).x), juce::roundToInt (limit (minScale).y),
                     juce::roundToInt (limit (maxScale).x), juce::roundToInt (limit (maxScale).y));

    const auto scale = juce::jlimit (minScale, maxScale, p.getUiScale());
    ready = true;
    setSize (juce::roundToInt (limit (scale).x), juce::roundToInt (limit (scale).y));
    resized();  // setResizeLimits() may have chosen this very size already, and then setSize() does nothing

    timerCallback();
    startTimerHz (30);
}

PedalEditor::~PedalEditor()
{
    setLookAndFeel (nullptr);
}

void PedalEditor::paint (juce::Graphics& g)
{
    enclosure.draw (g, { enclosure.getWidth(), enclosure.getHeight() }, getLocalBounds());
}

void PedalEditor::resized()
{
    if (! ready)
        return;

    const auto scale = (float) getWidth() / (float) baseSize.x;

    for (auto& item : knobs)
        item.knob->setBounds (scaledBounds (item.centre, item.knob->frameSize(), scale));

    for (auto& item : switches)
    {
        item.button->setBounds (scaledBounds (item.centre, item.button->frameSize(), scale));
        item.led->setBounds (scaledBounds (item.ledCentre, item.led->frameSize(), scale));
    }

    for (auto& item : toggles)
        item.toggle->setBounds (scaledBounds (item.centre, item.toggle->frameSize(), scale));

    pedal.setUiScale (scale);
}

void PedalEditor::timerCallback()
{
    for (auto& item : switches)
        item.led->setBrightness (item.brightness());
}
}
