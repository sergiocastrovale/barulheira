#pragma once

#include "core/dsp/Springs.h"
#include "core/dsp/PowerAmp.h"

#include <optional>

namespace barulheira::dsp
{
/** The reverb in all of Fender's amps of that time. Only the tube behind the springs differs: what follows it, and its cathode. */
inline SpringReverb::Parts fenderReverb (double out, double cathode, double bypass)
{
    return { &circuit::TriodeType::twoEcc81(), 0.0, 500.0e-12, 1.0e6, 2.2e3, 0.0, 100.0e3, cathode, bypass, out, 0.0, 100.0e3, false, 470.0e3 };
}

/** Resistor and capacitor under the cathodes of two tubes, one in each channel. So each tube amplifies what the other one does
    there. Here each has half of them, and a small resistor joins the halves: up to 6 kHz they act as one, and above that the
    capacitors leave nothing. */
struct SharedCathode
{
    static constexpr double ohms = 1.64e3, farads = 12.5e-6, link = 8.0;

    void draw (circuit::Netlist& n, int cathode, int other)
    {
        n.resistor (cathode, n.ground, ohms);
        n.capacitor (cathode, n.ground, farads);
        joint = n.resistor (cathode, other, link);
    }

    using Pair = circuit::Pair;

    /** Finds the voltage at rest, where nothing flows between the halves: first without the other one, then with it at the same voltage.
        inputs: of the section. The last one is the other half. cathode: which output is this one. */
    template <typename Section>
    auto settle (Section& section, double sampleRate, typename Section::Inputs inputs, size_t cathode)
    {
        section.setOhms (joint, 1.0e9);
        inputs.back() = section.prepare (sampleRate, inputs)[cathode];
        section.setOhms (joint, link);
        const auto found = section.prepare (sampleRate, inputs);
        volts = resting = found[cathode];
        return found;
    }

    /** At rest both halves have the same voltage, but for rounding. So only the movement of the other one is passed on. */
    Pair with (const SharedCathode& other) const    { return resting + other.volts - other.resting; }
    void reset()                                    { volts = resting; }

    Pair volts { 1.5 }, resting { 1.5 };

private:
    int joint = 0;
};

/** One channel of Fender's amps from 1963 to 1967 up to the grid of its second tube: input - tube - tone controls - Volume. */
class FenderChannel
{
public:
    struct Parts
    {
        double middle;                              // ohms of the resistor below Bass. 0: it is a knob
        double bassFarads, middleFarads;
        double brightFarads;                        // around the Volume knob, for the Bright switch or always there. 0: none
    };

    struct Knobs { double volume, treble, middle, bass; bool bright; };

    explicit FenderChannel (const Parts&);

    void change (const Knobs&);
    void refresh()                                  { section.refresh(); }
    void reset();
    void setTolerance (double volts)                { section.tolerance = 0.25 * volts; }

    using Pair = circuit::Pair;

    /** Goes one step closer to the resting voltages. Returns the grid of the second tube. */
    Pair settle (double sampleRate, Pair supply)    { return grid = section.prepare (sampleRate, { Pair (0.0), supply, next (now.cathode), nextPlate (now.plate) })[0]; }
    /** What the second tube did with that grid. */
    void follow (Pair cathode, Pair plate)          { now = { cathode, plate }; }
    /** Call once after settling. */
    void finish()                                   { resting = now; restingGrid = grid; }

    forcedinline Pair process (Pair in, Pair supply)
    {
        return grid = section.process ({ in, supply, next (now.cathode), nextPlate (now.plate) })[0];
    }

    Pair current() const                            { return section.portCurrent (1); }

    circuit::MultiSection<7, 4, 1, circuit::Triode, circuit::TriodeGrid> section;

private:
    static constexpr circuit::NextGrid secondTube { 0.0, 50.0 };
    Pair next (Pair cathode) const                  { return secondTube.cathode (grid, cathode); }
    Pair nextPlate (Pair plate) const               { return secondTube.plate (grid, plate); }

    Parts parts;
    int trebleTop = 0, trebleBottom = 0, bass = 0, middle = 0, volumeTop = 0, volumeBottom = 0, bright = 0;

