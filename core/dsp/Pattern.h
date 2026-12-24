#pragma once

#include "Netlist.h"

#include <cstdint>

/** Many entries of a section's table are zero wherever the knobs stand, because nothing leads from that part of the
    circuit to the other. The solver leaves those out, and the compiler has to know which ones they are.
*/
namespace barulheira::dsp::circuit
{
/** What tells sections apart: states, inputs, outputs, and the ports of the devices as digits. */
struct Shape
{
    size_t states, inputs, outputs, devices;

    constexpr bool operator== (const Shape&) const = default;
};

struct Pattern
{
    using Rows = std::array<std::uint32_t, Netlist::maxRows>;

    Shape shape;
    Rows rows;                              // bit c of row r: that entry can be something else than zero
};
}

#include "Patterns.h"

namespace barulheira::dsp::circuit
{
/** Everything counts for a shape that is not in the list. */
constexpr Pattern::Rows findPattern (Shape shape)
{
    for (const auto& known : patterns)
        if (known.shape == shape)
            return known.rows;

    Pattern::Rows all {};
    for (auto& row : all)
        row = ~std::uint32_t (0);
    return all;
}

/** Gets every netlist whose matrices are calculated. For the program that writes Patterns.h, and for the test that checks it. */
inline void (*watchNetlists) (Shape, const Netlist&) = nullptr;

template <Shape shape>
inline constexpr Pattern::Rows rowsOf = findPattern (shape);

template <typename Pattern>
inline constexpr auto equationsOf = Pattern::fillEquations();

template <size_t... numbers>
constexpr size_t asDigits()
{
    size_t digits = 0;
    ((digits = 10 * digits + numbers), ...);
    return digits;
}

/** The pattern of one kind of section. No lambdas in here: Apple's clang 17 refuses them if they are first needed inside another one. */
template <size_t S, size_t I, size_t O, size_t... devicePorts>
struct PatternOf
{
    static constexpr size_t P = (devicePorts + ... + 0);

    static constexpr Shape shape { S, I, O, asDigits<devicePorts...>() };

    static constexpr bool used (size_t row, size_t column)          { return ((rowsOf<shape>[row] >> column) & 1) != 0; }

    /** The same for the equations of the ports. Includes the entries that fill up while they are solved. */
    static constexpr bool usedToSolve (size_t row, size_t column)   { return equationsOf<PatternOf>[row][column]; }

    static constexpr size_t count (size_t row, size_t first, size_t columns)
    {
        size_t n = 0;
        for (size_t c = 0; c < columns; ++c)
            if (used (row, first + c))
                ++n;
        return n;
    }

    /** Leaving out zeros needs code of its own for every row. That is only faster than a loop if there are enough of them. */
    static constexpr bool worthwhile()
    {
        size_t zeros = 0;
        constexpr auto rowCount = S + P + O, columnCount = S + P + I + 1;
        for (size_t r = 0; r < rowCount; ++r)
            zeros += columnCount - count (r, 0, columnCount);
        return 4 * zeros >= rowCount * columnCount;
    }

    /** The used ones among these columns, counted from the first. */
    template <size_t row, size_t first, size_t columns>
    static constexpr auto findUsed()
    {
        std::array<size_t, count (row, first, columns)> found {};
        for (size_t c = 0, i = 0; c < columns; ++c)
            if (used (row, first + c))
                found[i++] = c;
        return found;
    }

    template <size_t row, size_t first, size_t columns>
    static constexpr auto list = findUsed<row, first, columns>();

    struct Device { size_t number, ports; };

    /** The device that a port belongs to. */
    static constexpr Device deviceAt (size_t port)
    {
        const std::array<size_t, sizeof... (devicePorts) + 1> ports { devicePorts..., 0 };
        size_t number = 0;

        for (auto end = ports[0]; port >= end; end += ports[number])
            ++number;

        return { number, ports[number] };
    }

    static constexpr auto fillEquations()
    {
        std::array<std::array<bool, P + 1>, P + 1> filled {};

        for (size_t r = 0; r < P; ++r)
            for (size_t c = 0; c < P; ++c)
            {
                filled[r][c] = r == c;
                for (size_t k = 0; k < P; ++k)
                    if (deviceAt (k).number == deviceAt (c).number && used (S + r, S + k))
                        filled[r][c] = true;
            }

        for (size_t k = 0; k < P; ++k)
            for (size_t r = k + 1; r < P; ++r)
                for (size_t c = k + 1; c < P; ++c)
                    if (filled[r][k] && filled[k][c])
                        filled[r][c] = true;

        return filled;
    }
};
}
