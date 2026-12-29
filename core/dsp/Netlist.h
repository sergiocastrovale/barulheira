#pragma once

#include <juce_core/juce_core.h>

#include <array>
#include <cmath>
#include <utility>
#include <vector>

namespace barulheira::dsp::circuit
{
/** Resistance share of a logarithmic pot, and what it has reached at half a turn: 15 %, like most guitar pots. */
inline double audioTaper (double turn, double half = 0.15)
{
    const auto root = 1.0 / half - 1.0;
    return (std::pow (root * root, turn) - 1.0) / (root * root - 1.0);
}

/** The S-shaped "W" pot of Tube Screamer type tone controls, and of the sliders of graphic equalizers: slow near both ends. */
inline double sTaper (double turn, double half = 0.15)
{
    return turn < 0.5 ? 0.5 * audioTaper (2.0 * turn, half) : 1.0 - 0.5 * audioTaper (2.0 - 2.0 * turn, half);
}

/** A circuit drawn part by part, turned into the matrices that Section calculates with.

    Everything linear ends up in the matrices. Nonlinear parts are left out as "ports": the solver
    gets the voltage that controls each one, and puts its current back in. This is the nodal
    discrete K-method (Yeh, Holters, Zoelzer). Node 0 is ground. Units: volts, amperes, ohms, farads, henries.
*/
class Netlist
{
public:
    static constexpr size_t maxNodes = 28, maxStates = 16, maxPorts = 9, maxInputs = 6, maxOutputs = 5;
    static constexpr int ground = 0;

    enum Method
    {
        trapezoidal,    // for sound
        backward        // for finding the resting point with ever longer steps
    };

    int node()                                                  { jassert (nodes < (int) maxNodes); return nodes++; }

    /** A node held at a constant voltage. */
    int supply (double volts)                                   { const auto n = node(); driven.push_back ({ n, volts, -1 }); return n; }

    /** The node that follows an incoming signal. The first call is for the first signal, and so on. */
    int input()                                                 { const auto n = node(); driven.push_back ({ n, 0.0, inputs++ }); return n; }

    /** Adds the voltage of another node, times a factor, to that of an input. Returns a number for Section::setFollow(). */
    int follow (int input, int source, double factor)           { follows.push_back ({ input, source, factor }); return (int) follows.size() - 1; }
    double& following (int follow)                              { return follows[(size_t) follow].factor; }

    /** Returns a number for Section::setOhms(). */
    int resistor (int a, int b, double ohms)                    { resistors.push_back ({ a, b, 1.0 / ohms }); return (int) resistors.size() - 1; }

    /** Returns true if that is a change. */
    bool setOhms (int resistor, double ohms)
    {
        const auto siemens = 1.0 / juce::jmax (ohms, 1.0);
        return ! juce::exactlyEqual (std::exchange (resistors[(size_t) resistor].siemens, siemens), siemens);
    }

    /** Returns a number for Section::setFarads(). */
    int capacitor (int a, int b, double farads)                 { capacitors.push_back ({ a, b, farads }); return (int) capacitors.size() - 1; }
    double& farads (int capacitor)                              { return capacitors[(size_t) capacitor].farads; }

    /** Returns a number for Section::setHenries(). */
    int inductor (int a, int b, double henries)                 { inductors.push_back ({ a, b, henries }); return (int) inductors.size() - 1; }
    double& henries (int inductor)                              { return inductors[(size_t) inductor].henries; }

    /** A node that always has the voltage of another one, times a factor. Takes no current from it. */
    int copy (int source, double factor)                        { const auto n = node(); copies.push_back ({ n, source, factor }); return n; }

    /** An amplifier with one dominant pole and a few ohms at its output. Takes the next port, for the limits of its output. */
    void opAmp (int plus, int minus, int result, double bandwidth, double ohms = 100.0)
    {
        const auto inside = node();
        resistor (inside, result, ohms);
        amplifiers.push_back ({ plus, minus, inside, (int) ports.size(), bandwidth });
        ports.push_back ({ inside, ground, ground, ground });
    }

    /** An amplifier without any flaw. Only for places where its bandwidth and supply do not matter. */
    void idealOpAmp (int plus, int minus, int result)           { idealAmplifiers.push_back ({ plus, minus, result }); }

    /** A current that flows from one node to another, controlled by the voltage between two nodes. */
    void port (int plus, int minus, int from, int to)           { ports.push_back ({ plus, minus, from, to }); }
    void port (int plus, int minus)                             { port (plus, minus, plus, minus); }

    /** Lets a share of the current through a port flow a second time, between two other nodes. For the base currents of
        transistors that are only drawn as a pair. port: 0 for the first one. Returns a number for Section::setEcho(). */
    int echo (int port, int from, int to, double share)         { echoes.push_back ({ port, from, to, share }); return (int) echoes.size() - 1; }
    double& echoing (int echo)                                  { return echoes[(size_t) echo].share; }

