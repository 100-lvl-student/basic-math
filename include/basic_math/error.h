#pragma once

namespace basic_math {
    enum class Error {
        None,
        Underflow,
        Overflow,
        DivisionByZero,
        NegativeExponent,
        NegativeFactorialArgument
    };
}