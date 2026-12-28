#pragma once

#include "ControlMenu.h"
#include "Icons.h"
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

    /** Shows a peak level inside the dial, from -60 to 0 dB. The edge stays red after clipping until somebody clicks the dial. */
    void setLevel (float linearPeak);
    juce::Slider& getSlider()                                   { return slider; }
    void mouseDown (const juce::MouseEvent&) override;          // on the dial

private:
    /** The title. With a light in front if it can be switched. */
    struct Title final : public WithMenu<juce::Button>
    {
        Title() : WithMenu (juce::String()) {}
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;
        bool isSwitch = false;
    };

    void showState();

    Title title;
    WithMenu<juce::Slider> slider { juce::Slider::RotaryVerticalDrag, juce::Slider::TextBoxBelow };
    std::unique_ptr<ParameterState::SliderAttachment> sliderAttachment;
    std::unique_ptr<ParameterState::ButtonAttachment> switchAttachment;
    float level = 0.0f;
    bool clipped = false;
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

/** Browse, save and manage presets. */
class PresetBar final : public juce::Component,
                        private juce::TextEditor::Listener
{
public:
    explicit PresetBar (Plugin&);

    std::function<void()> onBrowse;                             // a click on the name

    /** Shows folder and name, with * if something was changed since. */
    void refresh();
    /** After presets or files have changed. */
    void update();
    void load (const Presets::Entry&);
    /** To the next preset (1) or the one before (-1). */
    void step (int direction)                                   { report (presets.step (direction)); }
    void setFavourite (const Presets::Entry&, bool);
    /** Opens the name field, as a choice in "Save as" does. */
    void startNaming (const juce::String& inFolder);
    /** Opens the name field for a new folder, and says what happens in it once it is there. */
    void startFolder (std::function<void (const juce::String& folder)> then = {});

    /** What Enter and Esc do in the name field. */
    void finishNaming (bool keep);

    /** The folders of the user and "New folder...". */
    juce::PopupMenu createFolderList (std::function<void (const juce::String& folder)> choose, const juce::String& ticked);
    juce::PopupMenu createMore();

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void save();
    void show (juce::PopupMenu, juce::Component& below);
    void ask (const juce::String& title, const juce::String& text, std::function<bool (const juce::String&)> done);
    void report (const juce::Result&, const juce::String& success = {});
    void showMessage (const juce::String&, bool isError);

    void textEditorReturnKeyPressed (juce::TextEditor&) override     { finishNaming (true); }
    void textEditorEscapeKeyPressed (juce::TextEditor&) override     { finishNaming (false); }
    void textEditorTextChanged (juce::TextEditor&) override          { mayReplace = false; }

    Plugin& plugin;
    History& history;
    Presets& presets;
    WithMenu<juce::ArrowButton> previous { "Previous preset", 0.5f, colour::dim }, next { "Next preset", 0.0f, colour::dim };
    IconButton star { Icon::star, "Favourite", "Add this preset to the favourites" };
    juce::TextButton name, saveButton { "Save" }, saveAsButton { "Save as" }, moreButton { "..." };
    juce::TextEditor nameEditor;
    std::function<bool (const juce::String&)> whenNamed;        // false: keep asking
    std::function<void()> afterwards;                           // what follows once the field is closed
    std::unique_ptr<juce::FileChooser> chooser;

    juce::String message;
    juce::uint32 messageUntil = 0;
    bool messageIsError = false, mayReplace = false;
};

/** Everything above the pedals. */
class TopStrip final : public juce::Component
{
public:
    static constexpr int margin = 20, dialWidth = 86;
    /** How far the dials on the right reach in. */
    static constexpr int rightPart = margin + 2 * dialWidth;

    explicit TopStrip (Plugin&);

    void refresh();
    void paint (juce::Graphics&) override;
    void resized() override;

    PresetBar presetBar;
    Dial& getInput()                                            { return input; }
    Dial& getOutput()                                           { return output; }

private:
    Plugin& plugin;
    Dial input, gate, transpose, doubler, output;
};
}
