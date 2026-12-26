#pragma once

#include "AmpRig.h"
#include "Pedal.h"

namespace barulheira
{
/** Owns one pedal of each kind and the amps, and runs the chosen ones in the chosen order.

    The amps with their cabinets are one place in that order, with the ID AmpRig::id. All pedals are prepared up front. Changing the board fades the sound out, swaps, and fades
    in again, without allocating memory or blocking the audio thread.
*/
class Board
{
public:
    explicit Board (ParameterState&);

    /** One of each. */
    static juce::StringArray everyPedal();

    /** The same order with a place for the amps, behind everything that drives an amp. No change if there is one. */
    static juce::StringArray withAmps (juce::StringArray);

    /** The same order with one more pedal, where it usually stands: behind the last one that comes before it when all are there. */
    static juce::StringArray withPedal (juce::StringArray, const juce::String& id);

    /** IDs of the pedals on the board and AmpRig::id, first to last. Unknown and repeated IDs are ignored. */
    void setOrder (const juce::StringArray& ids);
    juce::StringArray getOrder() const;

    /** All pedals, on the board or not. */
    const std::vector<std::unique_ptr<Pedal>>& getPedals() const    { return pedals; }
    Pedal* find (const juce::String& id) const;

    AmpRig& getAmps()                                               { return amps; }
    const AmpRig& getAmps() const                                   { return amps; }

    void prepare (double sampleRate, int maximumBlock, int channels);
    void process (juce::AudioBuffer<float>&, const Transport& = {});
    /** Instead of process(), while nobody hears it. Changes of the board still arrive, and with the next process() everything
        on it starts over. */
    void skip();
    void reset();

    /** Whether the echoes of a pedal go on when it is switched off. */
    void setEchoesRingOn (bool);

    /** Delay of the wanted board, and of the one that is sounding right now. They differ only during a swap. */
    int getLatency() const;
    int getSoundingLatency() const                                  { return latencyOf (sounding, amps.getSoundingLatency()); }
    int getMaximumLatency() const;

    /** So long something may be heard after the input has ended. */
    double getTailSeconds() const;

private:
    static constexpr size_t maximumPedals = 64;
    static constexpr double fadeSeconds = 0.010;

    struct Order
    {
        std::array<juce::uint8, maximumPedals> pedal {};
        size_t count = 0;

        bool contains (size_t index) const      { return std::find (pedal.begin(), pedal.begin() + count, index) != pedal.begin() + count; }
        bool operator== (const Order& o) const  { return count == o.count && std::equal (pedal.begin(), pedal.begin() + count, o.pedal.begin()); }
    };

    Order getWanted() const;
    void change();
    int latencyOf (const Order&, int latencyOfAmps) const;

    /** Calls action with the pedal of that number, or with the amps, which come after all pedals. */
    template <typename Action>
    decltype (auto) with (size_t number, Action&& action) const     { return number < pedals.size() ? action (*pedals[number]) : action (amps); }

    std::vector<std::unique_ptr<Pedal>> pedals;
    mutable AmpRig amps;
    Order wanted;                       // set by the user interface or the DAW
    Order sounding;                     // used by the audio thread
    mutable juce::SpinLock wantedLock;  // the audio thread only ever tries it
    std::atomic<bool> changed { false };
    juce::SmoothedValue<float> fade;
    bool skipped = false;
};
}
