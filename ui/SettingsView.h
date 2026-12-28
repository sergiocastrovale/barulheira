#pragma once

#include "Buttons.h"
#include "MidiView.h"

namespace barulheira
{
/** What the cog opens, in the app: the sound card, and the foot switches. Covers everything below the strip. */
class SettingsView final : public juce::Component
{
public:
    enum class Tab { audio, midi };

    explicit SettingsView (Plugin&);

    /** Makes the page for the sound card, each time it is opened. Without it there is only MIDI. The page may tell the
        height that it needs in its property "height", and calls resized() here when that changes. */
    std::function<std::unique_ptr<juce::Component>()> createAudioPage;

    void setOpen (bool, Tab = Tab::audio);
    Tab getTab() const                                          { return tab; }
    juce::Button& getButton (Tab wanted)                        { return wanted == Tab::audio ? audioButton : midiButton; }
    juce::Component* getAudioPage() const                       { return audio.get(); }
    void refresh();

    void mouseDown (const juce::MouseEvent&) override;
    void paint (juce::Graphics&) override;
    void resized() override;

    MidiView midi;
    CrossButton close;

private:
    TabButton audioButton { "Audio" }, midiButton { "MIDI" };
    std::unique_ptr<juce::Component> audio;
    juce::Rectangle<int> panel;
    Tab tab = Tab::audio;
};
}
