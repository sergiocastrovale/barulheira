#pragma once

#include "Junction.h"
#include "Pattern.h"

#include <tuple>
#include <utility>

/** Nonlinear parts, and the solver that runs a Netlist with them.

    Everything works on a Pair: two independent signals at once, usually left and right.
    That makes stereo as cheap as mono.
*/
namespace barulheira::dsp::circuit
{
/** For small functions inside of functions. Microsoft's compiler makes real calls of them, with everything passed through
    memory, and the circuits then take nearly twice as long. */
#if JUCE_MSVC
 #define BARULHEIRA_INLINE_LAMBDA [[msvc::forceinline]]
 #define BARULHEIRA_OWN_FUNCTION __declspec (noinline)
#else
 #define BARULHEIRA_INLINE_LAMBDA __attribute__ ((always_inline))
 #define BARULHEIRA_OWN_FUNCTION
#endif

/** Calls body (0), body (1) and so on, with numbers that are known when compiling. Microsoft's compiler keeps short loops as loops. */
template <size_t count, typename Body>
forcedinline void unroll (Body&& body)
{
    [&]<size_t... i> (std::index_sequence<i...>) BARULHEIRA_INLINE_LAMBDA
    {
        (body (std::integral_constant<size_t, i>()), ...);
    } (std::make_index_sequence<count>());
}

/** The number that unroll() has passed on, for places where the compiler has to know it. */
template <typename Index>
constexpr size_t numberOf = std::remove_cvref_t<Index>::value;

/** What a nonlinear part does at the present voltages: current, and how it changes with voltage. */
template <size_t P>
struct Slopes
{
    std::array<Pair, P> current;
    std::array<std::array<Pair, P>, P> slope;       // [current][voltage]
};

/** JunctionLimit for a Pair. */
inline Pair limitJunction (const JunctionLimit& limit, Pair next, Pair last)
{
    if (max (next - Pair (limit.critical), Pair (0.0)).largest() <= 0.0)
        return next;

    std::array<double, 2> n, l;
    next.store (n.data());
    last.store (l.data());
    n = { limit (n[0], l[0]), limit (n[1], l[1]) };
    return Pair::load (n.data());
}

/** exp() that cannot overflow. */
inline Pair junctionExp (Pair x)                    { return fastExp (min (max (x, Pair (-60.0)), Pair (80.0))); }
inline Pair tanh (Pair x)                           { return Pair (1.0) - Pair (2.0) / (junctionExp (x * Pair (2.0)) + Pair (1.0)); }

//==============================================================================
/** Diodes that conduct in both directions, each side with any number of equal ones in series. */
struct DiodePair
{
    static constexpr size_t ports = 1;

    struct Type { double is, n; };
    static constexpr Type silicon { 2.52e-9, 1.752 };       // 1N914, 1N4148, BAV99, 1SS133
    static constexpr Type redLed { 3.4e-19, 1.9 };          // 1.64 V at 0.1 mA, 1.90 V at 20 mA
    static constexpr Type germanium { 0.3e-6, 1.5 };        // 0.23 V at 0.1 mA, 0.31 V at 1 mA

    DiodePair (Type type, int forwardCount, int backwardCount) : fitted (type.is), forward (type.n * forwardCount, type.is), backward (type.n * backwardCount, type.is) {}

    /** The resting state is "no diodes". */
    static DiodePair none()                         { auto d = DiodePair (silicon, 1, 1); d.fitted = 0.0; return d; }

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto a = junctionExp (v[0] * Pair (1.0 / forward.vt)) * Pair (fitted), b = junctionExp (v[0] * Pair (-1.0 / backward.vt)) * Pair (fitted);
        s.current[0] = a - b;
        s.slope[0][0] = a * Pair (1.0 / forward.vt) + b * Pair (1.0 / backward.vt) + Pair (1.0e-12);
    }

    void limit (Pair* next, const Pair* last) const
    {
        if (fitted > 0.0)
        {
            next[0] = limitJunction (forward, next[0], last[0]);
            next[0] = Pair (0.0) - limitJunction (backward, Pair (0.0) - next[0], Pair (0.0) - last[0]);
        }
    }

    double fitted;
    JunctionLimit forward, backward;
};

/** A single diode, from the first node of its port to the second. */
struct Diode
{
    static constexpr size_t ports = 1;

    Diode (DiodePair::Type type) : junction (type.n, type.is), is (type.is) {}

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto a = junctionExp (v[0] * Pair (1.0 / junction.vt)) * Pair (is);
        s.current[0] = a - Pair (is);
        s.slope[0][0] = a * Pair (1.0 / junction.vt) + Pair (1.0e-12);
    }

    void limit (Pair* next, const Pair* last) const     { next[0] = limitJunction (junction, next[0], last[0]); }

    JunctionLimit junction;
    double is;
};

/** A resistor that may differ between the two signals. */
struct Load
{
    static constexpr size_t ports = 1;

    void evaluate (const Pair* v, Slopes<1>& s) const   { s.current[0] = siemens * v[0]; s.slope[0][0] = siemens; }
    void limit (Pair*, const Pair*) const {}

    Pair siemens;
};

/** Keeps the output of an op amp inside its supply. Belongs to Netlist::opAmp().
    Up to the knee nothing happens. Beyond it a diode takes the excess, so the voltage only grows with its logarithm. */
struct OutputLimit
{
    static constexpr size_t ports = 1;

