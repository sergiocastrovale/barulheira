#pragma once

#include "Takes.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_events/juce_events.h>

#include <atomic>
#include <memory>

namespace barulheira
{
/** Records what is played, and plays a track along with it. Only the app has one, because a DAW does all of this already.

    The track is a song or an earlier recording. A dry recording can also go in where the guitar comes in, to hear it
    through the pedals and amps of now.

    Recording a track and a guitar at the same time: the player hears the track late, and the guitar arrives late, by the
    delay of the sound card. The recording leaves out that much of the guitar, so both line up in its files.
*/
class Studio final : private juce::Timer
{
public:
    enum class Guitar { dry, chain, both };

    /** What the app remembers. */
    struct Settings
    {
        Guitar guitar = Guitar::both;
        bool mix = true;                        // with a track: also write everything into one file
        sound_files::Format format = sound_files::Format::wav;
        double timingMs = 0.0;                  // added to the delay that the sound card reports
        float trackDb = 0.0f;
        bool dryThroughAmps = true;

        static constexpr double mostTimingMs = 200.0;
        static constexpr float quietestDb = -40.0f, loudestDb = 6.0f;

        juce::String toText() const;
        static Settings fromText (const juce::String&);
    };

    struct Track
    {
        juce::File file;
        juce::String name;
        double seconds = 0.0;
        bool isDry = false;
        std::vector<juce::Range<float>> overview;
    };

    struct Message
    {
        juce::String text;
        bool isError = false;
    };

    static constexpr double longestTrackSeconds = 20.0 * 60.0, slowest = 0.5;
    static constexpr int columnsPerSecond = 120, overviewParts = 2000;

    /** folderNote: see Takes. */
    explicit Studio (juce::File folderNote);
    ~Studio() override;

    //==============================================================================
    // For the message thread

    const Settings& getSettings() const                         { return settings; }
    void setSettings (const Settings&);

    /** Starts together with the track, if there is one. preset: for the name. delay: samples from what goes into the
        plugin to what comes out. dryIsSingle: the guitar is on the left only. */
    void record (const juce::String& preset, int delay, bool dryIsSingle);
    /** Stops recording and playing. The files are ready a little later. */
    void stop();
    bool isRecording() const                                    { return take != nullptr; }
    double getRecordedSeconds() const;
    /** What is recorded now. Its files are on the disk already, but not complete. */
    const juce::String& getRecordingName() const                { return recordingName; }
    /** True while files are written or converted. */
    bool isSaving() const                                       { return saving > 0; }

    void load (const juce::File&, bool playAtOnce = false);
    void unload();
    /** Null without one. */
    const Track* getTrack() const                               { return track.get(); }
    /** True while a track is read or slowed down. */
    bool isLoading() const                                      { return loading > 0; }

    void play();
    bool isPlaying() const                                      { return playing; }
    /** In seconds of the track at its own speed, like all times here. */
    double getPosition() const                                  { return position; }
    void seek (double seconds);
    /** Repeats a part. An empty range plays everything. */
    void setLoop (juce::Range<double>);
    juce::Range<double> getLoop() const                         { return loop; }
    /** From 0.5 to 1. The pitch stays. */
    void setSpeed (double);
    double getSpeed() const                                     { return speed; }
    /** Whether the track goes in where the guitar does. */
    bool isThroughAmps() const                                  { return track != nullptr && track->isDry && settings.dryThroughAmps; }

    Takes& getTakes()                                           { return takes; }
    void convert (const Take&, sound_files::Format);
    /** Goes up when the recordings, the track or a message changed. */
    int getRevision() const                                     { return revision; }
    const Message& getMessage() const                           { return message; }
    void say (const juce::String&, bool isError = false);

    /** Everything that waits for the message thread. Runs by itself while that is alive. */
    void update();
    /** Stops, and waits until all recordings are safe. What is not converted yet stays a WAV. */
    void finish();
    /** For tests: waits for all files. */
    void wait();

    //==============================================================================
    // What the app tells about the sound card

    std::atomic<int> roundTrip { 0 };                           // samples from the output through the air back to the input
    std::atomic<bool> inputIsOff { false };

    //==============================================================================
    // For the audio thread. All blocks are at most as long as announced.

