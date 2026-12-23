#pragma once

#include "Pedal.h"

namespace barulheira
{
/** Every kind of pedal there is, in the order of a new project. Defined in PedalRegistry.cpp. */
const std::vector<PedalType>& pedalTypes();

/** Owns one pedal of each kind and runs the chosen ones in the chosen order.

    All pedals are prepared up front. Changing the board fades the sound out, swaps, and fades
    in again, without allocating memory or blocking the audio thread.
*/
class Board
{
public:
    explicit Board (ParameterState&);

    /** The board of a new project: one of each. */
    static juce::StringArray everyPedal();

    /** IDs of the pedals on the board, first to last. Unknown and repeated IDs are ignored. */
    void setOrder (const juce::StringArray& ids);
    juce::StringArray getOrder() const;

    /** All pedals, on the board or not. */
    const std::vector<std::unique_ptr<Pedal>>& getPedals() const    { return pedals; }
    Pedal* find (const juce::String& id) const;

    void prepare (double sampleRate, int maximumBlock, int channels);
    void process (juce::AudioBuffer<float>&, const Transport& = {});
    void reset();

    /** Delay of the wanted board, and of the one that is sounding right now. They differ only during a swap. */
    int getLatency() const;
    int getSoundingLatency() const                                  { return latencyOf (sounding); }
    int getMaximumLatency() const;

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
    int latencyOf (const Order&) const;

    std::vector<std::unique_ptr<Pedal>> pedals;
    Order wanted;                       // set by the user interface or the DAW
    Order sounding;                     // used by the audio thread
    mutable juce::SpinLock wantedLock;  // the audio thread only ever tries it
    std::atomic<bool> changed { false };
    juce::SmoothedValue<float> fade;
};
}
