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

int Choice::getNeededWidth (int height) const
{
    auto sum = 0;
    for (const auto& button : buttons)
        sum += Look::widthFor (button->getButtonText(), height) + 4;
    return sum;
}

void Choice::resized()
{
    auto area = getLocalBounds();
    for (const auto& button : buttons)
        button->setBounds (area.removeFromLeft (Look::widthFor (button->getButtonText(), getHeight()) + 4).reduced (2, 0));
}
}
