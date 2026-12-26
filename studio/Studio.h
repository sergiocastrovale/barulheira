#pragma once

#include "Drums.h"
#include "Takes.h"
#include "Trainer.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_events/juce_events.h>

#include <atomic>
#include <memory>

namespace barulheira
{
/** Records what is played, and plays a track or drums along with it. Only the app has one, because a DAW does all of this
    already.

    The track is a song or an earlier recording. A dry recording can also go in where the guitar comes in, to hear it
    through the pedals and amps of now.

    With a count-in, everything starts exactly with the first beat after it, also in the middle of a block.

    Recording a track and a guitar at the same time: the player hears the track late, and the guitar arrives late, by the
    delay of the sound card. The recording leaves out that much of the guitar, so both line up in its files.
*/
class Studio final : private juce::Timer
{
public:
    enum class Guitar { dry, chain, both };
    /** What there is to play along with. */
    enum class Backing { track, drums };

    /** What the app remembers. */
    struct Settings
    {
        Guitar guitar = Guitar::both;
        bool mix = true;                        // with a track: also write everything into one file
        sound_files::Format format = sound_files::Format::wav;
        double timingMs = 0.0;                  // added to the delay that the sound card reports
        float trackDb = 0.0f;
        bool dryThroughAmps = true;
        Backing backing = Backing::track;
        int countIn = 0;                        // bars
        Trainer trainer;
        float drumsDb = 0.0f;
        DrumSong drums;

        static constexpr double mostTimingMs = 200.0;
        static constexpr int longestCountIn = 2;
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

    /** Starts together with the track or the drums, after the count-in. While they play already it starts at once, with
        drums at the next bar. preset: for the name. delay: samples from what goes into the plugin to what comes out.
        dryIsSingle: the guitar is on the left only. */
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

    /** The track or the drums, after the count-in. */
    void play (bool withCountIn = true);
    bool isPlaying() const                                      { return playing; }
    /** Whether there is something to play along with. */
    bool hasBacking() const                                     { return usesDrums() ? drums.hasKit() : track != nullptr; }
    bool usesDrums() const                                      { return withDrums; }
    bool isCounting() const                                     { return counting; }
    /** Beats until it starts. 0: it does not wait for anything. */
    int getCount() const                                        { return countLeft; }

    Drums& getDrums()                                           { return drums; }
    /** Writes the drums into the folder of the recordings. */
    void exportDrums (double beatsPerMinute);
    /** In seconds of the track at its own speed, like all times here. */
    double getPosition() const                                  { return position; }
    void seek (double seconds);
    /** Repeats a part. An empty range plays everything. */
    void setLoop (juce::Range<double>);
    juce::Range<double> getLoop() const                         { return loop; }
    /** From 0.5 to 1. The pitch stays. */
    void setSpeed (double);
    double getSpeed() const                                     { return speed; }
    /** What the trainer works on: the track, or the tempo of the metronome and the drums. */
    bool trainsSpeed() const                                    { return settings.trainer.on && ! usesDrums() && track != nullptr; }
    bool trainsTempo() const                                    { return settings.trainer.on && ! trainsSpeed(); }
    /** Rounds or bars that are done since the last step. */
    int getRound() const                                        { return round; }
    /** Whether the track goes in where the guitar does. */
    bool isThroughAmps() const                                  { return track != nullptr && track->isDry && settings.dryThroughAmps && ! usesDrums(); }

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

    double bufferSeconds = 4.0;                                 // that the disk may be late. Tests are faster than any disk
    std::atomic<int> roundTrip { 0 };                           // samples from the output through the air back to the input
    std::atomic<bool> inputIsOff { false };

    //==============================================================================
    // For the audio thread. All blocks are at most as long as announced.

    void prepare (double sampleRate, int maximumBlock, int channels);

    /** The metronome at the start of a block. */
    struct Clock
    {
        double beat = 0.0, beatsPerMinute = 120.0;
        int beatsPerBar = 4;
        bool clicks = false;                    // it can be heard
    };

    /** What the metronome has to do in a block. */
    struct Orders
    {
        bool restarts = false;                  // the block starts with the first beat of a bar
        int counted = 0;                        // so many samples belong to the count-in, with clicks in any case
    };

    /** Call first. Starts what has to start, and puts a dry track in the place of the guitar. */
    Orders begin (juce::AudioBuffer<float>& guitar, const Clock&);
    /** After begin(): beats in a bar, which the drums know better. */
    int getBeatsPerBar (int ofMetronome) const                  { return drumsRun ? drums.getBeats() : countTarget > 0.0 ? countBeats : ofMetronome; }
    /** The tempo after a block that ended with this beat: another one if the trainer thinks that it is time. */
    double train (double beat, double beatsPerMinute, int beatsPerBar);
    /** Call with what the player hears, and with the guitar delayed as much. Records both, then adds the track and the
        drums. True if it did. */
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
        double start = 0.0;                     // of the audio, in seconds of the track
        bool isWhole = true;                    // or only a part, for the trainer
        int track = 0, number = 0;              // tell tracks and sounds apart

