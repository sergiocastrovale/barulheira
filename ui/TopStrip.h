#pragma once

#include "Look.h"
#include "Plugin.h"

namespace barulheira
{
/** A title, a dial and its value, which can be typed. With a switch, the title is the switch. */
class Dial final : public juce::Component
{
public:
    /** switchID may be empty. */
    Dial (Plugin&, const juce::String& title, const juce::String& parameterID, const juce::String& switchID, const juce::String& tooltip);

    void resized() override;
    void enablementChanged() override;

private:
    /** The title. With a light in front if it can be switched. */
    struct Title final : public juce::Button
    {
        Title() : juce::Button (juce::String()) {}
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;
        bool isSwitch = false;
    };

    void showState();

    Title title;
    juce::Slider slider { juce::Slider::RotaryVerticalDrag, juce::Slider::TextBoxBelow };
    std::unique_ptr<ParameterState::SliderAttachment> sliderAttachment;
    std::unique_ptr<ParameterState::ButtonAttachment> switchAttachment;
};

/** Peak level from -60 to 0 dB. The light on top stays on after clipping until it is clicked. */
class MeterView final : public juce::Component,
                        public juce::SettableTooltipClient
{
public:
    explicit MeterView (const juce::String& name);

    void update (float linearPeak);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;

private:
    float level = 0.0f;                     // 0..1 of the height
    bool clipped = false;
};

/** Both words are visible, the chosen one is lit. */
class MonoStereoSwitch final : public juce::Button
{
public:
    explicit MonoStereoSwitch (ParameterState&);
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

private:
    ParameterState::ButtonAttachment attachment;
};

/** Browse, save and manage presets. */
class PresetBar final : public juce::Component,
                        private juce::TextEditor::Listener
{
public:
    explicit PresetBar (Plugin&);

    /** Shows the current name, with * if something was changed since. */
    void refresh();
    /** Opens the name field, as "Save as" does. */
    void startNaming();

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void save();
    void showList();
    void showMenu();
    void finishNaming (bool keep);
    void report (const juce::Result&, const juce::String& success = {});
    void showMessage (const juce::String&, bool isError);

    void textEditorReturnKeyPressed (juce::TextEditor&) override     { finishNaming (true); }
    void textEditorEscapeKeyPressed (juce::TextEditor&) override     { finishNaming (false); }
    void textEditorTextChanged (juce::TextEditor&) override          { mayReplace = false; }

    Presets& presets;
    juce::ArrowButton previous { "Previous preset", 0.5f, colour::dim }, next { "Next preset", 0.0f, colour::dim };
    juce::TextButton name, saveButton { "Save" }, saveAsButton { "Save as" }, moreButton { "..." };
    juce::TextEditor nameEditor;
    std::unique_ptr<juce::FileChooser> chooser;

    juce::String message;
    juce::uint32 messageUntil = 0;
    bool messageIsError = false, mayReplace = false;
};

/** Everything above the pedals. */
class TopStrip final : public juce::Component
{
public:
    explicit TopStrip (Plugin&);

    std::function<void()> onTuner;

    void refresh (bool tunerIsOpen);
    void paint (juce::Graphics&) override;
    void resized() override;

    PresetBar presetBar;

private:
    Plugin& plugin;
    MeterView inputMeter, outputMeter;
    Dial input, gate, doubler, output;
    MonoStereoSwitch monoStereo;
    juce::TextButton tunerButton { "TUNER" };
};
}