    /** The supply voltages, and how close to them the output can get before it bends. */
    OutputLimit (double negative, double positive, double room) : OutputLimit (Pair (negative), Pair (positive), room) {}
    /** The same for a supply that moves with the signal, and so may differ between the two channels. */
    OutputLimit (Pair negative, Pair positive, double room) : centre ((negative + positive) * Pair (0.5)), knee ((positive - negative) * Pair (0.5) - Pair (room)) {}

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        s.current[0] = s.slope[0][0] = Pair (0.0);
        const auto x = v[0] - centre, beyond = max (abs (x) - knee, Pair (0.0)) * Pair (1.0 / thermalVoltage);

        if (beyond.largest() <= 0.0)
            return;

        std::array<double, Pair::size> logarithm;
        beyond.store (logarithm.data());
        for (auto& l : logarithm)
            l = std::log1p (l);

        s.current[0] = withSign (beyond - Pair::load (logarithm.data()), Pair (0.0) - x) * Pair (thermalVoltage);
        s.slope[0][0] = Pair (1.0) / (beyond + Pair (1.0)) - Pair (1.0);
    }

    /** Beyond the knee the line is almost flat, so a step back may overshoot to the other side. It stops at the knee first,
        and on its way across at the other one, or it would never look at what lies between them. */
    void limit (Pair* next, const Pair* last) const
    {
        if ((abs (last[0] - centre) - knee).largest() < 0.0)
            return;

        std::array<double, Pair::size> n, l, low, high;
        next[0].store (n.data());
        last[0].store (l.data());
        (centre - knee).store (low.data());
        (centre + knee).store (high.data());

        for (size_t i = 0; i < Pair::size; ++i)
        {
            if (l[i] > high[i])         n[i] = std::max (n[i], high[i]);
            else if (l[i] < low[i])     n[i] = std::min (n[i], low[i]);
            else if (l[i] >= high[i])   n[i] = std::max (n[i], low[i]);
            else if (l[i] <= low[i])    n[i] = std::min (n[i], high[i]);
        }

        next[0] = Pair::load (n.data());
    }

    Pair centre, knee;
};

/** The input stage of an op amp that is too slow for the music. The port sees the voltage between the inputs, and
    its current charges the compensation capacitor. The current has a limit, so the output has a top speed. */
struct SlewLimit
{
    static constexpr size_t ports = 1;

    /** bandwidth in Hz, the speeds in volts per second, for a capacitor of that many farads. */
    SlewLimit (double bandwidth, double up, double down, double farads)
        : gain (juce::MathConstants<double>::twoPi * bandwidth * farads), rising (up * farads), falling (down * farads) {}

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto zero = Pair (0.0), one = Pair (1.0);
        const auto side = [&] (Pair volts, double most, Pair& slope)
        {
            const auto bend = Pair (2.0) / (junctionExp (volts * Pair (2.0 * gain / most)) + one);      // 1 - tanh
            slope = Pair (gain) * bend * (Pair (2.0) - bend);
            return Pair (most) * (one - bend);
        };

        // At zero volts both halves have the same slope, so the curve has no corner.
        Pair up, down;
        const auto a = side (max (v[0], zero), rising, up), b = side (max (zero - v[0], zero), falling, down);
        s.current[0] = a - b;
        s.slope[0][0] = up + down - Pair (gain);
    }

    /** At full speed the line is flat, so a step back may land at full speed the other way, and so on for ever. It stops at zero first. */
    void limit (Pair* next, const Pair* last) const
    {
        std::array<double, Pair::size> n, l;
        next[0].store (n.data());
        last[0].store (l.data());

        for (size_t i = 0; i < Pair::size; ++i)
            if (n[i] * l[i] < 0.0)
                n[i] = 0.0;

        next[0] = Pair::load (n.data());
    }

    double gain, rising, falling;
};

/** Diodes that hold a node between two voltages. Port: that node to ground. */
struct Rails
{
    static constexpr size_t ports = 1;
    static constexpr double saturation = 8.0e-16;

    Rails (double low, double high) : bottom (low), top (high), junction (1.0, saturation) {}

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto perVolt = Pair (1.0 / thermalVoltage);
        const auto a = junctionExp ((v[0] - Pair (top)) * perVolt) * Pair (saturation), b = junctionExp ((Pair (bottom) - v[0]) * perVolt) * Pair (saturation);
        s.current[0] = a - b;
        s.slope[0][0] = (a + b) * perVolt + Pair (1.0e-12);
    }

    void limit (Pair* next, const Pair* last) const
    {
        next[0] = limitJunction (junction, next[0] - Pair (top), last[0] - Pair (top)) + Pair (top);
        next[0] = Pair (bottom) - limitJunction (junction, Pair (bottom) - next[0], Pair (bottom) - last[0]);
    }

    double bottom, top;
    JunctionLimit junction;
};

/** Two Zener diodes back to back, which only conduct beyond that many volts. Port: across both. */
struct Zeners
{
    static constexpr size_t ports = 1;
    static constexpr double siemens = 0.02;

    explicit Zeners (double limit) : volts (limit) {}

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto zero = Pair (0.0), above = v[0] - Pair (volts), below = v[0] + Pair (volts);
        s.current[0] = (max (above, zero) + min (below, zero)) * Pair (siemens);
        s.slope[0][0] = max (withSign (Pair (siemens), above), zero) + max (withSign (Pair (siemens), zero - below), zero);
    }

    void limit (Pair*, const Pair*) const {}

    double volts;
};

