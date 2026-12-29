#pragma once

#include "SpeakerLoad.h"
#include "Tube.h"

/** What tube power amps share: transformer, speaker and supply. */
namespace barulheira::dsp::circuit
{
/** An output transformer for push-pull tubes. Everything is measured at the whole primary, except where noted. */
struct OutputTransformer
{
    double primary;                         // ohms from anode to anode with the nominal load
    double inductance, leakage;             // henries
    double primaryOhms;                     // resistance of the wire
    double secondaryOhms, secondaryNominal; // of the winding for that many ohms
    double capacitance;

    /** Volts at one half of the primary per volt at a winding for that many ohms. */
    double ratio (double nominal) const     { return std::sqrt (primary / 4.0 / nominal); }
};

/** Two groups of pentodes that take turns, the output transformer and the speaker.

    Everything is drawn as seen from one half of the primary, so the transformer itself disappears: the current of
    one side pushes a node up, that of the other side pulls it down, and one anode moves with it and one against it.

    tapped: the screens can hang on the primary, somewhere between its centre and the anode of the same side.
    Tubes: Pentodes, or PentodeGroups for two unequal pairs, whose outer grids the amp sets itself before each process().
*/
template <bool tapped, typename Tubes = Pentodes>
class PushPull
{
public:
    PushPull (const PentodeType& type, double tubesPerSide) : section (Tubes (type, tubesPerSide), Tubes (type, tubesPerSide)) {}

    /** Call once. sharedScreenOhms: between the supply and the resistors of both sides, without a capacitor behind it. */
    void draw (const OutputTransformer& t, const SpeakerLoad& speaker, double screenOhmsPerSide, double sharedScreenOhms = 0.0)
    {
        transformer = t;
        auto& n = section.net;
        const auto supply = n.input(), screens = n.input(), otherScreens = tapped ? n.input() : screens;
        const auto primary = n.node(), upper = n.node(), lower = n.node(), mirror = n.copy (lower, -1.0);

        // Each half of the wire carries the current of one side only.
        n.resistor (upper, primary, t.primaryOhms / 2.0);
        n.resistor (lower, primary, t.primaryOhms / 2.0);

        n.inductor (primary, n.ground, t.inductance / 4.0);
        n.capacitor (primary, n.ground, t.capacitance * 4.0);

        const auto wire = n.node(), terminal = n.node();
        n.resistor (primary, wire, t.secondaryOhms * t.primary / t.secondaryNominal / 4.0);
        n.inductor (wire, terminal, t.leakage / 4.0);

        const auto coil = n.node(), lossy = n.node(), cone = n.node();
        coilOhms = n.resistor (terminal, coil, 1.0);
        coilHenries = n.inductor (coil, lossy, 1.0);
        lossOhms = n.resistor (lossy, cone, 1.0);
        lossHenries = n.inductor (lossy, cone, 1.0);
        coneOhms = n.resistor (cone, n.ground, 1.0);
        coneFarads = n.capacitor (cone, n.ground, 1.0);
        coneHenries = n.inductor (cone, n.ground, 1.0);
        connect (speaker);

        jassert (! tapped || sharedScreenOhms <= 0.0);
        const auto screenFeed = sharedScreenOhms > 0.0 ? n.node() : screens;
        if (sharedScreenOhms > 0.0)
            n.resistor (screens, screenFeed, sharedScreenOhms);

        for (const auto up : { true, false })
        {
            n.port (supply, up ? upper : mirror, up ? n.ground : lower, up ? upper : n.ground);

            const auto screen = n.node();
            screenOhms[up ? 0 : 1] = n.resistor (tapped && ! up ? otherScreens : screenFeed, screen, screenOhmsPerSide);
            n.port (screen, n.ground);
        }

        // A tap moves with a share of what the anode does, and its current counts for the same share of the turns.
        if constexpr (tapped)
        {
            follows = { n.follow (screens, upper, 0.0), n.follow (otherScreens, lower, 0.0) };
            echoes = { n.echo (1, n.ground, upper, 0.0), n.echo (3, lower, n.ground, 0.0) };
        }

        n.output (terminal);
    }

