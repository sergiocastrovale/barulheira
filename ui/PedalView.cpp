#include "PedalView.h"

namespace barulheira
{
PedalView::PedalView (ParameterState& params, Pedal& p)
    : pedal (p), on (*params.getRawParameterValue (p.parameterID ("on"))), enclosure (p.createLayout().enclosure)
{
    const auto layout = pedal.createLayout();
    setSize (juce::roundToInt ((float) enclosure.getWidth() * 0.5f * scale), juce::roundToInt ((float) enclosure.getHeight() * 0.5f * scale));

    for (const auto& spec : layout.knobs)
    {
        auto* parameter = params.getParameter (pedal.parameterID (spec.control));
        jassert (parameter != nullptr);

        KnobItem item;
        item.knob = std::make_unique<Knob> (*art);
        item.knob->setTitle (parameter->getName (64));
        item.knob->setPopupDisplayEnabled (true, true, this, 1200);
        item.knob->setTextValueSuffix (" " + parameter->getLabel());
        place (*item.knob, item.knob->frameSize(), spec.centre);
        item.attachment = std::make_unique<State::SliderAttachment> (params, parameter->getParameterID(), *item.knob);
        item.knob->setDoubleClickReturnValue (true, parameter->convertFrom0to1 (parameter->getDefaultValue()));
        knobs.push_back (std::move (item));
    }

    for (const auto& spec : layout.footswitches)
    {
        LedItem item { std::make_unique<Led> (*art), spec.brightness };
        place (*item.led, item.led->frameSize(), spec.led);
        leds.push_back (std::move (item));

        auto button = std::make_unique<Footswitch> (*art);
        const auto size = button->frameSize();
        add (params, std::move (button), size, spec.control, spec.centre);
    }

    for (const auto& spec : layout.toggles)
    {
        auto button = std::make_unique<Toggle> (*art);
        const auto size = button->frameSize();
        add (params, std::move (button), size, spec.control, spec.centre);
    }

    refresh();
}

void PedalView::add (ParameterState& params, std::unique_ptr<juce::Button> button, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre)
{
    auto* parameter = params.getParameter (pedal.parameterID (control));
    jassert (parameter != nullptr);

    button->setTitle (parameter->getName (64));
    place (*button, frameSize, centre);
    auto attachment = std::make_unique<State::ButtonAttachment> (params, parameter->getParameterID(), *button);
    switches.push_back ({ std::move (button), std::move (attachment) });
}

void PedalView::place (juce::Component& control, juce::Point<int> frameSize, juce::Point<float> centre)
{
    addAndMakeVisible (control);
    control.setBounds (juce::Rectangle<float> ((float) frameSize.x * scale, (float) frameSize.y * scale)
                           .withCentre (centre * scale).toNearestInt());
}

void PedalView::refresh()
{
    for (auto& item : leds)
        item.led->setBrightness (on > 0.5f ? item.brightness() : 0.0f);
}

void PedalView::paint (juce::Graphics& g)
{
    enclosure.draw (g, { enclosure.getWidth(), enclosure.getHeight() }, getLocalBounds());
}

bool PedalView::hitTest (int x, int y)
{
    return body().contains ((float) x, (float) y);
}
}
