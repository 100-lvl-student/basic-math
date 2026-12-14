#pragma once

#include <cassert>
#include <climits>

#include "../error.h"

namespace basic_math::detail {
    inline Error factorialStep(int i, int n, int &result);
}

namespace basic_math::detail {
    Error factorialStep(const int i, const int n, int &result) {
        assert(
            ("invalid arguments",
             i > 0 && n > 0 && i <= n || i == 1 && n == 0 && result == 1)
        );

        if (result > INT_MAX / i) {
            return Error::Overflow;
        }

        result *= i;

        if (i >= n) {
            return Error::None; // use >= instead of == to handle n == 0
        }

        return factorialStep(i + 1, n, result);
    }
} // namespace basic_math::detail