        double samplesPerSecond() const         { return sampleRate / speed; }
        juce::int64 sampleAt (double seconds) const     { return (juce::int64) ((seconds - start) * samplesPerSecond()); }
        bool covers (double from, double to) const      { return isWhole || (sampleAt (from) >= 0 && sampleAt (to) < audio->getNumSamples()); }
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
        int first = 0;                          // sample of the first block
        std::atomic<juce::int64> samples { 0 };
        std::atomic<bool> tooSlow { false };
    };

    struct Loop { float from, to; };            // seconds

    /** Does one job after the other on a thread of its own, which it only has once there is a job. In a DAW there never is. */
    class Worker
    {
    public:
        void addJob (std::function<void()> job)
        {
            if (pool == nullptr)
                pool = std::make_unique<juce::ThreadPool> (1);
            pool->addJob (std::move (job));
        }

        int getNumJobs() const                  { return pool != nullptr ? pool->getNumJobs() : 0; }

    private:
        std::unique_ptr<juce::ThreadPool> pool;
    };

    void timerCallback() override                               { update(); }
    void later (std::function<void()>);
    void changed()                                              { ++revision; }
    /** known: what is in the file, at sourceRate, should it be gone. */
    void readTrack (const juce::File&, bool playAtOnce, std::shared_ptr<const juce::AudioBuffer<float>> known = nullptr);
    void makeSound();
    void makeNextSound();
    int slowDown (double wantedSpeed, juce::Range<double> part, std::function<bool()> stopped, std::function<void (std::shared_ptr<const Sound>)> done);
    void checkSound();
    void startTrainer (bool fromStart);
    void setRange();
    juce::Range<double> partToPlay() const;
    void hand (std::shared_ptr<const Sound>);
    void handNext (std::shared_ptr<const Sound>);
    void loadKit();
    void startCounting();
    bool isDiskFull() const;
    void stopRecording (const Message&);
    void takeSound();
    void playInto (juce::AudioBuffer<float>&, int length, int first);
    void playDrums (juce::AudioBuffer<float>&, int length, int first, bool starts, double beatsPerMinute);
    void addColumns (const juce::AudioBuffer<float>& chain, const juce::AudioBuffer<float>& dry);

    Settings settings;
    Takes takes;
    std::unique_ptr<Track> track;
    std::shared_ptr<const juce::AudioBuffer<float>> source;     // the track at full speed
    double sourceRate = 0.0, speed = 1.0, nextSpeed = 0.0;
    juce::Range<double> loop, made;                             // made: the part of the track in the last sound
    std::shared_ptr<const Kit> kit;
    double kitRate = 0.0;
    Message message;
    juce::String recordingName;
    int revision = 0, saving = 0, loading = 0, trackNumber = 0, ticks = 0, soundNumber = 0, nextNumber = 0;
    bool loadingKit = false, speedWaits = false;
    std::atomic<int> wanted { 0 }, wantedNext { 0 };            // number of the last order for a sound. Older ones give up
    std::atomic<bool> quitting { false }, interrupted { false };

    juce::CriticalSection resultLock;
    std::vector<std::function<void()>> results;                 // of the threads below, for the message thread

    // Between the threads
    juce::SpinLock takeLock, soundLock;                         // the audio thread only ever tries them
    std::unique_ptr<Recording> take;
    std::shared_ptr<const Sound> incoming, incomingNext;        // after the swap these are the old ones
    std::atomic<bool> waiting { false }, nextWaits { false }, playing { false }, through { false }, withDrums { false }, counting { false };
    std::atomic<int> countBars { 0 }, countLeft { 0 }, round { 0 }, heard { 0 };        // heard: number of the sound
    std::atomic<int> roundsPerStep { 0 }, barsPerStep { 0 };    // of the trainer. 0: it is off
    std::atomic<double> tempoStep { 0.0 }, tempoGoal { 0.0 };
    std::atomic<double> position { 0.0 }, jump { -1.0 };        // seconds
    std::atomic<Loop> played { Loop { 0.0f, 0.0f } };
    std::atomic<float> trackGain { 1.0f }, drumGain { 1.0f };
    std::atomic<double> rate { 0.0 };
    std::atomic<int> outputs { 0 };

    // The audio thread's own
    std::shared_ptr<const Sound> sound, faster;                 // faster: what the trainer takes at the end of a round
    juce::AudioBuffer<float> block;                             // the track in this block, and in its last channel how far it is faded in
    juce::AudioBuffer<float> drumBlock;
    juce::int64 at = 0;                                         // sample of the sound that comes next
    float fade = 0.0f, fadeStep = 0.0f;
    bool sounds = false, goesThrough = false;
    bool fasterIsNew = false, blends = false, steps = false;      // blends: at the end of a round. steps: into the next sound
    juce::SmoothedValue<float> gain, gainOfDrums;
    Drums drums;
    bool drumsRun = false, drumsSound = false, records = false;
    float drumFade = 0.0f;
    double countTarget = 0.0, trainedFrom = 0.0;                // beats. The first is 0 while nothing is counted
    int countBeats = 4;
    Column column;
    int columnSamples = 0;
    double columnPhase = 0.0;

    juce::AbstractFifo columnFifo { 1 << 12 };
    std::vector<Column> columns = std::vector<Column> (1 << 12);

    juce::TimeSliceThread writing { "Barulheira recording" };
    Worker files, sounding;                                     // the first finishes recordings, the second reads tracks

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Studio)
};
}