    /** Does not allocate. The change is heard from the next refresh() of the section. */
    void connect (const SpeakerLoad& s)
    {
        const auto scale = transformer.primary / 4.0 / s.nominal, omega = juce::MathConstants<double>::twoPi * s.resonance;
        voltsPerVolt = 1.0 / transformer.ratio (16.0);
        section.setOhms (coilOhms, s.coil * scale);
        section.setHenries (coilHenries, s.inductance * scale);
        section.setOhms (lossOhms, s.lossOhms * scale);
        section.setHenries (lossHenries, s.lossyInductance * scale);
        section.setOhms (coneOhms, s.peakOhms * scale);
        section.setHenries (coneHenries, s.peakOhms * scale / (omega * s.quality));
        section.setFarads (coneFarads, s.quality / (omega * s.peakOhms * scale));
    }

    /** For amps that can switch some of their tubes off. Heard from the next refresh() of the section, like connect(). */
    void setScreenOhms (double perSide)
    {
        for (const auto r : screenOhms)
            section.setOhms (r, perSide);
    }

    /** How far from the centre of the primary the screens hang. 0: at a supply of their own. 1: at the anodes, which makes triodes.
        For all but 0, process() wants the supply of the anodes for the screens as well. Heard from the next refresh(). */
    void setTap (double share)
    {
        static_assert (tapped);
        section.setFollow (follows[0], -share);
        section.setFollow (follows[1], share);
        for (const auto e : echoes)
            section.setEcho (e, share);
    }

    /** For amps with diodes that keep the anodes from going below ground. Call once. */
    void addDiodes()
    {
        std::get<0> (section.devices).diode = std::get<1> (section.devices).diode = Pair (0.1);
    }

    /** All voltages count from the cathodes: supply at the centre of the transformer, and for the screens. */
    void prepare (double rate, Pair upperGrids, Pair lowerGrids, Pair supply, Pair screens)
    {
        setGrids (upperGrids, lowerGrids);
        half = section.prepare (rate, feed (supply, screens))[0];
    }

    void reset()
    {
        section.reset();
        half = Pair (0.0);
    }

    forcedinline void process (Pair upperGrids, Pair lowerGrids, Pair supply, Pair screens)
    {
        setGrids (upperGrids, lowerGrids);
        section.deviceChanged();
        half = section.process (feed (supply, screens))[0];
    }

    /** Volts at the speaker, or what they would be if it had 16 ohms. So speakers with fewer ohms are just as loud. */
    Pair speakerVolts() const               { return half * Pair (voltsPerVolt); }

    /** Volts at the winding for that many ohms, for the feedback. */
    Pair windingVolts (double nominal) const { return half * Pair (1.0 / transformer.ratio (nominal)); }

    Pair anodeCurrent() const               { return section.portCurrent (0) + section.portCurrent (2); }
    Pair screenCurrent() const              { return section.portCurrent (1) + section.portCurrent (3); }

    using Section = MultiSection<7, tapped ? 3 : 2, 1, Tubes, Tubes>;
    Section section;

private:
    static forcedinline typename Section::Inputs feed (Pair supply, Pair screens)
    {
        if constexpr (tapped)
            return { supply, screens, screens };
        else
            return { supply, screens };
    }

    void setGrids (Pair upper, Pair lower)
    {
        std::get<0> (section.devices).grid = upper;
        std::get<1> (section.devices).grid = lower;
    }