/** N-channel junction FET that always has enough voltage across it. Port: gate - source, drain current. */
struct Jfet
{
    static constexpr size_t ports = 1;

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        const auto open = max (v[0] - Pair (threshold), Pair (0.0));
        s.current[0] = Pair (beta) * open * open;
        s.slope[0][0] = Pair (2.0 * beta) * open;
    }

    void limit (Pair*, const Pair*) const {}

    double beta, threshold;     // A/V^2, V
};

/** The channel of a field effect transistor: up to the pinch-off like a resistor, beyond it almost a constant current. For drains above the source. */
struct FetChannel
{
    double beta, perVolt;                               // A/V^2, rise of the current with the voltage across it

    struct Result { Pair current, perGate, perDrain; };

    /** gate: volts above the threshold. */
    Result at (Pair gate, Pair drain) const
    {
        const auto open = max (gate, Pair (0.0)), used = min (drain, open), longer = Pair (1.0) + Pair (perVolt) * drain;
        const auto flat = Pair (beta) * used * (open + open - used);
        return { flat * longer, Pair (2.0 * beta) * used * longer, Pair (2.0 * beta) * (open - used) * longer + flat * Pair (perVolt) + Pair (1.0e-9) };
    }
};

/** N-channel junction FET at any voltage. Ports: gate - source, with the current of a gate that is too positive, and drain - source. */
struct WholeJfet
{
    static constexpr size_t ports = 2;
    static constexpr double saturation = 1.0e-14;

    WholeJfet (double beta, double thresholdVolts, double perVolt) : channel { beta, perVolt }, threshold (thresholdVolts), junction (1.0, saturation) {}

    void evaluate (const Pair* v, Slopes<2>& s) const
    {
        const auto gate = junctionExp (v[0] * Pair (1.0 / thermalVoltage)) * Pair (saturation);
        s.current[0] = gate - Pair (saturation);
        s.slope[0][0] = gate * Pair (1.0 / thermalVoltage) + Pair (1.0e-12);
        s.slope[0][1] = Pair (0.0);

        // Drain and source look the same. When the drain is the lower one, it takes the part of the source.
        const auto zero = Pair (0.0), upsideDown = zero - v[1];
        const auto c = channel.at (v[0] - Pair (threshold) + max (upsideDown, zero), abs (v[1]));
        s.current[1] = withSign (c.current, v[1]);
        s.slope[1][0] = withSign (c.perGate, v[1]);
        s.slope[1][1] = c.perDrain + max (withSign (c.perGate, upsideDown), zero);
    }

    void limit (Pair* next, const Pair* last) const     { next[0] = limitJunction (junction, next[0], last[0]); }

    FetChannel channel;
    double threshold;
    JunctionLimit junction;
};

/** An inverter of a CMOS logic chip, used as an amplifier: one transistor pulls the output up, one pulls it down,
    and both are always partly on. Ports: input - ground, without a current, and output - ground. */
struct CmosInverter
{
    static constexpr size_t ports = 2;

    void evaluate (const Pair* v, Slopes<2>& s) const
    {
        const FetChannel channel { beta, perVolt };
        const auto down = channel.at (v[0] - Pair (threshold), v[1]), up = channel.at (Pair (supply) - v[0] - Pair (threshold), Pair (supply) - v[1]);
        s.current[0] = Pair (0.0);
        s.current[1] = down.current - up.current;
        s.slope[0][0] = s.slope[0][1] = Pair (0.0);
        s.slope[1][0] = down.perGate + up.perGate;
        s.slope[1][1] = down.perDrain + up.perDrain;
    }

    /** The gain of several in a row would throw the solver far beyond the supply. */
    void limit (Pair* next, const Pair*) const          { next[1] = max (min (next[1], Pair (supply + 0.5)), Pair (-0.5)); }

    double supply, beta, threshold, perVolt;            // V, A/V^2, V, rise of the current with the voltage across a transistor
};

/** Bipolar transistor. Two ports, for a PNP: emitter to base, with the base current, and collector to base, with
    the current from emitter to collector. For an NPN everything points the other way. */
struct Bjt
{
    static constexpr size_t ports = 2;

    Bjt (double saturation, double gain, double reverseGain, double earlyVolts)
        : is (saturation), betaF (gain), betaR (reverseGain), early (earlyVolts), junction (1.0, saturation) {}

    void evaluate (const Pair* v, Slopes<2>& s) const
    {
        const auto scale = Pair (1.0 / thermalVoltage), one = Pair (1.0);
        const auto f = junctionExp (v[0] * scale) * Pair (is), r = junctionExp (v[1] * scale) * Pair (is);
        const auto lift = one - v[1] * Pair (1.0 / early), forward = f - r;
        s.current[0] = (f - Pair (is)) * Pair (1.0 / betaF) + (r - Pair (is)) * Pair (1.0 / betaR);
        s.current[1] = forward * lift - (r - Pair (is)) * Pair (1.0 / betaR);
        s.slope[0][0] = f * scale * Pair (1.0 / betaF);
        s.slope[0][1] = r * scale * Pair (1.0 / betaR);
        s.slope[1][0] = f * scale * lift;
        s.slope[1][1] = Pair (0.0) - r * scale * lift - forward * Pair (1.0 / early) - s.slope[0][1];
    }

