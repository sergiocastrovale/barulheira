#include "Choice.h"

namespace barulheira
{
Choice::Choice (const juce::String& title, const juce::StringArray& texts, const juce::StringArray& tooltips)
{
    setTitle (title);

    for (int i = 0; i < texts.size(); ++i)
    {
        auto button = std::make_unique<juce::TextButton> (texts[i]);
        button->setTooltip (tooltips[i]);
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        button->onClick = [this, i] { setChosen (i); if (onChange != nullptr) onChange (i); };
        addAndMakeVisible (*button);
        buttons.push_back (std::move (button));
    }
}

void Choice::setChosen (int index)
{
    for (size_t i = 0; i < buttons.size(); ++i)
        buttons[i]->setToggleState ((int) i == index, juce::dontSendNotification);
}

void Choice::resized()
{
    // As wide as their texts, with the rest shared.
    auto sum = 0.0f;
    const auto widthOf = [] (const juce::TextButton& b) { return 16.0f + juce::GlyphArrangement::getStringWidth (Look::label (15.0f), b.getButtonText()); };
    for (const auto& button : buttons)
        sum += widthOf (*button);

    auto x = 0.0f;
    for (const auto& button : buttons)
    {
        const auto width = widthOf (*button) * (float) getWidth() / sum;
        button->setBounds (juce::Rectangle<float> (x, 0.0f, width, (float) getHeight()).toNearestInt().reduced (2, 0));
        x += width;
    }
}
}