    OutputTransformer transformer {};
    double voltsPerVolt = 1.0;
    std::array<int, 2> screenOhms {}, follows {}, echoes {};
    Pair half { 0.0 };
    int coilOhms = 0, lossOhms = 0, coneOhms = 0, coneFarads = 0, coilHenries = 0, lossHenries = 0, coneHenries = 0;
};

using OutputStage = PushPull<false>;
using TappedOutputStage = PushPull<true>;
using GroupedOutputStage = PushPull<false, PentodeGroups>;

/** The volts at the speaker that become 0 dBFS, for an amp of that many watts into 16 ohms. They peak at a sixteenth of
    it. With a cabinet, which lifts the high notes, a cranked amp is then about as loud as a pedal. */
constexpr double fullScaleFor (double watts)
{
    auto root = watts;
    for (int i = 0; i < 20; ++i)
        root = 0.5 * (root + 32.0 * watts / root);

    return 16.0 * root;
}

/** The resistor and capacitor under the cathodes of power tubes that find their own bias. Slow, so calculated on the side. */
struct CathodeBias
{
    CathodeBias (double resistance, double capacitance) : ohms (resistance), farads (capacitance) {}

    double ohms, farads;
    Pair volts { 0.0 }, resting { 0.0 };

    void prepare (double sampleRate)        { seconds = 1.0 / sampleRate; }
    void reset()                            { volts = resting; }
    /** Goes a third of the way to where it would rest with this current. */
    void settle (Pair amperes)              { volts = resting = volts + (amperes * Pair (ohms) - volts) * Pair (1.0 / 3.0); }
    forcedinline void process (Pair amperes) { volts = volts + (amperes - volts * Pair (1.0 / ohms)) * Pair (seconds / farads); }

private:
    double seconds = 0.0;
};

//==============================================================================
/** The feedback from the speaker to a phase inverter.

    The speaker's voltage is known one step late, and with strong feedback that alone makes an amp oscillate. So what a
    movement of the power tubes' grids does to it at once is predicted with an average gain, inside the equations of the
    phase inverter, and only the rest comes late.
*/
struct Feedback
{
    double gain;                            // volts of feedback for one volt between the grids of both sides

    /** Call while drawing the phase inverter. */
    void draw (Netlist& n, int input, int upperGrids, int lowerGrids) const
    {
        n.follow (input, upperGrids, gain);
        n.follow (input, lowerGrids, -gain);
    }

    /** What to give to that input in the next step. */
    Pair late (Pair volts, Pair upperGrids, Pair lowerGrids) const      { return volts - (upperGrids - lowerGrids) * Pair (gain); }
};

/** The same for amps with so much feedback, up to such high notes, that this is not enough.

    The capacitance of the output transformer makes the volts at its windings follow the sum of all currents so far, and forget
    them slowly. So the last movement of the winding goes on for a part, and the grids add a small one of their own.
*/
struct StrongFeedback : Feedback
{
    double memory;                          // how much of the last movement goes on

    struct State { Pair winding { 0.0 }, between { 0.0 }; };

    /** What to give to that input in the next step. */
    Pair late (State& last, Pair volts, Pair upperGrids, Pair lowerGrids) const
    {
        const auto next = volts + (volts - last.winding) * Pair (memory) - last.between * Pair (gain);
        last = { volts, upperGrids - lowerGrids };
        return next;
    }
};

/** The phase inverter of most amps, from its first grid to those of the power tubes: a long-tailed pair of triodes.

    An amp can add parts of its own between the nodes, which count as further states.
*/
template <size_t states, size_t inputs = 4>
class LongTail
{
public:
    struct Parts
    {
        double plate, plateB, cathode, tail, leakB;     // ohms. No cathode resistor: 0
        double foot, feedback;                          // ohms: from the tail to ground, and from there to the speaker. 0: none, or drawn by the amp
        double gridB;                                   // farads from the second grid to the foot. 0: that grid comes from outside
        double coupling, leak, stopper;                 // farads, ohms, and ohms again for all tubes of one side together
        double between;                                 // farads between the two sides, including what the power tubes have
        double bias;                                    // volts
        Feedback speaker {};
        double leakA = 0.0;                             // ohms from the first grid to the tail. 0: too large to matter there
        double master = 0.0, afterMaster = 0.0;         // ohms of each half of a volume knob in front of the power tubes, and the farads behind it. 0: none
        double inFarads = 0.0, inOhms = 0.0;            // between the first input and the first grid, for amps with more parts there. 0: the input is that grid
    };