    void limit (Pair* next, const Pair* last) const
    {
        next[0] = limitJunction (junction, next[0], last[0]);
        next[1] = limitJunction (junction, next[1], last[1]);
    }

    double is, betaF, betaR, early;
    JunctionLimit junction;
};

/** The charge that a junction holds, for transistors so slow that it can be heard. Port: the voltage across the junction,
    from p to n, and as current the charge, a million times. A coil turns that into the current that brings the charge. */
struct JunctionCharge
{
    static constexpr size_t ports = 1;
    static constexpr double perCoulomb = 1.0e6;

    /** farads at zero volts, and the voltage that is built into the junction. transit: seconds that the current of the
        open junction stays inside. saturation: of that current. */
    JunctionCharge (double farads, double builtIn, double transit, double saturation)
        : c0 (farads * perCoulomb), volts (builtIn), stored (transit * saturation * perCoulomb), junction (1.0, saturation) {}

    void evaluate (const Pair* v, Slopes<1>& s) const
    {
        // An abrupt junction. Its formula ends at the built-in voltage, so from half of that on it goes straight, as in SPICE.
        const auto knee = 0.5 * volts, atKnee = std::sqrt (2.0) * c0;
        const auto below = min (v[0], Pair (knee)), above = max (v[0] - Pair (knee), Pair (0.0));
        const auto root = sqrt (Pair (1.0) - below * Pair (1.0 / volts));
        const auto open = junctionExp (v[0] * Pair (1.0 / thermalVoltage)) * Pair (stored);
        s.current[0] = (Pair (1.0) - root) * Pair (2.0 * volts * c0) + above * (Pair (atKnee) + above * Pair (0.5 * atKnee / volts)) + open - Pair (stored);
        s.slope[0][0] = Pair (c0) / root + above * Pair (atKnee / volts) + open * Pair (1.0 / thermalVoltage);
    }

    void limit (Pair* next, const Pair* last) const     { next[0] = limitJunction (junction, next[0], last[0]); }

    double c0, volts, stored;
    JunctionLimit junction;
};

//==============================================================================
/** A part of a pedal that is solved in one go, between points where nothing flows back.

    S capacitors and amplifiers, I signals that enter and O that leave. The devices belong to the
    ports of the netlist, in the same order.
*/
template <size_t S, size_t I, size_t O, typename... Devices>
class MultiSection
{
public:
    using Inputs = std::array<Pair, I>;
    using Outputs = std::array<Pair, O>;

    using Used = PatternOf<S, I, O, Devices::ports...>;

    static constexpr size_t P = Used::P;
    static constexpr size_t maxDevicePorts = 2;
    static constexpr int maxIterations = 40;
    static constexpr double delay = 0.0;            // in steps
    double tolerance = 5.0e-4;                      // volts of movement in the last iteration; the error left after it is far smaller

    explicit MultiSection (Devices... d) : devices (d...) {}

    Netlist net;
    std::tuple<Devices...> devices;
    bool highVoltage = false;                       // for tubes: finds the resting voltages more exactly
    int worstIterations = 0;                        // for tests
    juce::int64 evaluations = 0;

    /** Finds the voltages of a pedal that has been powered for a while. Slow.
        Takes the resting voltages of the inputs and returns those of the outputs. */
    Outputs prepare (double sampleRate, const Inputs& restingInputs)
    {
        jassert (net.numStates() == S && net.numPorts() == P && net.numInputs() == I && net.numOutputs() == O);
        rate = sampleRate;
        x.fill (Pair (0.0));
        at.fill (Pair (0.0));

        // Switch the supply on and wait, with steps from a microsecond to minutes.
        auto step = 1.0e-6;

        const auto wait = [&] (double last)
        {
            for (size_t i = 0; i < net.numCapacitors(); ++i)
                x[i] = x[i] * Pair (last / step);

            load (equations, 1.0 / step, Netlist::backward);
            process (restingInputs);
            process (restingInputs);

            // Look at the devices exactly where they are now, not just within the tolerance.
            if constexpr (P > 0)
            {
                at = voltages;
                linearise (equations);
            }
        };

        for (auto last = step; step < 100.0; last = step, step *= 1.3)
            wait (last);

        step /= 1.3;

        // In such long steps a few picofarads get lost behind the resistors. At hundreds of volts that can be heard.
        if (highVoltage)
            for (auto last = step; step > 1.0e-5; last = step)
                step *= 0.25, wait (last);

        for (size_t i = 0; i < net.numCapacitors(); ++i)
            x[i] = x[i] * Pair (2.0 * rate * step);

        restingStates = x;
        restingPorts = at;
        reset();
        const auto restingOutputs = process (restingInputs);
        reset();
        worstIterations = 0;
        return restingOutputs;
    }

    /** Back to the resting point. */
    void reset()
    {
        x = restingStates;
        at = voltages = restingPorts;
        changed = true;
        refresh();
    }

    /** Takes this moment for the resting point, for circuits that never come to rest. */
    void settle()
    {
        restingStates = x;
        restingPorts = at;
    }

    /** Changes to the parts. They count from the next refresh(). */
    void setOhms (int resistor, double ohms)        { changed |= net.setOhms (resistor, ohms); }

    /** The capacitor keeps its voltage. */
    void setFarads (int capacitor, double farads)
    {
        if (const auto before = std::exchange (net.farads (capacitor), farads); ! juce::exactlyEqual (before, farads))
        {
            const auto more = Pair (farads / before);
            x[(size_t) capacitor] = x[(size_t) capacitor] * more;
            restingStates[(size_t) capacitor] = restingStates[(size_t) capacitor] * more;
            changed = true;
        }
    }

