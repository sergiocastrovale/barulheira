#pragma once

#include "Ring.h"
#include "Section.h"

#include <vector>

namespace barulheira::dsp
{
/** A loop of tape between a recording head and up to three playback heads, for two independent signals.

    What the recording head leaves lies on the tape by place, not by time. So when the motor changes its speed, the notes that are
    already on the tape bend like the real ones, until they have run past the heads. Everything that depends on the length of a
    wave on the tape, which is all of its loss of treble, is filtered along the tape too: slow tape is dark, fast tape is bright.

    No hiss, no splice, no worn spots.
*/
class Tape
{
public:
    using Pair = circuit::Pair;
    static constexpr size_t heads = 3;
    static constexpr double metresPerCell = 1.0e-6;

    struct Type
    {
        double full;                                // amperes of a peak that would magnetise the tape fully if it stayed straight
        double shortLoss, longLoss;                 // metres: the two lengths of wave, divided by 2 pi, where treble starts to get lost
        double volts;                               // of a playback head, when the magnetism turns from none to full in one second
        std::array<double, heads> places;           // metres behind the recording head. If that slides: the farthest one first
    };

    explicit Tape (const Type& t) : type (t) {}

    void prepare (double sampleRate)
    {
        rate = sampleRate;
        cells.assign ((size_t) juce::nextPowerOfTwo ((int) (*std::max_element (type.places.begin(), type.places.end()) / metresPerCell) + 64), {});
        mask = cells.size() - 1;
        reset();
    }

    /** An empty tape. Takes no time. */
    void reset()
    {
        recent.fill (Pair (0.0));
        before = first = second = Pair (0.0);
        newest = filled = 0;
        fraction = step = lastStep = 0.0;
    }

    /** Moves the tape for one step. Returns the volts of the playback heads, which are in series. Then call record(). */
    Pair play (double metresPerSecond, const std::array<double, heads>& loudness)
    {
        step = metresPerSecond / (rate * metresPerCell);
        auto slope = Pair (0.0);

        for (size_t h = 0; h < heads; ++h)
            if (loudness[h] > 0.0)
                slope = slope + read (type.places[h] / metresPerCell - fraction - lastStep - step) * Pair (loudness[h]);

        return slope * Pair (type.volts * metresPerSecond / metresPerCell);
    }

    /** The same for a machine with one playback head and a recording head that slides: that far away now, and coming closer that fast.
        While it runs after the tape it writes shorter waves, which are higher notes once they are played. */
    Pair play (double metresPerSecond, double metres, double closer)
    {
        step = (metresPerSecond - closer) / (rate * metresPerCell);
        return read (metres / metresPerCell - fraction - lastStep - step) * Pair (type.volts * metresPerSecond / metresPerCell);
    }

    /** Amperes through the recording head at the end of this step. */
    void record (Pair amperes)
    {
        magnetise (bend (amperes * Pair (1.0 / type.full)));
        write();
        lastStep = step;
    }

    /** What stays on the tape of a current. The bias of the machine makes it straight for small ones. The curve is that of particles whose
        thresholds are spread like a bell: 1 % of third harmonic at 0.4 of full, 3 % at 0.7. */
    static Pair bend (Pair x)
    {
        const auto z = x * Pair (0.886227);
        return tanh (z * (Pair (1.12838) + z * z * Pair (0.10277)));
    }

private:
    using Cell = std::array<float, 2>;

    /** Runs the losses along the tape, and keeps how steeply the magnetism changes from one cell to the next: that is what heads feel. */
    void magnetise (Pair now)
    {
        const auto shortCells = type.shortLoss / metresPerCell, longCells = type.longLoss / metresPerCell;
        const auto firstBefore = first;
        first = first + (now + before - first * Pair (2.0)) * Pair (step / (2.0 * shortCells + step));
        second = second + (first + firstBefore - second * Pair (2.0)) * Pair (step / (2.0 * longCells + step));
        before = now;
        recent = { recent[1], recent[2], recent[3], (first - second) * Pair (1.0 / longCells) };
    }

    /** Fills the cells that passed the head during the step before this one, because a curve needs a neighbour on either side. */
    void write()
    {
        const auto end = fraction + lastStep;

        for (auto place = 1.0; place <= end; place += 1.0)
        {
            const auto u = Pair ((place - fraction) / lastStep);
            const auto &a = recent[0], &b = recent[1], &c = recent[2], &d = recent[3];
            const auto y = b + Pair (0.5) * u * (c - a + u * (Pair (2.0) * a - Pair (5.0) * b + Pair (4.0) * c - d + u * (Pair (3.0) * (b - c) + d - a)));
            std::array<double, 2> both;
            y.store (both.data());
            newest = (newest + 1) & mask;
            cells[newest] = { (float) both[0], (float) both[1] };
            filled = juce::jmin (filled + 1, cells.size());
        }

        fraction = end - std::floor (end);
    }

    Pair read (double age) const
    {
        const auto whole = (size_t) age;
        const auto u = (float) (age - (double) whole);
        if (whole + 2 >= filled)
            return Pair (0.0);

        const auto &a = cells[(newest - whole + 1) & mask], &b = cells[(newest - whole) & mask], &c = cells[(newest - whole - 1) & mask], &d = cells[(newest - whole - 2) & mask];
        std::array<double, 2> y;
        for (size_t i = 0; i < 2; ++i)
            y[i] = Ring::between (a[i], b[i], c[i], d[i], u);

        return Pair::load (y.data());
    }

    Type type;
    std::vector<Cell> cells;
    size_t mask = 0, newest = 0, filled = 0;
    double rate = 1.0, fraction = 0.0, step = 0.0, lastStep = 0.0;      // in cells. fraction: how far the tape had moved past the newest one, one step ago
    std::array<Pair, 4> recent {};
    Pair before { 0.0 }, first { 0.0 }, second { 0.0 };
};
}