    /** A current from one node to another that follows the voltage between two nodes. */
    void steer (int plus, int minus, int from, int to, double siemens)      { steered.push_back ({ plus, minus, from, to, siemens }); }

    /** A current that never changes. */
    void current (int from, int to, double amperes)             { currents.push_back ({ from, to, amperes }); }

    /** What the section passes on: the voltage between two nodes. Call once for each signal that leaves it. */
    void output (int plus, int minus = ground)                  { outputs.push_back ({ plus, minus }); }

    size_t numStates() const                                    { return capacitors.size() + inductors.size() + amplifiers.size(); }
    size_t numCapacitors() const                                { return capacitors.size(); }
    size_t numInductors() const                                 { return inductors.size(); }
    size_t numResistors() const                                 { return resistors.size(); }
    size_t numPorts() const                                     { return ports.size(); }
    size_t numInputs() const                                    { return (size_t) inputs; }
    size_t numOutputs() const                                   { return outputs.size(); }

    //==============================================================================
    /** Rows: next states, port voltages, outputs. Columns: states, port currents, inputs, constant. */
    static constexpr size_t maxRows = maxStates + maxPorts + maxOutputs, maxColumns = maxStates + maxPorts + maxInputs + 1;
    using Table = std::array<std::array<double, maxColumns>, maxRows>;