    void setHenries (int inductor, double henries)  { changed |= ! juce::exactlyEqual (std::exchange (net.henries (inductor), henries), henries); }
    void setFollow (int follow, double factor)      { changed |= ! juce::exactlyEqual (std::exchange (net.following (follow), factor), factor); }
    void setEcho (int echo, double share)           { changed |= ! juce::exactlyEqual (std::exchange (net.echoing (echo), share), share); }

    /** The solver starts from where the old device was. There the new one may take more current than the solver finds back from. */
    template <size_t index, typename Device>
    void setDevice (const Device& device)
    {
        const std::array<Pair, Device::ports> resting {};
        device.limit (at.data() + firstPort (index), resting.data());
        std::get<index> (devices) = device;
        changed = true;
    }

    /** Recalculates the matrices if a part has changed. */
    void refresh()
    {
        if (std::exchange (changed, false))
            load (equations, rate, Netlist::trapezoidal);
    }

    BARULHEIRA_OWN_FUNCTION Outputs process (const Inputs& in)      { return step (equations, in); }

    /** The current through a port at the end of the last step. */
    forcedinline Pair portCurrent (size_t port) const
    {
        auto total = lines.base[port];

        forEachDevice ([&] (const auto&, auto first, auto ports) BARULHEIRA_INLINE_LAMBDA
        {
            if (port >= first && port < first + ports)
                for (size_t c = 0; c < ports; ++c)
                    total = total + lines.slope[port][c] * voltages[first + c];
        });

        return total;
    }

    /** Looks at the devices again. Call when one has changed while the netlist has not. */
    BARULHEIRA_OWN_FUNCTION void deviceChanged()    { linearise (equations); }

protected:
    /** What a step of a certain length makes of the memory, the ports and the inputs. */
    struct Equations
    {
        std::array<std::array<Pair, S>, S> stateStates;
        std::array<std::array<Pair, P>, S> statePorts;
        std::array<Inputs, S> stateInputs;
        std::array<Pair, S> stateConstant;
        std::array<std::array<Pair, S>, P> portStates;
        std::array<std::array<Pair, P>, P> portPorts;
        std::array<Inputs, P> portInputs;
        std::array<Pair, P> portConstant;
        std::array<std::array<Pair, S>, O> outStates;
        std::array<std::array<Pair, P>, O> outPorts;
        std::array<Inputs, O> outInputs;
        Outputs outConstant;
    };

    forcedinline Outputs step (const Equations& e, const Inputs& in)
    {
        std::array<Pair, P> current;

        if constexpr (P > 0)
        {
            std::array<Pair, P> unloaded;               // what the ports would see if no current flowed

            unroll<P> ([&] (auto p) BARULHEIRA_INLINE_LAMBDA { unloaded[p] = known<S + numberOf<decltype (p)>> (e.portStates[p], in, e.portInputs[p], e.portConstant[p]); });

            solve (e, unloaded);

            forEachDevice ([&] (const auto&, auto first, auto ports) BARULHEIRA_INLINE_LAMBDA { addCurrents<numberOf<decltype (first)>, numberOf<decltype (ports)>> (current); });
        }

        Outputs out;
        std::array<Pair, S> after;

        if constexpr (Used::worthwhile())
        {
            unroll<O> ([&] (auto o) BARULHEIRA_INLINE_LAMBDA
            {
                constexpr auto row = S + P + numberOf<decltype (o)>;
                out[o] = add<row, S> (known<row> (e.outStates[o], in, e.outInputs[o], e.outConstant[o]), e.outPorts[o], current);
            });

            unroll<S> ([&] (auto s) BARULHEIRA_INLINE_LAMBDA
            {
                constexpr auto row = numberOf<decltype (s)>;
                after[s] = add<row, S> (known<row> (e.stateStates[s], in, e.stateInputs[s], e.stateConstant[s]), e.statePorts[s], current);
            });
        }
        else
        {
            for (size_t o = 0; o < O; ++o)
                out[o] = sum (e.outStates[o], x) + sum (e.outInputs[o], in) + e.outConstant[o] + sum (e.outPorts[o], current);

            for (size_t s = 0; s < S; ++s)
                after[s] = sum (e.stateStates[s], x) + sum (e.stateInputs[s], in) + e.stateConstant[s] + sum (e.statePorts[s], current);
        }

        for (size_t s = 0; s < S; ++s)
            x[s] = after[s];

        return out;
    }

    /** Adds in pairs, then pairs of pairs. The processor can overlap those, unlike a chain of additions,
        and Microsoft's compiler does not have to keep a loop. */
    template <typename Columns, size_t first, size_t count>
    static forcedinline Pair tree (const Pair* a, const Pair* b)
    {
        constexpr auto c = Columns::at (first);

        if constexpr (count == 1)
            return a[c] * b[c];
        else if constexpr (count == 2)
            return mulAdd (a[c], b[c], tree<Columns, first + 1, 1> (a, b));
        else
            return tree<Columns, first, (count + 1) / 2> (a, b) + tree<Columns, first + (count + 1) / 2, count / 2> (a, b);
    }

    struct EveryColumn                      { static constexpr size_t at (size_t i) { return i; } };

