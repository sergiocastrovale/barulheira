#pragma once

#include "Kit.h"

#include <atomic>
#include <optional>

namespace barulheira
{
/** A groove from studio/grooves.txt. */
struct Groove
{
    struct Hit { double beat; Drum drum; float strength; };
    using Bar = std::vector<Hit>;               // in the order in which they sound

    juce::String style, name;
    int beats = 4, slowest = 0, fastest = 0;    // beats in a bar, and the tempo that it is good for
    std::array<std::vector<Bar>, 2> ways;       // A and B
    std::vector<Bar> fills;

    juce::String path() const                   { return style + "/" + name; }

    /** Every groove of the drummer, sorted by style. None without a kit. */
    static const std::vector<Groove>& all();
    /** The first one if there is none with this path. */
    static const Groove& find (const juce::String& path);
    /** Reads the text. problem: the first line that is wrong. */
    static std::vector<Groove> parse (const juce::String&, juce::String& problem);
};

/** What the drummer is asked to play: one groove for as long as you like, or parts one after the other. */
struct DrumSong
{
    struct Part
    {
        juce::String name, groove;
        int way = 0, bars = 8;
        bool fill = true;                       // in its last bar

        bool operator== (const Part&) const = default;
    };

    static constexpr int mostParts = 32, mostBars = 64;

    juce::String groove { "Rock/Straight" };
    int way = 0, fillEvery = 8;                 // 0: only when asked
    bool usesParts = false;
    std::vector<Part> parts;

    bool operator== (const DrumSong&) const = default;

    int getBars() const;                        // of all parts
    juce::var toVar() const;
    /** What is missing or makes no sense gets its default. */
    static DrumSong fromVar (const juce::var&);
};

/** The drummer. It plays exactly to the tempo that it is given for each block. The same song always sounds the same. */
class Drums
{
public:
    Drums();

    //==============================================================================
    // For the message thread

    /** While it plays, changes come with the next bar. */
    void set (const DrumSong&);
    const DrumSong& get() const                 { return song; }

    void setKit (std::shared_ptr<const Kit>);
    /** False also while the kit is still that of another sample rate. */
    bool hasKit() const                         { return juce::exactlyEqual (kitRate.load(), sampleRate.load()); }

    /** One fill in the next bar: 0 or 1, or the other one than last time with -1. */
    void playFill (int which = -1)              { wantedFill = which < 0 ? 2 : which; }
    bool isFillComing() const                   { return wantedFill >= 0; }
    /** With the next bar, or at the start of the next play. */
    void jumpTo (int part)                      { wantedPart = part; }
    int getWantedPart() const                   { return wantedPart; }
    /** Plays one part again and again. -1: goes on. */
    void repeat (int part)                      { repeated = part; }
    int getRepeated() const                     { return repeated; }

    int getPart() const                         { return nowPart; }
    /** Counted from the start of the part, or of the groove. */
    int getBar() const                          { return nowBar; }
    bool isInFill() const                       { return nowFill; }
    /** In this bar. */
    double getBeat() const                      { return nowBeat; }

    /** Throws away what is no longer played. Call now and then. */
    void update();

    /** Everything as a file, with the end ringing out. A groove alone is written with so many bars. */
    static juce::AudioBuffer<float> render (const DrumSong&, std::shared_ptr<const Kit>, double sampleRate, double beatsPerMinute, int barsOfGroove);

    //==============================================================================
    // For the audio thread

    void prepare (double sampleRate);
    /** The next sample is the first beat of a bar. */
    void start();
    /** Silence. */
    void hush();
    /** Beats in this bar. */
    int getBeats() const                        { return beats; }
    /** Beats in the bar with which it would start. */
    int getFirstBeats();
    /** Until the next bar starts. 0: it is not playing. */
    int getSamplesToBar (double beatsPerMinute) const;
    /** Adds the drums. False when the song is over and nothing sounds any more. */
    bool process (float* const* data, int channels, int length, double beatsPerMinute);

private:
    struct Place { int groove, way, bar, part, barOfPart; bool fill; };

    /** The song as the audio thread needs it. */
    struct Score
    {
        std::vector<const Groove*> grooves;
        std::vector<Place> places;              // empty: the first groove without an end
        int way = 0, fillEvery = 0;
    };

    struct Voice
    {
        const juce::int16* audio = nullptr;
        int left = 0, wait = 0;                 // samples
        float gain = 0.0f, fade = 1.0f;         // fade: what the gain is multiplied with in each sample
        Drum drum {};
    };

    static std::shared_ptr<const Score> makeScore (const DrumSong&);
    /** Whether the kit that was taken is there and has the right sample rate. */
    bool canPlay() const                        { return kit != nullptr && juce::exactlyEqual (kit->getSampleRate(), sampleRate.load()); }
    /** True if there is a new song. */
    bool take();
    int findPart (int) const;                   // its first place, or -1
    void nextBar();
    void strike (Drum, float strength, juce::uint32 seed);
    void play (float* const* data, int channels, int from, int length);

    DrumSong song;
    std::atomic<double> sampleRate { 48000.0 }, kitRate { 0.0 };        // 0: there is no kit

    juce::SpinLock lock;                        // the audio thread only ever tries it
    std::shared_ptr<const Score> nextScore;     // after the swap these are the old ones
    std::shared_ptr<const Kit> nextKit;
    std::atomic<bool> scoreWaits { false }, kitWaits { false };
    std::atomic<int> wantedFill { -1 }, wantedPart { -1 }, repeated { -1 }, nowPart { 0 }, nowBar { 0 };
    std::atomic<bool> nowFill { false };
    std::atomic<double> nowBeat { 0.0 };

    // The audio thread's own
    std::shared_ptr<const Score> score;
    std::shared_ptr<const Kit> kit;
    double position = 0.0;                                      // beats since the start of the bar
    const Groove::Bar* bar = nullptr;
    size_t nextHit = 0;
    int beats = 4, place = -1, count = 0, lastFill = 1;         // count: bars since the start
    bool isOver = false, crashes = false, wasFill = false;
    std::array<Voice, 48> voices;
};
}