    /** Does not allocate. */
    void calculate (double rate, Method method, Table& table) const
    {
        const auto n = (size_t) nodes, states = numStates(), inputColumn = states + ports.size(), constantColumn = inputColumn + numInputs(), columns = constantColumn + 1;
        const auto perFarad = (method == trapezoidal ? 2.0 : 1.0) * rate;

        // One equation per node: the currents are in balance, or the voltage is known.
        std::array<std::array<double, maxNodes + maxColumns>, maxNodes> m {};
        const auto rhs = [&] (int row, size_t column) -> double& { return m[(size_t) row][n + column]; };

        const auto connect = [&] (int a, int b, double siemens)
        {
            const auto i = (size_t) a, j = (size_t) b;
            m[i][i] += siemens; m[j][j] += siemens; m[i][j] -= siemens; m[j][i] -= siemens;
        };

        for (const auto& r : resistors)
            connect (r.a, r.b, r.siemens);

        for (const auto& s : steered)
        {
            m[(size_t) s.from][(size_t) s.plus] += s.siemens;
            m[(size_t) s.from][(size_t) s.minus] -= s.siemens;
            m[(size_t) s.to][(size_t) s.plus] -= s.siemens;
            m[(size_t) s.to][(size_t) s.minus] += s.siemens;
        }

        for (size_t i = 0; i < capacitors.size(); ++i)
        {
            const auto& c = capacitors[i];
            connect (c.a, c.b, c.farads * perFarad);
            rhs (c.a, i) += 1.0;
            rhs (c.b, i) -= 1.0;
        }

        // The memory of an inductor is the current it already carries, with the opposite sign.
        for (size_t i = 0; i < inductors.size(); ++i)
        {
            const auto& l = inductors[i];
            connect (l.a, l.b, 1.0 / (l.henries * perFarad));
            rhs (l.a, capacitors.size() + i) += 1.0;
            rhs (l.b, capacitors.size() + i) -= 1.0;
        }

        for (size_t i = 0; i < ports.size(); ++i)
        {
            rhs (ports[i].from, states + i) -= 1.0;
            rhs (ports[i].to, states + i) += 1.0;
        }

        for (const auto& e : echoes)
        {
            rhs (e.from, states + (size_t) e.port) -= e.share;
            rhs (e.to, states + (size_t) e.port) += e.share;
        }

        for (const auto& c : currents)
        {
            rhs (c.from, constantColumn) -= c.amperes;
            rhs (c.to, constantColumn) += c.amperes;
        }

        const auto firstAmplifier = capacitors.size() + inductors.size();
        const auto replace = [&] (int node, int plus, int minus, double gain)
        {
            m[(size_t) node] = {};
            m[(size_t) node][(size_t) node] = 1.0;
            m[(size_t) node][(size_t) plus] -= gain;
            m[(size_t) node][(size_t) minus] += gain;
        };

        for (size_t i = 0; i < amplifiers.size(); ++i)
        {
            const auto& a = amplifiers[i];
            replace (a.out, a.plus, a.minus, juce::MathConstants<double>::twoPi * a.bandwidth / rate);
            rhs (a.out, firstAmplifier + i) = 1.0;
            rhs (a.out, states + (size_t) a.port) = 1.0;
        }

        // Whatever current it takes, the output keeps both inputs at the same voltage.
        for (const auto& a : idealAmplifiers)
        {
            m[(size_t) a.out] = {};
            m[(size_t) a.out][(size_t) a.plus] += 1.0;
            m[(size_t) a.out][(size_t) a.minus] -= 1.0;
        }

        for (const auto& c : copies)
            replace (c.node, c.source, ground, c.factor);

        for (const auto& d : driven)
        {
            replace (d.node, ground, ground, 0.0);
            rhs (d.node, d.input < 0 ? constantColumn : inputColumn + (size_t) d.input) = d.input < 0 ? d.volts : 1.0;
        }

        for (const auto& f : follows)
            m[(size_t) f.node][(size_t) f.source] -= f.factor;

        // Nothing depends on the voltage of ground, which is zero. Left in, it would leave rounding errors where zeros belong.
        for (auto& row : m)
            row[(size_t) ground] = 0.0;

        replace (ground, ground, ground, 0.0);
        solve (m, n, n + columns);

        const auto difference = [&] (std::array<double, maxColumns>& row, int plus, int minus, double scale)
        {
            for (size_t c = 0; c < columns; ++c)
                row[c] = scale * (m[(size_t) plus][n + c] - m[(size_t) minus][n + c]);
        };

        table = {};

        for (size_t i = 0; i < capacitors.size(); ++i)
        {
            const auto& c = capacitors[i];
            difference (table[i], c.a, c.b, method == trapezoidal ? 2.0 * c.farads * perFarad : c.farads * perFarad);

            if (method == trapezoidal)
                table[i][i] -= 1.0;
        }

        for (size_t i = 0; i < inductors.size(); ++i)
        {
            const auto& l = inductors[i];
            auto& row = table[capacitors.size() + i];
            difference (row, l.a, l.b, (method == trapezoidal ? -2.0 : -1.0) / (l.henries * perFarad));
            row[capacitors.size() + i] += 1.0;
        }

        for (size_t i = 0; i < ports.size(); ++i)
            difference (table[states + i], ports[i].plus, ports[i].minus, 1.0);

        for (size_t i = 0; i < amplifiers.size(); ++i)
        {
            // The port sees where the output would go without limits.
            const auto& a = amplifiers[i];
            difference (table[firstAmplifier + i], a.out, ground, 1.0);
            table[states + (size_t) a.port][states + (size_t) a.port] -= 1.0;
        }

        for (size_t i = 0; i < outputs.size(); ++i)
            difference (table[states + ports.size() + i], outputs[i].plus, outputs[i].minus, 1.0);
    }

private:
    struct Resistor     { int a, b; double siemens; };
    struct Capacitor    { int a, b; double farads; };
    struct Inductor     { int a, b; double henries; };
    struct Copy         { int node, source; double factor; };
    struct Amplifier    { int plus, minus, out, port; double bandwidth; };
    struct Port         { int plus, minus, from, to; };
    struct Echo         { int port, from, to; double share; };
    struct Steered      { int plus, minus, from, to; double siemens; };
    struct Current      { int from, to; double amperes; };
    struct IdealOpAmp   { int plus, minus, out; };
    struct Driven       { int node; double volts; int input; };     // -1: constant
    struct Output       { int plus, minus; };

    /** Gauss-Jordan elimination. Leaves the solution to the right of the first n columns. */
    template <typename Matrix>
    static void solve (Matrix& m, size_t n, size_t columns)
    {
        for (size_t k = 0; k < n; ++k)
        {
            auto best = k;
            for (size_t r = k + 1; r < n; ++r)
                if (std::abs (m[r][k]) > std::abs (m[best][k]))
                    best = r;

            std::swap (m[k], m[best]);
            jassert (std::abs (m[k][k]) > 0.0);     // a node without any connection
            const auto scale = 1.0 / m[k][k];

            for (size_t c = k; c < columns; ++c)
                m[k][c] *= scale;

            for (size_t r = 0; r < n; ++r)
                if (const auto f = m[r][k]; r != k && ! juce::exactlyEqual (f, 0.0))
                    for (size_t c = k; c < columns; ++c)
                        m[r][c] -= f * m[k][c];
        }
    }

    int nodes = 1, inputs = 0;
    std::vector<Resistor> resistors;
    std::vector<Capacitor> capacitors;
    std::vector<Inductor> inductors;
    std::vector<Copy> copies, follows;
    std::vector<Amplifier> amplifiers;
    std::vector<IdealOpAmp> idealAmplifiers;
    std::vector<Port> ports;
    std::vector<Echo> echoes;
    std::vector<Steered> steered;
    std::vector<Current> currents;
    std::vector<Driven> driven;
    std::vector<Output> outputs;
};
}
