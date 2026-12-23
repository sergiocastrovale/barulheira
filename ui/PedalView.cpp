#include "PedalView.h"

namespace barulheira
{
PedalView::PedalView (ParameterState& params, const juce::String& prefix, const PedalLayout& layout, const juce::String& power, float size)
    : id (prefix), powerID (power), scale (size), on (*params.getRawParameterValue (power)), enclosure (layout.enclosure), box (layout.body() * size)
{
    setSize (juce::roundToInt ((float) enclosure.getWidth() * 0.5f * scale), juce::roundToInt ((float) enclosure.getHeight() * 0.5f * scale));

    for (const auto& spec : layout.knobs)
    {
        auto knob = std::make_unique<Knob> (*art);
        const auto frame = knob->frameSize();
        add (params, std::move (knob), frame, spec.control, spec.centre);
    }

    for (const auto& spec : layout.faders)
    {
        auto fader = std::make_unique<Fader> (*art, spec.travel, scale);
        const auto frame = fader->frameSize();
        add (params, std::move (fader), frame, spec.control, spec.centre);
    }

    for (const auto& spec : layout.footswitches)
    {
        addLight (spec.led, spec.brightness);

        auto button = std::make_unique<Footswitch> (*art);
        const auto frame = button->frameSize();
        add (params, std::move (button), frame, spec.control, spec.centre);
    }

    for (const auto& spec : layout.lights)
        addLight (spec.centre, spec.brightness);

    for (const auto& spec : layout.toggles)
    {
        if (dynamic_cast<juce::AudioParameterChoice*> (&parameterOf (params, spec.control)) != nullptr)
        {
            auto selector = std::make_unique<Selector> (*art);
            const auto frame = selector->frameSize();
            add (params, std::move (selector), frame, spec.control, spec.centre);
            continue;
        }

        auto button = std::make_unique<Toggle> (*art);
        const auto frame = button->frameSize();
        add (params, std::move (button), frame, spec.control, spec.centre);
    }

    refresh();
}

juce::RangedAudioParameter& PedalView::parameterOf (ParameterState& params, const juce::String& control) const
{
    auto* parameter = params.getParameter (control == PedalLayout::powerControl ? powerID : id + "_" + control);
    jassert (parameter != nullptr);
    return *parameter;
}

void PedalView::addLight (juce::Point<float> centre, std::function<float()> brightness)
{
    LedItem item { std::make_unique<Led> (*art), std::move (brightness) };
    place (*item.led, item.led->frameSize(), centre);
    leds.push_back (std::move (item));
}

void PedalView::add (ParameterState& params, std::unique_ptr<juce::Slider> slider, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre)
{
    auto* parameter = &parameterOf (params, control);

    slider->setTitle (parameter->getName (64));
    slider->setPopupDisplayEnabled (true, true, this, 1200);
    place (*slider, frameSize, centre);
    auto attachment = std::make_unique<State::SliderAttachment> (params, parameter->getParameterID(), *slider);
    // Only numbers have a unit, words like "off" do not.
    slider->textFromValueFunction = [text = slider->textFromValueFunction, unit = " " + parameter->getLabel()] (double value)
    {
        const auto shown = text (value);
        return juce::CharacterFunctions::isDigit (shown.getLastCharacter()) ? shown + unit : shown;
    };
    slider->setDoubleClickReturnValue (true, parameter->convertFrom0to1 (parameter->getDefaultValue()));
    knobs.push_back ({ std::move (slider), std::move (attachment) });
}

void PedalView::add (ParameterState& params, std::unique_ptr<juce::Button> button, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre)
{
    auto* parameter = &parameterOf (params, control);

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
