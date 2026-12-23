#pragma once

#include "Tube.h"

/** What tube power amps share: transformer, speaker and supply. */
namespace barulheira::dsp::circuit
{
/** A speaker cabinet as the amp feels it. The cone pushes back at its resonance, and the coil is an inductor. */
struct SpeakerLoad
{
    double nominal;                         // ohms, chooses the winding of the output transformer
    double coil;                            // resistance of the wire
    double inductance;                      // of the coil, henries
    double lossyInductance, lossOhms;       // the share of it that eddy currents in the magnet short out
    double resonance, peakOhms, quality;    // of the cone in its box: Hz, on top of the coil, and without the amp's damping
};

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
*/
class OutputStage
{
public:
    OutputStage (const PentodeType& type, double tubesPerSide) : section (Pentodes (type, tubesPerSide), Pentodes (type, tubesPerSide)) {}

    /** Call once. */
    void draw (const OutputTransformer& t, const SpeakerLoad& speaker, double screenOhmsPerSide)
    {
        transformer = t;
        auto& n = section.net;
        const auto supply = n.input(), screens = n.input();
        const auto primary = n.node(), mirror = n.copy (primary, -1.0);

        n.inductor (primary, n.ground, t.inductance / 4.0);
        n.capacitor (primary, n.ground, t.capacitance * 4.0);

        const auto wire = n.node(), terminal = n.node();
        n.resistor (primary, wire, (t.primaryOhms + t.secondaryOhms * t.primary / t.secondaryNominal) / 4.0);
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

        for (const auto up : { true, false })
        {
            n.port (supply, up ? primary : mirror, up ? n.ground : primary, up ? primary : n.ground);

            const auto screen = n.node();
            n.resistor (screens, screen, screenOhmsPerSide);
            n.port (screen, n.ground);
        }

        n.output (terminal);
    }

    /** Does not allocate. The change is heard from the next refresh() of the section. */
    void connect (const SpeakerLoad& s)
    {
        const auto scale = transformer.primary / 4.0 / s.nominal, omega = juce::MathConstants<double>::twoPi * s.resonance;
        voltsPerVolt = 1.0 / transformer.ratio (s.nominal);
        section.setOhms (coilOhms, s.coil * scale);
        section.setHenries (coilHenries, s.inductance * scale);
        section.setOhms (lossOhms, s.lossOhms * scale);
        section.setHenries (lossHenries, s.lossyInductance * scale);
        section.setOhms (coneOhms, s.peakOhms * scale);
        section.setHenries (coneHenries, s.peakOhms * scale / (omega * s.quality));
        section.setFarads (coneFarads, s.quality / (omega * s.peakOhms * scale));
    }

    /** Supply at the centre of the transformer, and for the screens. */
    void prepare (double rate, Pair upperGrids, Pair lowerGrids, Pair supply, Pair screens)
    {
        setGrids (upperGrids, lowerGrids);
        half = section.prepare (rate, { supply, screens })[0];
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
        half = section.process ({ supply, screens })[0];
    }

    /** Volts at the speaker. */
    Pair speakerVolts() const               { return half * Pair (voltsPerVolt); }

    /** Volts at the winding for that many ohms, for the feedback. */
    Pair windingVolts (double nominal) const { return half * Pair (1.0 / transformer.ratio (nominal)); }

    Pair anodeCurrent() const               { return section.portCurrent (0) + section.portCurrent (2); }
    Pair screenCurrent() const              { return section.portCurrent (1) + section.portCurrent (3); }

    MultiSection<7, 2, 1, Pentodes, Pentodes> section;

private:
    void setGrids (Pair upper, Pair lower)
    {
        std::get<0> (section.devices).grid = upper;
        std::get<1> (section.devices).grid = lower;
    }

    OutputTransformer transformer {};
    double voltsPerVolt = 1.0;
    Pair half { 0.0 };
    int coilOhms = 0, lossOhms = 0, coneOhms = 0, coneFarads = 0, coilHenries = 0, lossHenries = 0, coneHenries = 0;
};

//==============================================================================
/** The high voltage supply: rectifier, then filter capacitors one after the other. It sags when the amp plays loud,
    slowly enough to be calculated on the side. The hum of the mains is left out. */
template <size_t stages>
class Supply
{
public:
    /** What leads to a filter capacitor. */
    struct Filter { double ohms, henries, farads; };

    using Volts = std::array<Pair, stages>;

    /** idle: volts at the first capacitor with the currents of a silent amp. The first filter's ohms are those of mains transformer and rectifier. */
    Supply (std::array<Filter, stages> parts, double idleVolts) : filters (parts), idle (idleVolts) {}

    /** The voltages of a silent amp that draws these currents at the capacitors. */
    void settle (const Volts& draws)
    {
        amps.fill (Pair (0.0));
        for (size_t i = stages; i-- > 0;)
            amps[i] = draws[i] + (i + 1 < stages ? amps[i + 1] : Pair (0.0));

        volts[0] = Pair (idle);
        for (size_t i = 1; i < stages; ++i)
            volts[i] = volts[i - 1] - amps[i] * Pair (filters[i].ohms);

        source = volts[0] + amps[0] * Pair (filters[0].ohms);
        restingVolts = volts;
        restingAmps = amps;
    }

    void prepare (double sampleRate)        { seconds = 1.0 / sampleRate; }
    void reset()                            { volts = restingVolts; amps = restingAmps; }

    forcedinline void process (const Volts& draws)
    {
        for (size_t i = 0; i < stages; ++i)
        {
            const auto& f = filters[i];
            const auto across = (i == 0 ? source : volts[i - 1]) - volts[i];
            amps[i] = f.henries > 0.0 ? amps[i] + (across - amps[i] * Pair (f.ohms)) * Pair (seconds / f.henries) : across * Pair (1.0 / f.ohms);
        }

        amps[0] = max (amps[0], Pair (0.0));        // a rectifier only gives

        for (size_t i = 0; i < stages; ++i)
            volts[i] = volts[i] + (amps[i] - draws[i] - (i + 1 < stages ? amps[i + 1] : Pair (0.0))) * Pair (seconds / filters[i].farads);
    }

    Volts volts;

private:
    std::array<Filter, stages> filters;
    double idle, seconds = 0.0;
    Pair source { 0.0 };
    Volts amps, restingVolts, restingAmps;
};
}