    template <size_t row, size_t firstColumn, size_t N>
    struct UsedColumns                      { static constexpr size_t at (size_t i) { return Used::template list<row, firstColumn, N>[i]; } };

    template <size_t N>
    static forcedinline Pair sum (const std::array<Pair, N>& a, const std::array<Pair, N>& b)
    {
        if constexpr (N == 0)
            return Pair (0.0);
        else
            return tree<EveryColumn, 0, N> (a.data(), b.data());
    }

    /** Adds the products of a part of a row, which begins at that column. Leaves out what is always zero. */
    template <size_t row, size_t firstColumn, bool anythingBefore = true, size_t N>
    static forcedinline Pair add (Pair before, const std::array<Pair, N>& a, const std::array<Pair, N>& b)
    {
        constexpr auto count = Used::count (row, firstColumn, N);

        if constexpr (count == 0)
            return before;
        else if constexpr (anythingBefore)
            return before + tree<UsedColumns<row, firstColumn, N>, 0, count> (a.data(), b.data());
        else
            return tree<UsedColumns<row, firstColumn, N>, 0, count> (a.data(), b.data());
    }

    /** The part of a row that does not depend on the devices. */
    template <size_t row>
    forcedinline Pair known (const std::array<Pair, S>& states, const Inputs& in, const Inputs& inputs, Pair constant) const
    {
        const auto fromStates = add<row, 0, false> (Pair (0.0), states, x);
        const auto total = add<row, S + P, Used::count (row, 0, S) != 0> (fromStates, inputs, in);

        if constexpr (Used::used (row, S + P + I))
            return total + constant;
        else
            return total;
    }

    void load (Equations& e, double stepsPerSecond, Netlist::Method method)
    {
        fill (e, stepsPerSecond, method);

        if constexpr (P > 0)
            linearise (e);
    }

    void fill (Equations& e, double stepsPerSecond, Netlist::Method method)
    {
        Netlist::Table t;
        net.calculate (stepsPerSecond, method, t);

        if (watchNetlists != nullptr)
            watchNetlists (Used::shape, net);

        const auto row = [&t] (size_t r, auto& states, auto& ports, Inputs& inputs, Pair& constant)
        {
            for (size_t c = 0; c < S; ++c) states[c] = Pair (t[r][c]);
            for (size_t c = 0; c < P; ++c) ports[c] = Pair (t[r][S + c]);
            for (size_t c = 0; c < I; ++c) inputs[c] = Pair (t[r][S + P + c]);
            constant = Pair (t[r][S + P + I]);
        };

        for (size_t s = 0; s < S; ++s)
            row (s, e.stateStates[s], e.statePorts[s], e.stateInputs[s], e.stateConstant[s]);

        for (size_t p = 0; p < P; ++p)
            row (S + p, e.portStates[p], e.portPorts[p], e.portInputs[p], e.portConstant[p]);

        for (size_t o = 0; o < O; ++o)
            row (S + P + o, e.outStates[o], e.outPorts[o], e.outInputs[o], e.outConstant[o]);
    }

    /** Calls body (device, its first port, number of its ports). Both numbers are known when compiling. */
    template <typename Body>
    forcedinline void forEachDevice (Body&& body) const
    {
        [&]<size_t... i> (std::index_sequence<i...>) BARULHEIRA_INLINE_LAMBDA
        {
            (body (std::get<i> (devices), std::integral_constant<size_t, firstPort (i)>(), std::integral_constant<size_t, portsOf[i]>()), ...);
        } (std::index_sequence_for<Devices...>());
    }

    static constexpr std::array<size_t, sizeof... (Devices)> portsOf { Devices::ports... };

    static constexpr size_t firstPort (size_t device)
    {
        size_t first = 0;
        for (size_t i = 0; i < device; ++i)
            first += portsOf[i];
        return first;
    }

    /** The devices as straight lines, and the equations for them. */
    struct Lines
    {
        std::array<Pair, P> base, shift;                                        // currents at zero volts, and their effect on the ports
        std::array<std::array<Pair, maxDevicePorts>, P> slope;                  // of each current, for the ports of its own device
        std::array<std::array<Pair, P>, P> lu;

        /** For large structures compilers use a copying instruction that starts slowly, and the solver has to wait for it. */
        forcedinline void copyTo (Lines& other) const
        {
            unroll<P> ([&] (auto r) BARULHEIRA_INLINE_LAMBDA
            {
                other.base[r] = base[r];
                other.shift[r] = shift[r];
                unroll<Used::deviceAt (numberOf<decltype (r)>).ports> ([&] (auto c) BARULHEIRA_INLINE_LAMBDA { other.slope[r][c] = slope[r][c]; });
                unroll<P> ([&] (auto c) BARULHEIRA_INLINE_LAMBDA
                {
                    if constexpr (Used::usedToSolve (numberOf<decltype (r)>, numberOf<decltype (c)>))
                        other.lu[r][c] = lu[r][c];
                });
            });
        }
    };