    struct Memory { Pair cathode { 1.5 }, plate { 240.0 }; };
    Memory now, resting;                            // of the second tube
    Pair grid { 0.0 }, restingGrid { 0.0 };
};

/** The Vibrato channel of Fender's amps from 1963 to 1967, up to the grid of the tube where the reverb comes in:
    input - tube - tone controls - Volume - tube - and a resistor so large that the springs can keep up. */
class FenderPreamp
{
public:
    struct Parts
    {
        FenderChannel::Parts channel;
        bool shared;                                // whether the second tube shares its cathode resistor with the Normal channel
        double mixLeak;                             // ohms from the grid of the third tube to ground. 0: none
        double mix;                                 // ohms in front of that grid
        SpringReverb::Parts reverb;
    };

    struct Knobs { double volume, treble, middle, bass, reverb; bool bright; };

    FenderPreamp (const Parts&, const circuit::NextGrid& mixTube);

    void change (const Knobs&);
    void refresh();
    void reset (const Knobs&);
    void setTolerance (double volts)                { channel.setTolerance (volts); second.tolerance = volts; }

    using Pair = circuit::Pair;

    /** Voltages of the third tube as NextGrid makes them, and of the supplies. */
    struct Surroundings { Pair mixCathode, mixPlate, supply, reverbSupply; };

    /** Goes one step closer to the resting voltages. Returns the grid of the third tube. */
    Pair settle (double sampleRate, const Surroundings&);
    /** Call once after settling. */
    void finish (double sampleRate, const Knobs&, const Surroundings&);

    /** normal: cathode of the second tube of the Normal channel. mixSwing: what the third tube moves the cathode of the one behind
        the springs by. Both only where they are shared. */
    Pair process (Pair in, const Surroundings&, const SharedCathode& normal = {}, Pair mixSwing = Pair (0.0));

    const SharedCathode& getCathode() const         { return shared; }

    /** From the supply, without and with what drives the springs. */
    Pair current() const                            { return channel.current() + second.portCurrent (1) + reverb.recoveryCurrent(); }
    Pair reverbCurrent() const                      { return reverb.driverCurrent(); }

    template <typename Function>
    void forAll (Function&& f)                      { f (channel.section); f (second); reverb.forAll (f); }

private:
    enum { mixGrid, cathode, plate, send };

    FenderChannel channel;
    circuit::MultiSection<5, 6, 4, circuit::Triode, circuit::TriodeGrid> second;
    SpringReverb reverb;
    Pair restingSend { 0.0 };                       // what goes to the springs, at rest
    const bool isShared;
    SharedCathode shared;
    Pair wet { 0.0 };                               // what comes back from them
};

/** The Normal channel of these amps. It has no reverb and one tube less. Without Parts nobody plays through it, but its second
    tube still hears the Vibrato channel at the cathode that they share. */
class FenderNormalChannel
{
public:
    using Pair = circuit::Pair;

    explicit FenderNormalChannel (const std::optional<FenderChannel::Parts>&);

    void change (const FenderChannel::Knobs& k)     { if (channel) channel->change (k); }
    void refresh()                                  { if (channel) channel->refresh(); }
    void reset();
    void setTolerance (double volts);
    void settle (double sampleRate, Pair supply);
    void finish()                                   { if (channel) channel->finish(); }

    /** meeting: volts where both channels meet, from the last step. vibrato: cathode of the second tube there.
        Returns the volts in front of mixOhms. */
    Pair process (Pair in, Pair supply, Pair meeting, const SharedCathode& vibrato);

    const SharedCathode& getCathode() const         { return shared; }

    Pair current() const                            { return (channel ? channel->current() : second.portCurrent (1)) + second.portCurrent (1); }

    template <typename Function>
    void forAll (Function&& f)                      { if (channel) f (channel->section); f (second); }

    static constexpr double mixOhms = 220.0e3;

private:
    enum { after, cathode, plate };

    std::optional<FenderChannel> channel;
    circuit::MultiSection<2, 4, 3, circuit::Triode> second;
    SharedCathode shared;
};
}
