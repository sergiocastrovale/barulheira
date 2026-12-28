#pragma once

#include "Board.h"
#include "History.h"
#include "Presets.h"
#include "Scenes.h"
#include "Tempo.h"
#include "dsp/Doubler.h"
#include "dsp/Limiter.h"
#include "dsp/Metronome.h"
#include "dsp/NoiseGate.h"
#include "dsp/Transposer.h"
#include "studio/MidiControl.h"
#include "studio/Studio.h"

namespace barulheira
{
/** Remembers the highest peak between two looks of the user interface. */
class LevelMeter
{
public:
    void add (const juce::AudioBuffer<float>& block)
    {
        peak = juce::jmax (peak.load(), block.getMagnitude (0, block.getNumSamples()));
    }

    /** Linear peak since the last call. */
    float take()                                { return peak.exchange (0.0f); }

private:
    std::atomic<float> peak { 0.0f };
};

/** Hands the input signal to the tuner display without blocking the audio thread. */
class TunerFeed
{
public:
    std::atomic<bool> open { false };           // while open, the plugin is silent
    std::atomic<bool> listening { false };      // the same signal, but the sound goes on

    void push (const float* samples, int count);
    /** Returns how many samples were copied. */
    int pull (float* destination, int maximum);

private:
    juce::AbstractFifo fifo { 1 << 16 };
    std::vector<float> buffer = std::vector<float> (1 << 16);
};

/** Of the window. There are pictures of all gear for each of them, see ui/Artwork.h. */
enum class WindowSize { small, medium, large, huge };
inline constexpr std::array<const char*, 4> windowSizeNames { "Small", "Medium", "Large", "Huge" };

//==============================================================================
/** The plugin: input level, gate, transposer, pedalboard with amps, doubler, output level, limiter. The app adds what a DAW has already:
    a tempo with a metronome, and the Studio. */
class Plugin final : public juce::AudioProcessor,
                     public juce::ChangeBroadcaster,    // when the board or the preset changed
                     private ParameterState::Listener,
                     private juce::AsyncUpdater
{
public:
    explicit Plugin (juce::File presetFolder = Presets::defaultFolder());
    ~Plugin() override;

    ParameterState params;
    Presets presets;
    LevelMeter inputMeter, outputMeter;
    /** Always on. Only tests switch it off, to see how loud something really is. */
    std::atomic<bool> limits { true };
    TunerFeed tuner;
    Tempo tempo;
    Studio studio { presets.getFolder().getChildFile ("Recordings folder.txt") };
    Scenes scenes { *this };
    History history { *this };
    MidiControl midi { *this, presets.getFolder().getChildFile ("MIDI.json") };

    /** The app, and not a plugin in a DAW. */
    bool isApp() const                                          { return wrapperType == wrapperType_Standalone; }

    const Board& getBoard() const                               { return board; }
    /** Pedals and the place of the amps, first to last. Without that place, all amps go. In all scenes a new pedal is as it
        is in this one. */
    void setBoard (const juce::StringArray& ids);

    const AmpRig& getAmps() const                               { return board.getAmps(); }
    /** The first amp gets a place on the board, and the last one gives it back. */
    void setAmps (const AmpRig::Choices&);
    /** Both at once, without a look at the scenes. */
    void setBoard (juce::StringArray ids, const AmpRig::Choices&);
    /** After something about the scenes changed that no parameter tells. */
    void scenesChanged();

    /** An empty ID empties the slot. A slot that was empty also gets the cabinet that goes with the amp. If another slot
        has the same amp, this one becomes a copy of it, with its knobs, cabinet and microphone. A second amp turns on
        stereo and puts the first on the left and itself on the right. A third one starts in the middle. Taking one of two
        out turns on mono and puts the other one in the middle. */
    void setAmp (int slot, const juce::String& ampID);
    /** An empty ID stands for no cabinet. */
    void setCab (int slot, const juce::String& cabID);
    juce::Result loadCabFile (int slot, const juce::File&);
    /** Where the last impulse response came from. All projects share it. */
    juce::File getCabFolder() const;

    /** Of the editor. */
    WindowSize getWindowSize() const;
    void setWindowSize (WindowSize);
    bool isLive() const;                                        // which view is open
    void setLive (bool);
    double getTunerReference() const;                           // Hz of the A above middle C
    void setTunerReference (double);
    /** Whether echoes and reverbs go on when their pedal is switched off. */
    bool doEchoesRingOn() const;
    void setEchoesRingOn (bool);

    void setMetronome (bool);
    /** The track or the drums of the Studio. */
    void togglePlay();
    void toggleRecord();
    /** Records with the name of the preset. */
    void record()                                               { studio.record (presets.getCurrentName(), getLatencySamples()); }

    //==============================================================================
    void prepareToPlay (double sampleRate, int maximumBlockSize) override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;
    void reset() override;
    void releaseResources() override                            {}

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                             { return true; }
    juce::AudioProcessorParameter* getBypassParameter() const override;

    const juce::String getName() const override                 { return "Barulheira"; }
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    bool acceptsMidi() const override                           { return false; }
    bool producesMidi() const override                          { return false; }
    double getTailLengthSeconds() const override                { return board.getTailSeconds(); }

    int getNumPrograms() override                               { return 1; }
    int getCurrentProgram() override                            { return 0; }
    void setCurrentProgram (int) override                       {}
    const juce::String getProgramName (int) override            { return "Default"; }
    void changeProgramName (int, const juce::String&) override  {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

private:
    static void onMessageThread (std::function<void()>);
    void saveState (juce::MemoryBlock&);
    void loadState (const void*, int);
    void processChunk (juce::AudioBuffer<float>&, const Transport&);
    void addTrackAndClicks (juce::AudioBuffer<float>&, const juce::AudioBuffer<float>& dry, double beatsPerMinute);
    /** Of the DAW, or our own in the app. */
    Transport readTransport() const;
    void addMissingParameters (juce::XmlElement&) const;
    void readBoardFromState();
    void writeBoardToState();
    void boardChanged();
    /** Transposing takes time, but not transposing takes none. So the DAW hears about it when the knob leaves or reaches zero. */
    void updateLatency();
    void parameterChanged (const juce::String&, float) override;
    void handleAsyncUpdate() override                           { updateLatency(); }
    void copySlot (int from, int to);
    juce::File cabFolderNote() const                            { return presets.getFolder().getChildFile ("IR folder.txt"); }

    const std::atomic<float>& raw (const char* id) const        { return *params.getRawParameterValue (id); }

    Board board;

    const std::atomic<float>& input     = raw ("input");
    const std::atomic<float>& mono      = raw ("mono");
    const std::atomic<float>& gateOn    = raw ("gate_on");
    const std::atomic<float>& gate      = raw ("gate");
    const std::atomic<float>& transpose = raw ("transpose");
    const std::atomic<float>& doublerOn = raw ("doubler_on");
    const std::atomic<float>& doublerMs = raw ("doubler");
    const std::atomic<float>& output    = raw ("output");
    const std::atomic<float>& bypass    = raw ("bypass");

    juce::SmoothedValue<float> inputGain, outputGain;
    dsp::SmoothedSwitch monoSwitch, effectOn, audible;
    dsp::NoiseGate noiseGate { { 0.050, 0.060 } };
    dsp::Transposer transposer;
    dsp::Doubler doubler;
    dsp::Limiter limiter, sumLimiter;                           // the second one also holds the track and the metronome
    dsp::Metronome metronome;
    bool clicked = false;                                       // the metronome was on in the last block
    int counted = 0;                                            // samples of this block that belong to a count-in

    juce::AudioBuffer<float> dry;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> dryDelay { 1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Plugin)
};
}