    /** One device as a straight line, and its columns of the equations. */
    template <size_t first, size_t ports, typename Device>
    forcedinline void addLines (const Equations& e, const Device& device, const std::array<Pair, P>& point, Lines& next) const
    {
        Slopes<ports> s;
        device.evaluate (point.data() + first, s);

        unroll<ports> ([&] (auto r) BARULHEIRA_INLINE_LAMBDA
        {
            auto rest = s.current[r];
            unroll<ports> ([&] (auto c) BARULHEIRA_INLINE_LAMBDA
            {
                rest = mulSub (s.slope[r][c], point[first + c], rest);
                next.slope[first + r][c] = s.slope[r][c];
            });
            next.base[first + r] = rest;
        });

        // A device only reacts to its own ports, so these are its columns.
        unroll<P> ([&] (auto r) BARULHEIRA_INLINE_LAMBDA
        {
            unroll<ports> ([&] (auto c) BARULHEIRA_INLINE_LAMBDA
            {
                auto total = Pair (r == first + c ? 1.0 : 0.0);
                unroll<ports> ([&] (auto k) BARULHEIRA_INLINE_LAMBDA
                {
                    if constexpr (Used::used (S + numberOf<decltype (r)>, S + first + numberOf<decltype (k)>))
                        total = mulSub (e.portPorts[r][first + k], s.slope[k][c], total);
                });
                next.lu[r][first + c] = total;
            });
        });
    }

    /** Takes row k off row r, so that column k disappears from it. */
    template <size_t k, size_t r>
    static forcedinline void eliminate (std::array<std::array<Pair, P>, P>& lu, Pair pivot)
    {
        if constexpr (Used::usedToSolve (r, k))
        {
            const auto factor = lu[r][k] = lu[r][k] * pivot;
            unroll<P - 1 - k> ([&] (auto right) BARULHEIRA_INLINE_LAMBDA
            {
                constexpr auto c = k + 1 + numberOf<decltype (right)>;
                if constexpr (Used::usedToSolve (k, c))
                    lu[r][c] = mulSub (factor, lu[k][c], lu[r][c]);
            });
        }
    }

    template <size_t first, size_t ports>
    forcedinline void addCurrents (std::array<Pair, P>& current) const
    {
        unroll<ports> ([&] (auto p) BARULHEIRA_INLINE_LAMBDA
        {
            auto total = lines.base[first + p];
            unroll<ports> ([&] (auto c) BARULHEIRA_INLINE_LAMBDA { total = mulAdd (lines.slope[first + p][c], voltages[first + c], total); });
            current[first + p] = total;
        });
    }

    template <size_t r>
    forcedinline void solveDown (const std::array<Pair, P>& unloaded, std::array<Pair, P>& v) const
    {
        auto total = unloaded[r] + lines.shift[r];
        unroll<r> ([&] (auto c) BARULHEIRA_INLINE_LAMBDA
        {
            if constexpr (Used::usedToSolve (r, numberOf<decltype (c)>))
                total = mulSub (lines.lu[r][c], v[c], total);
        });
        v[r] = total;
    }

    template <size_t r>
    forcedinline void solveUp (std::array<Pair, P>& v) const
    {
        auto total = v[r];
        unroll<P - 1 - r> ([&] (auto right) BARULHEIRA_INLINE_LAMBDA
        {
            constexpr auto c = r + 1 + numberOf<decltype (right)>;
            if constexpr (Used::usedToSolve (r, c))
                total = mulSub (lines.lu[r][c], v[c], total);
        });
        v[r] = total * lines.lu[r][r];
    }

    /** Replaces every device by a straight line around the voltages "at", and prepares the equations for it.

        Here and in solve() everything happens in local variables, with loops written out. Compilers can keep those
        in registers. Microsoft's needed nearly twice as long for the same with members.
    */
    forcedinline void lineariseHere (const Equations& e)
    {
        const auto point = at;
        Lines next;

        forEachDevice ([&] (const auto& device, auto first, auto ports) BARULHEIRA_INLINE_LAMBDA { addLines<numberOf<decltype (first)>, numberOf<decltype (ports)>> (e, device, point, next); });
        unroll<P> ([&] (auto r) BARULHEIRA_INLINE_LAMBDA { next.shift[r] = add<S + numberOf<decltype (r)>, S, false> (Pair (0.0), e.portPorts[r], next.base); });

        unroll<P> ([&] (auto column) BARULHEIRA_INLINE_LAMBDA
        {
            constexpr size_t k = numberOf<decltype (column)>, rest = P - 1 - k;
            const auto pivot = next.lu[k][k] = Pair (1.0) / next.lu[k][k];

            unroll<rest> ([&] (auto below) BARULHEIRA_INLINE_LAMBDA { eliminate<k, k + 1 + numberOf<decltype (below)>> (next.lu, pivot); });
        });

        next.copyTo (lines);
        ++evaluations;
    }

    /** Microsoft's compiler gives up on functions that get too long. A circuit with three transistors and their capacitances
        then took ten times as long, and minutes to compile. */
    BARULHEIRA_OWN_FUNCTION void lineariseThere (const Equations& e)    { lineariseHere (e); }

    forcedinline void linearise (const Equations& e)
    {
        if constexpr (P > 4)
            lineariseThere (e);
        else
            lineariseHere (e);
    }

