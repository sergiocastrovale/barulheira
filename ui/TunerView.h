#pragma once

#include "Look.h"
#include "Plugin.h"
#include "dsp/PitchDetector.h"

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
    dsp::PitchDetector detector;
    std::vector<float> samples = std::vector<float> (8192);
    double detectorRate = 0.0, hz = 0.0;
    int ticks = 0, silentTicks = 0;
    juce::TextButton lower { "-" }, higher { "+" }, close { "Close" };
};
}
