#pragma once

#include "Look.h"
#include "PitchReader.h"

namespace barulheira
{
/** A chromatic tuner over the whole board. The plugin is silent while it is open. */
class TunerView final : public juce::Component
{
public:
    explicit TunerView (Plugin&);
    ~TunerView() override;

    std::function<void()> onClose;

    void setOpen (bool);
    /** Reads new sound from the plugin. Call about 30 times a second. */
    void refresh();

    void paint (juce::Graphics&) override;
    void resized() override;

    struct Note { juce::String name; int octave; double cents; };
    static Note noteFor (double hz, double reference);

private:
    void changeReference (double step);

    Plugin& plugin;
    PitchReader pitch;
    juce::TextButton lower { "-" }, higher { "+" }, close { "Close" };
};
}