    /** Newton's method. The straight lines of the previous sample are the first guess. */
    forcedinline void solve (const Equations& e, const std::array<Pair, P>& unloaded)
    {
        for (auto iteration = 1;; ++iteration)
        {
            std::array<Pair, P> v;

            unroll<P> ([&] (auto r) BARULHEIRA_INLINE_LAMBDA { solveDown<numberOf<decltype (r)>> (unloaded, v); });
            unroll<P> ([&] (auto r) BARULHEIRA_INLINE_LAMBDA { solveUp<P - 1 - numberOf<decltype (r)>> (v); });

            auto moved = Pair (0.0);
            unroll<P> ([&] (auto p) BARULHEIRA_INLINE_LAMBDA { moved = max (moved, abs (v[p] - at[p])); });

            if (moved.largest() < tolerance || iteration == maxIterations)
            {
                voltages = v;
                iterations = iteration;
                worstIterations = juce::jmax (worstIterations, iteration);
                return;
            }

            forEachDevice ([&] (const auto& device, auto first, auto) BARULHEIRA_INLINE_LAMBDA { device.limit (v.data() + first, at.data() + first); });

            // Tubes bend so softly that a solution usually takes a few steps. If not, the steps jump back and forth
            // across a bend, and half of a step ends that.
            if (highVoltage && iteration > 6)
                unroll<P> ([&] (auto p) BARULHEIRA_INLINE_LAMBDA { v[p] = (v[p] + at[p]) * Pair (0.5); });

            at = v;
            linearise (e);
        }
    }

    double rate = 192000.0;
    bool changed = true;
    int iterations = 0;                                                          // of the last step

    Equations equations;
    std::array<Pair, S> x, restingStates;                                       // capacitor and amplifier memory
    std::array<Pair, P> voltages;                                               // across the devices, now
    std::array<Pair, P> at, restingPorts;                                       // where the devices were last looked at
    Lines lines;
};

/** The usual case: one signal in, one out. */
template <size_t S, typename... Devices>
class Section : public MultiSection<S, 1, 1, Devices...>
{
public:
    using Base = MultiSection<S, 1, 1, Devices...>;
    using Base::Base;

    double prepare (double sampleRate, double restingInput)     { return Base::prepare (sampleRate, { Pair (restingInput) })[0].largest(); }
    forcedinline Pair process (Pair in)                         { return Base::process ({ in })[0]; }
};

/** For devices that switch hard, like an output that hits its limit. The rule that Section integrates with takes an edge
    for a straight line from one sample to the next, so the edge moves by up to an eighth of a sample. That is a dirty noise
    between the harmonics. Where the solver has to work hard, this one takes smaller steps. It returns the mean of each step,
    not its end, so that edges that are steeper than the samples can show do not come back as other tones. */
template <size_t S, typename... Devices>
class FineSection : public Section<S, Devices...>
{
public:
    using Base = Section<S, Devices...>;
    using Base::Base;

    static constexpr double delay = 0.5;

    double prepare (double sampleRate, double restingInput)
    {
        resting = Pair (restingInput);
        restingOut = Pair (Base::prepare (sampleRate, restingInput));
        reset();
        return restingOut.largest();
    }

    void reset()
    {
        Base::reset();
        before = this->x;
        last = resting;
        lastOut = restingOut;
        dividing = false;
        this->changed = true;
        refresh();
    }

    void refresh()
    {
        if (std::exchange (this->changed, false))
        {
            this->fill (this->equations, this->rate, Netlist::trapezoidal);
            this->fill (small, this->rate * parts, Netlist::trapezoidal);
            this->linearise (dividing ? small : this->equations);
        }
    }

    BARULHEIRA_OWN_FUNCTION Pair process (Pair in)
    {
        if (! dividing)
        {
            const auto memory = this->x;
            const auto points = this->at;
            const auto out = whole (in);

            if (this->iterations <= hard)
            {
                before = memory;
                last = in;
                return (std::exchange (lastOut, out) + out) * Pair (0.5);
            }

            this->x = memory;
            this->at = points;
            resize (parts);
            this->linearise (small);
            dividing = true;
        }

        auto most = 0;
        auto sum = lastOut * Pair (0.5), out = lastOut;

        for (int k = 1; k <= parts; ++k)
        {
            before = this->x;
            out = part (last + (in - last) * Pair ((double) k / parts));
            sum = sum + out;
            most = juce::jmax (most, this->iterations);
        }

        last = in;
        lastOut = out;

        if (most <= easy)
        {
            resize (1.0 / parts);
            this->linearise (this->equations);
            dividing = false;
        }

        return (sum - out * Pair (0.5)) * Pair (1.0 / parts);
    }

private:
    // Not both inside process(): Microsoft's compiler does badly with a function that large.
    BARULHEIRA_OWN_FUNCTION Pair whole (Pair in)        { return this->step (this->equations, { in })[0]; }
    BARULHEIRA_OWN_FUNCTION Pair part (Pair in)         { return this->step (small, { in })[0]; }

    /** The memory of a capacitor is its voltage, times a number that grows with the rate, plus its current. The step before
        tells the two apart. For an inductor it is the other way round. An amplifier only keeps its voltage. */
    void resize (double times)
    {
        const auto capacitors = this->net.numCapacitors(), coils = capacitors + this->net.numInductors();

        for (size_t i = 0; i < coils; ++i)
        {
            auto& now = this->x[i];
            const auto kept = (now + before[i]) * Pair (0.5), rest = now - kept;
            now = i < capacitors ? kept * Pair (times) + rest : kept + rest * Pair (1.0 / times);
            before[i] = kept * Pair (i < capacitors ? 2.0 * times : 2.0) - now;
        }
    }

    static constexpr int parts = 6, hard = 2, easy = 2;

    typename Base::Equations small;
    std::array<Pair, S> before;             // the memory one step ago
    Pair last, lastOut, resting, restingOut;
    bool dividing = false;
};
}