    enum Output { upper, lower, cathode, plate, tail, otherPlate, firstGrid = tail };     // tail: that, or the first grid if that is a node
    using Section = MultiSection<states, inputs, 6, Triode, Triode, PentodeGrids, PentodeGrids>;
    using Inputs = typename Section::Inputs;

    LongTail (const TriodeType& triode, const PentodeType& power, double tubesPerSide)
        : section (Triode (triode), Triode (triode), PentodeGrids { &power, tubesPerSide }, PentodeGrids { &power, tubesPerSide }) {}

    /** Inputs: first grid, supply, feedback, cathodes of the power tubes, and maybe the second grid. If that one has its own
        capacitor, the fifth input is what its leak leads to, instead of the tail. */
    void draw (const Parts& p)
    {
        auto& n = section.net;
        const auto in = n.input();
        high = n.input();
        const auto feedback = n.input(), cathodes = n.input(), grid = p.inOhms > 0.0 ? n.node() : in, bias = n.supply (p.bias), common = n.node();
        plateA = n.node();
        plateB = n.node();
        const auto tailNode = p.cathode > 0.0 ? n.node() : common;
        foot = p.foot > 0.0 ? n.node() : n.ground;
        const auto gridB = p.gridB > 0.0 ? n.node() : n.input();

        gridA = grid;
        if (p.inOhms > 0.0)
        {
            const auto behind = n.node();
            n.capacitor (in, behind, p.inFarads);
            n.resistor (behind, grid, p.inOhms);
        }
        n.resistor (high, plateA, p.plate);
        n.resistor (high, plateB, p.plateB);
        if (p.cathode > 0.0)
            n.resistor (common, tailNode, p.cathode);
        n.resistor (tailNode, foot, p.tail);
        if (p.leakA > 0.0)
            n.resistor (grid, tailNode, p.leakA);

        if (p.gridB > 0.0)
        {
            n.resistor (inputs > 4 ? n.input() : tailNode, gridB, p.leakB);
            n.capacitor (gridB, foot, p.gridB);
        }

        if (p.foot > 0.0)
        {
            n.resistor (foot, n.ground, p.foot);
            if (p.feedback > 0.0)
                n.resistor (feedback, foot, p.feedback);
        }

        winding = feedback;

        upperSide = n.node();
        lowerSide = n.node();
        const auto upperGrids = n.node(), lowerGrids = n.node();
        if (p.master > 0.0)
        {
            masterOhms = p.master;
            for (const auto up : { true, false })
            {
                const auto top = n.node(), wiper = n.node();
                n.capacitor (up ? plateA : plateB, top, p.coupling);
                master[up ? 0 : 1] = { n.resistor (top, wiper, 0.5 * p.master), n.resistor (wiper, n.ground, 0.5 * p.master) };
                n.capacitor (wiper, up ? upperSide : lowerSide, p.afterMaster);
            }
        }
        else
        {
            n.capacitor (plateA, upperSide, p.coupling);
            n.capacitor (plateB, lowerSide, p.coupling);
        }

        n.capacitor (upperSide, lowerSide, p.between);
        n.resistor (upperSide, bias, p.leak);
        n.resistor (lowerSide, bias, p.leak);
        stoppers = { n.resistor (upperSide, upperGrids, p.stopper), n.resistor (lowerSide, lowerGrids, p.stopper) };

        p.speaker.draw (n, feedback, upperGrids, lowerGrids);

        n.port (grid, common);
        n.port (plateA, common);
        n.port (gridB, common);
        n.port (plateB, common);
        n.port (upperGrids, cathodes, upperGrids, n.ground);
        n.port (lowerGrids, cathodes, lowerGrids, n.ground);
        n.output (upperGrids);
        n.output (lowerGrids);
        n.output (common);
        n.output (plateA);
        n.output (p.inOhms > 0.0 ? grid : tailNode);
        n.output (plateB);
        plateOhms = { p.plate, p.plateB };
        section.highVoltage = true;
    }

