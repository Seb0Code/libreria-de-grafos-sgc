#pragma once

#include <cmath>
#include <limits>
#include <type_traits>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"

namespace graph_library::detail
{
    // Suma dos pesos y lanza CapacityError si el resultado no cabe en el tipo
    template <Weight W>
    W checked_add(W a, W b) {
        if constexpr (std::is_integral_v<W>) {
            if (b > 0 && a > std::numeric_limits<W>::max() - b) {
                throw CapacityError("desbordamiento al sumar pesos");
            }
            if constexpr (std::is_signed_v<W>) {
                if (b < 0 && a < std::numeric_limits<W>::lowest() - b) {
                    throw CapacityError("desbordamiento al sumar pesos");
                }
            }
        } else if (!std::isfinite(a + b)) {
            throw CapacityError("desbordamiento al sumar pesos");
        }
        return static_cast<W>(a + b);
    }
}