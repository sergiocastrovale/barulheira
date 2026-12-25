#pragma once

#include "Look.h"
#include "Plugin.h"

namespace barulheira
{
/** The four scenes of a preset. A click goes to one, and a right-click shows what else there is. */
class SceneBar final : public juce::Component,
                       private juce::TextEditor::Listener
{
public:
    explicit SceneBar (Plugin&);

    /** A light for one that is used. Those that are not are dark. */
    class SceneButton final : public juce::Button
    {
    public:
        explicit SceneButton (int number);
        void show (const juce::String& name, bool isUsed, bool isCurrent);
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;
        void mouseDown (const juce::MouseEvent&) override;
        std::function<void()> onMenu;

    private:
        const int number;
        juce::String name;
        bool used = false;
    };

    SceneButton& getButton (int scene)                          { return *buttons[(size_t) scene]; }
    juce::PopupMenu createMenu (int scene);
    void startNaming (int scene);
    /** Enter and Esc in the field. */
    void finishNaming (bool keep);
    juce::TextEditor& getField()                                { return field; }

    void refresh();
    void resized() override;

private:
    void textEditorReturnKeyPressed (juce::TextEditor&) override    { finishNaming (true); }
    void textEditorEscapeKeyPressed (juce::TextEditor&) override    { finishNaming (false); }
    void textEditorFocusLost (juce::TextEditor&) override           { finishNaming (true); }

    Plugin& plugin;
    std::array<std::unique_ptr<SceneButton>, Scenes::count> buttons;
    juce::TextEditor field;
    int named = -1;                                             // the one that is getting a name
};
}