    /** The grids hang on the tail, and the tail follows them. Two tries show how closely, and so where they meet.
        Takes the voltage that the current of the first grid drops on the way there. */
    Pair findGrid (double rate, Inputs in, Pair drop)
    {
        const auto tailAt = [&] (Pair volts)
        {
            in[0] = volts;
            if constexpr (inputs > 4)
                in[4] = volts;
            return section.prepare (rate, in)[tail];
        };

        const auto one = Pair (1.0), here = tailAt (in[0]), grid = in[0], above = tailAt (grid + one);
        return grid + (here - drop - grid) / (one - (above - here));
    }

    Pair current() const                    { return section.portCurrent (1) + section.portCurrent (3); }

    /** The same through the resistors at the anodes, which also charge the capacitors behind them. For a small supply that makes a difference. */
    Pair current (const typename Section::Outputs& after, Pair supply) const
    {
        return (supply - after[plate]) * Pair (1.0 / plateOhms[0]) + (supply - after[otherPlate]) * Pair (1.0 / plateOhms[1]);
    }

    /** For all tubes of one side together. Heard from the next refresh() of the section. */
    void setStoppers (double ohms)
    {
        for (const auto r : stoppers)
            section.setOhms (r, ohms);
    }

    /** The volume knob, as a share of its resistance. Heard from the next refresh() of the section. */
    void setMaster (double share)
    {
        for (const auto& [above, below] : master)
        {
            section.setOhms (above, masterOhms * (1.0 - share));
            section.setOhms (below, masterOhms * share);
        }
    }

    Section section;
    int high = 0, gridA = 0, plateA = 0, plateB = 0, foot = 0, winding = 0, upperSide = 0, lowerSide = 0;      // nodes

private:
    std::array<int, 2> stoppers {};
    std::array<double, 2> plateOhms {};
    std::array<std::pair<int, int>, 2> master {};
    double masterOhms = 0.0;
};

//==============================================================================
/** A rectifier tube with two anodes, between the mains transformer and the first filter capacitor.

    A hundred times a second a short pulse of current fills that capacitor. How much flows on average depends on the voltage
    that is left there. That is worked out once, from the law of the tube: a current of (volts / drop) ^ 1.5 amperes.
*/
class Rectifier
{
public:
    /** volts: of each half of the winding, effective, before the amp draws any current. ohms: of that half, and what the primary
        adds. drop: volts across one half of the tube at one ampere. */
    Rectifier (double volts, double ohms, double drop)
        : peak (volts * juce::MathConstants<double>::sqrt2),
          curve (0.3 * peak, 1.02 * peak, [peak = peak, ohms, drop] (double capacitor) { return pulse (peak, ohms, drop, capacitor); }) {}

    /** The current into a capacitor at these volts. */
    forcedinline Pair amperes (Pair capacitor) const    { return max (curve (capacitor).value, Pair (0.0)); }

    /** Where the capacitor rests while the amp draws that much. */
    Pair volts (Pair amperes) const
    {
        auto v = Pair (0.3 * peak);
        for (int i = 0; i < 40; ++i)            // the curve gets flatter towards the peak, so this comes from below and never passes it
        {
            const auto here = curve (v);
            v = v + (here.value - amperes) / max (Pair (0.0) - here.slope, Pair (1.0e-9));
        }
        return v;
    }

private:
    /** The average over a quarter of a period of the mains, and its slope. */
    static std::pair<double, double> pulse (double peak, double ohms, double drop, double capacitor)
    {
        if (capacitor >= peak)
            return { 0.0, 0.0 };

        constexpr int steps = 200;
        const auto quarter = juce::MathConstants<double>::halfPi, start = std::asin (capacitor / peak), step = (quarter - start) / steps;
        auto sum = 0.0, slope = 0.0;

        for (int i = 0; i < steps; ++i)
        {
            // Volts left for resistance and tube: ohms * root^3 + drop * root^2.
            const auto left = peak * std::sin (start + (i + 0.5) * step) - capacitor;
            auto root = std::sqrt (left / drop);
            for (int n = 0; n < 12; ++n)
                root -= (ohms * root * root * root + drop * root * root - left) / (3.0 * ohms * root * root + 2.0 * drop * root);

            sum += root * root * root;
            slope -= 1.0 / (ohms + drop / (1.5 * root));
        }

        return { sum * step / quarter, slope * step / quarter };
    }

