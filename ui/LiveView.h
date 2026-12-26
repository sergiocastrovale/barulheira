#pragma once

#include "PitchReader.h"
#include "SceneBar.h"
#include "TempoBar.h"
#include "TopStrip.h"

namespace barulheira
{
/** Two buttons, one above the other: the live view, and the normal one with all controls. They have the same place in both. */
class ViewSwitch final : public juce::Component
{
public:
    static constexpr int width = 64, height = 68;

    ViewSwitch();

    /** Told which one was clicked. */
    std::function<void (bool live)> onChange;

    void setLive (bool);
    void paint (juce::Graphics&) override;
    void resized() override;

    struct Choice final : public WithMenu<juce::Button>
    {
        explicit Choice (const juce::String& name) : WithMenu (name) {}
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    };

    Choice live { "Live" }, studio { "Studio" };
};

/** The whole window for the stage: which preset and scene, what is on, whether the guitar is in tune, how loud it is. No knobs. */
class LiveView final : public juce::Component
{
public:
    explicit LiveView (Plugin&);
    ~LiveView() override;

    /** Listens to the guitar while it is open. The sound goes on. */
    void setOpen (bool);
    /** After presets, board or amps have changed. */
    void update();
    void refresh();

    void paint (juce::Graphics&) override;
    void resized() override;

    /** One pedal or amp. Lit in its own colour while it is on. A click switches it. */
    class Tile final : public WithMenu<juce::Button>
    {
    public:
        Tile (Plugin&, const juce::String& id, const juce::String& name, const juce::String& cab, juce::Colour);
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;

        const juce::String id, cab;

    private:
        const juce::Colour colour;
        ParameterState::ButtonAttachment attachment;
    };

    const std::vector<std::unique_ptr<Tile>>& getTiles() const  { return tiles; }

    WithMenu<juce::TextButton> previous { "Previous preset" }, next { "Next preset" };
    TempoBar tempo;
    SceneBar scenes;

private:
    struct Name { juce::String folder, preset; bool operator== (const Name&) const = default; };

    Name nameNow() const;
    void placeTiles();
    void paintTuner (juce::Graphics&, juce::Rectangle<float>) const;

    /** previous and next draw big triangles instead of their names. */
    struct Arrows final : public Look
    {
        void drawButtonText (juce::Graphics&, juce::TextButton&, bool highlighted, bool down) override;
    };

    Plugin& plugin;
    PitchReader pitch;
    Arrows arrows;
    MeterView inputMeter, outputMeter;
    std::vector<std::unique_ptr<Tile>> tiles;
    Name shown;
    juce::Rectangle<int> folderArea, nameArea, tunerArea, sceneArea, tileArea, bottomArea;
    juce::String recorded, drumPart;                            // time of the recording that is being made, what the drummer plays
    bool silent = false;                                        // for tuning
    int beatsLeft = 0;                                          // beats until it starts
};
}