    void prepare (double sampleRate, int maximumBlock, int channels);
    /** Call first. Puts a dry track in the place of the guitar. True if a recording starts with this block. */
    bool begin (juce::AudioBuffer<float>& guitar, bool clicks);
    /** Call with what the player hears, and with the guitar delayed as much. Records both, then adds the track.
        True if it did. */
    bool end (juce::AudioBuffer<float>& chain, const juce::AudioBuffer<float>& dry);

    /** What the last few samples looked like. */
    struct Column
    {
        juce::Range<float> chain;
        float dry = 0.0f;
        bool recorded = false;
    };

    /** Returns how many columns were copied. */
    int pullColumns (Column* destination, int maximum);

private:
    /** A track as it is played: at the rate of the sound card and at the wanted speed. */
    struct Sound
    {
        std::shared_ptr<const juce::AudioBuffer<float>> audio;
        double sampleRate = 0.0, speed = 1.0;
        int track = 0;                          // tells tracks apart
    };

    /** A recording that is being made. */
    struct Recording
    {
        std::unique_ptr<juce::AudioFormatWriter::ThreadedWriter> dry, chain, track;
        juce::File dryFile, chainFile, trackFile, mixFile;
        bool keepChain = false;                 // or only make it for the mix
        int delay = 0, delayWithTrack = 0;      // samples of the guitar to leave out: with a dry track through the amps, with anything to play to

        // The audio thread's
        bool begun = false;
        int skip = 0;                           // that are still left out
        std::atomic<juce::int64> samples { 0 };
        std::atomic<bool> tooSlow { false };
    };

    struct Loop { float from, to; };            // seconds

    void timerCallback() override                               { update(); }
    void later (std::function<void()>);
    void changed()                                              { ++revision; }
    void readTrack (const juce::File&, bool playAtOnce);
    void makeSound();
    void hand (std::shared_ptr<const Sound>);
    void stopRecording (const Message&);
    void takeSound();
    void playInto (juce::AudioBuffer<float>&, int length);
    void addColumns (const juce::AudioBuffer<float>& chain, const juce::AudioBuffer<float>& dry);

    Settings settings;
    Takes takes;
    std::unique_ptr<Track> track;
    std::shared_ptr<const juce::AudioBuffer<float>> source;     // the track at full speed
    double sourceRate = 0.0, speed = 1.0;
    juce::Range<double> loop;
    Message message;
    juce::String recordingName;
    int revision = 0, saving = 0, loading = 0, trackNumber = 0, ticks = 0;
    std::atomic<int> wanted { 0 };                              // number of the last order for a sound. Older ones give up
    std::atomic<bool> quitting { false }, interrupted { false };

    juce::CriticalSection resultLock;
    std::vector<std::function<void()>> results;                 // of the threads below, for the message thread

    // Between the threads
    juce::SpinLock takeLock, soundLock;                         // the audio thread only ever tries them
    std::unique_ptr<Recording> take;
    std::shared_ptr<const Sound> incoming;                      // after the swap this is the old one
    std::atomic<bool> waiting { false }, playing { false }, through { false };
    std::atomic<double> position { 0.0 }, jump { -1.0 };        // seconds
    std::atomic<Loop> played { Loop { 0.0f, 0.0f } };
    std::atomic<float> trackGain { 1.0f };
    std::atomic<double> rate { 0.0 };
    std::atomic<int> outputs { 0 };

    // The audio thread's own
    std::shared_ptr<const Sound> sound;
    juce::AudioBuffer<float> block;                             // the track in this block, and in its last channel how far it is faded in
    juce::int64 at = 0;                                         // sample of the sound that comes next
    float fade = 0.0f, fadeStep = 0.0f;
    bool sounds = false, goesThrough = false;
    juce::SmoothedValue<float> gain;
    Column column;
    int columnSamples = 0;
    double columnPhase = 0.0;

    juce::AbstractFifo columnFifo { 1 << 12 };
    std::vector<Column> columns = std::vector<Column> (1 << 12);

    juce::TimeSliceThread writing { "Barulheira recording" };
    juce::ThreadPool files { 1 }, sounding { 1 };               // the first finishes recordings, the second reads tracks

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Studio)
};
}