    double peak;
    TubeCurve curve;
};

/** The high voltage supply: rectifier, then filter capacitors one after the other. It sags when the amp plays loud,
    slowly enough to be calculated on the side. The hum of the mains is left out. */
template <size_t stages>
class Supply
{
public:
    /** What leads to a filter capacitor, from the one before it or from the one with that number. share: of its volts, where
        several capacitors stand on top of each other and this is a tap between them. */
    struct Filter { double ohms, henries, farads; int from = -1; double share = 1.0; };

    using Volts = std::array<Pair, stages>;

    /** idle: volts at the first capacitor with the currents of a silent amp. The first filter's ohms are those of mains transformer and rectifier. */
    Supply (std::array<Filter, stages> parts, double idleVolts) : filters (parts), idle (idleVolts)
    {
        for (size_t i = 1; i < stages; ++i)
            if (filters[i].from < 0)
                filters[i].from = (int) i - 1;
    }

    /** With a rectifier tube. The first filter needs no ohms then. */
    Supply (std::array<Filter, stages> parts, const Rectifier& tube) : Supply (parts, 0.0)     { rectifier = &tube; }

    /** For an amp that can rest in more than one way. Counts from the next settle(). */
    void setIdle (double idleVolts)         { idle = idleVolts; }

    /** For an amp with a choice of two. Heard at once. */
    void setRectifier (const Rectifier& tube)   { rectifier = &tube; }

    /** The voltages of a silent amp that draws these currents at the capacitors. */
    void settle (const Volts& draws)
    {
        amps = draws;
        for (size_t i = stages; i-- > 1;)
            amps[before (i)] = amps[before (i)] + amps[i] * Pair (filters[i].share);

        volts[0] = rectifier != nullptr ? rectifier->volts (amps[0]) : Pair (idle);
        for (size_t i = 1; i < stages; ++i)
            volts[i] = volts[before (i)] * Pair (filters[i].share) - amps[i] * Pair (filters[i].ohms);

        source = volts[0] + amps[0] * Pair (filters[0].ohms);
        restingVolts = volts;
        restingAmps = amps;
    }

    /** For an amp whose relays change a resistor. Heard at once. */
    void setOhms (size_t stage, double ohms)    { filters[stage].ohms = ohms; }

    void prepare (double sampleRate)        { seconds = 1.0 / sampleRate; }
    void reset()                            { volts = restingVolts; amps = restingAmps; }

    forcedinline void process (const Volts& draws)
    {
        for (size_t i = 0; i < stages; ++i)
        {
            const auto& f = filters[i];
            const auto across = (i == 0 ? source : volts[before (i)] * Pair (f.share)) - volts[i];
            amps[i] = f.henries > 0.0 ? amps[i] + (across - amps[i] * Pair (f.ohms)) * Pair (seconds / f.henries) : across * Pair (1.0 / f.ohms);
        }

        amps[0] = rectifier != nullptr ? rectifier->amperes (volts[0]) : max (amps[0], Pair (0.0));        // a rectifier only gives

        auto left = draws;
        for (size_t i = stages; i-- > 1;)
            left[before (i)] = left[before (i)] + amps[i] * Pair (filters[i].share);

        for (size_t i = 0; i < stages; ++i)
            volts[i] = volts[i] + (amps[i] - left[i]) * Pair (seconds / filters[i].farads);
    }

    Volts volts;

private:
    size_t before (size_t i) const          { return (size_t) filters[i].from; }

    std::array<Filter, stages> filters;
    const Rectifier* rectifier = nullptr;
    double idle, seconds = 0.0;
    Pair source { 0.0 };
    Volts amps, restingVolts, restingAmps;
};
}
