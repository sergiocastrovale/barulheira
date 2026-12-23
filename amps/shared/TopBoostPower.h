#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** What the Vox AC30 with Top Boost and the Matchless DC-30 share: the second tube with a cathode follower and tone
    controls, the phase inverter with Cut, and four EL84 that find their own bias. There is no feedback from the speaker.

    It is cut in front of the phase inverter and of the power tubes.
*/
class TopBoostPower
{
public:
    static constexpr size_t supplies = 6;
    using Supply = circuit::Supply<supplies>;
    using Pair = circuit::Pair;

    struct Parts
    {
        double trebleFarads;
        double after;                                   // ohms after the tone controls, on the way to the point where channels meet
        double other;                                   // ohms from there to the other channel, or to ground
        double toInverter;                              // farads
        double gridBSeconds;                            // time constant at the second grid of the inverter, when nothing drives it
        double coupling, cutFarads;
        bool master;
        circuit::OutputTransformer transformer;
        circuit::CathodeBias bias;
        double halfOhms;                                // of its resistor for two tubes
        std::array<Supply::Filter, supplies> supply;
        double anodeVolts, halfAnodeVolts;              // at rest, with all power tubes and with half of them
    };

    enum { anodes, screens, inverterSupply, boostSupply, firstSupply, secondSupply };

    explicit TopBoostPower (const Parts&);

    /** What the stages in front draw from the last two supplies. */
    using Draws = std::array<Pair, 2>;

    struct Knobs { double treble, bass, cut, master; bool half; };     // half: with two power tubes instead of four
    void change (const Knobs&, const circuit::SpeakerLoad*);
    void refresh();
    void reset (const Knobs&, const circuit::SpeakerLoad*);

    /** What the stage in front has to know about the first tube here, as NextGrid makes it. */
    static constexpr circuit::NextGrid firstTube { 0.0, 50.0 };
    Pair firstCathode() const                           { return now.cathode; }
    Pair firstPlate() const                             { return now.plate; }
    /** The point where the channels meet. */
    Pair meetingPoint() const                           { return now.meeting; }
    /** The tail of the inverter, for a stage that drives its second grid. */
    Pair inverterTail() const                           { return now.tail; }
    Pair inverterCathodeB() const                       { return now.inverterCathodeB; }
    static constexpr circuit::NextGrid inverterTube { 0.25, 25.0 };

    /** Finds the resting voltages in rounds. Every round takes the grid of the first tube, and what the stages before draw. */
    void beginSettling (double sampleRate, const Draws&);
    void settle (double sampleRate, Pair grid, const Draws&);
    void finishSettling (Pair grid);

    /** Volts at the grid of the first tube, from the other channel and, with one, at the second grid of the inverter in.
        Volts at the speaker out. */
    Pair process (Pair grid, Pair other, const Draws&, const Pair* gridB = nullptr);

    struct Rest { std::array<double, supplies> supply; double cathodes, amperesPerTube; };
    Rest getRest() const;

    template <typename Function>
    void forAll (Function&& f)                          { f (boost); f (inverter.section); f (output.section); }

    Supply supply;

private:
    void setTubes (double perSide);
    Supply::Volts getDraws (const Draws&) const;
    circuit::LongTail<4, 5>::Inputs inverterInputs (Pair grid, Pair gridB) const;

    Parts parts;
    circuit::MultiSection<6, 6, 5, circuit::Triode, circuit::Triode, circuit::TriodeGrid> boost;
    circuit::LongTail<4, 5> inverter;
    circuit::OutputStage output;
    circuit::CathodeBias bias;
    double tubes = 2.0, wantedTubes = 2.0, tubeStep = 0.0;              // on each side

    int trebleTop = 0, trebleBottom = 0, bassTop = 0, bassBottom = 0, cut = 0, master = 0;
    const circuit::SpeakerLoad* speaker = nullptr;
    double gridBShare = 0.0;
    Pair grid3 { 0.0 }, drop { 0.0 };         // first grid of the inverter at rest, and how far it is below the tail
    Supply::Volts draws {};

    struct Memory { Pair cathode, plate, meeting, inverterCathode, inverterCathodeB, inverterPlate, tail, gridB; };
    Memory now, resting;
};
}
