#include "PedalView.h"

namespace barulheira
{
PedalView::PedalView (ParameterState& params, const juce::String& prefix, const PedalLayout& layout, const juce::String& power, float size)
    : id (prefix), powerID (power), scale (size), on (*params.getRawParameterValue (power)), enclosure (layout.enclosure), pictures (layout.pictures), box (layout.body() * size)
{
    setSize (juce::roundToInt ((float) enclosure.getWidth() * 0.5f * scale), juce::roundToInt ((float) enclosure.getHeight() * 0.5f * scale));

    for (const auto& spec : layout.painted)
        addPainted (params, spec);

    for (const auto& spec : layout.knobs)
    {
        auto knob = std::make_unique<Knob> (art->knob (spec.style.value_or (layout.knobStyle)), spec.turn);
        const auto frame = (knob->frameSize().toFloat() * layout.knobSize * spec.size).roundToInt();
        add (params, std::move (knob), frame, spec.control, spec.centre);

        if (spec.selector.isEmpty())
            continue;

        auto& slider = *knobs.back().knob;
        auto& selector = parameterOf (params, spec.selector);
        jobs.push_back ({ &slider, { { { &selector, params.getRawParameterValue (selector.getParameterID()), (float) spec.job } } } });
        // The front does not tell what it does right now.
        slider.textFromValueFunction = [text = slider.textFromValueFunction, name = selector.getText (selector.convertTo0to1 ((float) spec.job), 0) + ": "] (double value) { return name + text (value); };
    }

    for (const auto& spec : layout.faders)
    {
        auto fader = std::make_unique<Fader> (*art, layout.faderStyle, spec.travel, spec.sideways, scale);
        const auto frame = fader->frameSize();
        faders.push_back (fader.get());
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

    for (const auto& spec : layout.needles)
    {
        needles.push_back ({ std::make_unique<Needle> (spec, scale), spec.position });
        addAndMakeVisible (*needles.back().needle);
    }

    for (const auto& spec : layout.readouts)
    {
        readouts.push_back ({ std::make_unique<Readout> (spec, scale), spec.number });
        addAndMakeVisible (*readouts.back().readout);
    }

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

    if (layout.treadle)
    {
        treadle.emplace (layout.enclosure, *layout.treadle);
        addTreadle (params, *layout.treadle);
    }

    refresh();
}

/** Where to drag, and in front of it where to click. */
void PedalView::addTreadle (ParameterState& params, const PedalLayout::Treadle& spec)
{
    const auto bounds = (spec.area * scale).getIntersection (box).getSmallestIntegerContainer();
    auto slider = std::make_unique<Treadle> (bounds.getHeight());
    auto& s = *slider;
    s.setBounds (bounds);
    s.onValueChange = [this, &s]
    {
        if (treadle->setPosition (s.valueToProportionOfLength (s.getValue())))
            repaint();
    };
    add (params, std::move (slider), spec.control);
    s.onValueChange();

    auto buttons = spec.buttons;
    if (spec.button.isNotEmpty())
        buttons.push_back ({ spec.button, spec.toe });

    for (const auto& [control, place] : buttons)
    {
        auto button = std::make_unique<ToeSwitch>();
        button->setBounds ((place * scale).toNearestInt());
        add (params, std::move (button), control);
    }
}

juce::RangedAudioParameter& PedalView::parameterOf (ParameterState& params, const juce::String& control) const
{
    auto* parameter = params.getParameter (control == PedalLayout::powerControl ? powerID : id + "_" + control);
    jassert (parameter != nullptr);
    return *parameter;
}

void PedalView::addPainted (ParameterState& params, const PedalLayout::Painted& spec)
{
    const PaintedPlace place { (spec.area * 2.0f).toNearestInt(), spec.picture, 0.5f * scale };
    const auto reach = spec.reach.isEmpty() ? place.inView() : spec.reach * scale;

    if (spec.kind == PedalLayout::Painted::Kind::light)
    {
        leds.push_back ({ std::make_unique<Led> (pictures, place), {} });
        if (spec.brightness)
            leds.back().brightness = spec.brightness;
        else
            leds.back().brightness = [values = valuesOf (params, spec)] { return values.areSet() ? 1.0f : 0.0f; };

        addAndMakeVisible (*leds.back().led);
        return;
    }

    if (spec.kind == PedalLayout::Painted::Kind::next)
        return addNext (params, std::make_unique<PaintedSwitch> (pictures, place, reach, spec.kind), spec.control, spec.values.empty() ? Values {} : valuesOf (params, spec));

    if (spec.values.empty() && dynamic_cast<juce::AudioParameterChoice*> (&parameterOf (params, spec.control)) != nullptr)
        return add (params, std::make_unique<Selector> (pictures, place, spec.kind == PedalLayout::Painted::Kind::rotary), spec.control);

    auto button = std::make_unique<PaintedSwitch> (pictures, place, reach, spec.kind);

    if (spec.values.empty())
        add (params, std::move (button), spec.control);
    else
        addChoice (std::move (button), valuesOf (params, spec));
}

PedalView::Values PedalView::valuesOf (ParameterState& params, const PedalLayout::Painted& spec) const
{
    Values found;

    for (const auto& [control, value] : spec.values.empty() ? std::vector<PedalLayout::Painted::Value> { { spec.control, 1 } } : spec.values)
    {
        auto& parameter = parameterOf (params, control);
        found.items.push_back ({ &parameter, params.getRawParameterValue (parameter.getParameterID()), (float) value });
    }

    return found;
}

bool PedalView::Values::areSet() const
{
    return std::all_of (items.begin(), items.end(), [] (const Item& item) { return juce::approximatelyEqual (item.now->load(), item.value); });
}

void PedalView::Values::set() const
{
    for (const auto& item : items)
    {
        if (juce::approximatelyEqual (item.now->load(), item.value))
            continue;

        item.parameter->beginChangeGesture();
        item.parameter->setValueNotifyingHost (item.parameter->convertTo0to1 (item.value));
        item.parameter->endChangeGesture();
    }
}

/** A switch for one of several choices. Its title says what it sets. */
juce::String PedalView::Values::toString() const
{
    juce::StringArray names;

    for (const auto& item : items)
        names.add (item.parameter->getName (64) + " " + item.parameter->getText (item.parameter->convertTo0to1 (item.value), 0));

    return names.joinIntoString (", ");
}

void PedalView::addChoice (std::unique_ptr<juce::Button> button, Values values)
{
    button->setTitle (values.toString());
    if (values.items.size() == 1)
        setTarget (*button, "parameter:" + values.items.front().parameter->getParameterID());
    button->setClickingTogglesState (false);
    button->onClick = [this, values]
    {
        values.set();
        refresh();
    };
    addAndMakeVisible (*button);
    choices.push_back ({ std::move (button), std::move (values) });
}

/** A button that goes through all choices, while the other controls have the values given here. Else it sets those. */
void PedalView::addNext (ParameterState& params, std::unique_ptr<juce::Button> button, const juce::String& control, Values first)
{
    auto& parameter = parameterOf (params, control);

    button->setTitle (first.items.empty() ? parameter.getName (64) : first.toString() + ", " + parameter.getName (64) + " next");
    setTarget (*button, "parameter:" + parameter.getParameterID());
    button->setClickingTogglesState (false);
    button->onClick = [this, &parameter, first]
    {
        const auto at = juce::roundToInt (parameter.convertFrom0to1 (parameter.getValue()));
        if (first.areSet())
            turn (parameter, parameter.convertTo0to1 ((float) ((at + 1) % parameter.getNumSteps())));
        else
            first.set();

        refresh();
    };
    addAndMakeVisible (*button);
    if (first.items.empty())
        switches.push_back ({ std::move (button), nullptr });
    else
        choices.push_back ({ std::move (button), std::move (first) });
}

void PedalView::addLight (juce::Point<float> centre, std::function<float()> brightness)
{
    LedItem item { std::make_unique<Led> (*art), std::move (brightness) };
    place (*item.led, item.led->frameSize(), centre);
    leds.push_back (std::move (item));
}

void PedalView::add (ParameterState& params, std::unique_ptr<juce::Slider> slider, juce::Point<int> frameSize, const juce::String& control, juce::Point<float> centre)
{
    place (*slider, frameSize, centre);
    add (params, std::move (slider), control);
}

void PedalView::add (ParameterState& params, std::unique_ptr<juce::Slider> slider, const juce::String& control)
{
    auto* parameter = &parameterOf (params, control);

    slider->setTitle (parameter->getName (64));
    setTarget (*slider, "parameter:" + parameter->getParameterID());
    slider->setPopupDisplayEnabled (true, true, this, 1200);
    addAndMakeVisible (*slider);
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
    place (*button, frameSize, centre);
    add (params, std::move (button), control);
}

void PedalView::add (ParameterState& params, std::unique_ptr<juce::Button> button, const juce::String& control)
{
    auto* parameter = &parameterOf (params, control);

    button->setTitle (parameter->getName (64));
    setTarget (*button, "parameter:" + parameter->getParameterID());
    addAndMakeVisible (*button);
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

    for (auto& item : needles)
        item.needle->setPosition (on > 0.5f ? item.position() : 0.0f);

    for (auto& item : readouts)
        item.readout->show (on > 0.5f ? std::optional (item.number()) : std::nullopt);

    for (auto& item : jobs)
        item.knob->setVisible (item.values.areSet());

    for (auto& item : choices)
        item.button->setToggleState (item.values.areSet(), juce::dontSendNotification);
}

void PedalView::paint (juce::Graphics& g)
{
    if (treadle)
    {
        const auto set = enclosure.choose (0.5 * scale * g.getInternalContext().getPhysicalPixelScaleFactor());
        return Artwork::drawAt (g, treadle->getPicture (set), {}, enclosure.getSets()[set].factor, 0.5f * scale);
    }

    enclosure.drawPart (g, { enclosure.getWidth(), enclosure.getHeight() }, 0, 0.5f * scale);
}

bool PedalView::hitTest (int x, int y)
{
    return body().contains ((float) x, (float) y);
}
}
