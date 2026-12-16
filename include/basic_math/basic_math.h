#pragma once

#include <climits>

#include "error.h"

#include "detail/helpers.h"

namespace basic_math {
    /*
        Adds lhs and rhs and stores their sum in result.

        Returns Error::None on success.

        Returns Error::Underflow if the sum is below the minimum value of int.

        Returns Error::Overflow if the sum exceeds the maximum value of int.

        The operation is guaranteed not to cause undefined behavior (UB).

        If the returned error is not Error::None, the value of result is
       unspecified.
    */
    inline Error add(int lhs, int rhs, int &result);

    /*
        Subtracts rhs from lhs and stores the difference in result.

        Returns Error::None on success.

        Returns Error::Underflow if the difference is below the minimum value of
       int.

        Returns Error::Overflow if the difference exceeds the maximum value of
       int.

        The operation is guaranteed not to cause undefined behavior (UB).

        If the returned error is not Error::None, the value of result is
       unspecified.
    */
    inline Error sub(int lhs, int rhs, int &result);

    /*
        Multiplies lhs and rhs and stores their product in result.

        Returns Error::None on success.

        Returns Error::Underflow if the product is below the minimum value of
       int.

        Returns Error::Overflow if the product exceeds the maximum value of int.

        The operation is guaranteed not to cause undefined behavior (UB).

        If the returned error is not Error::None, the value of result is
       unspecified.
    */
    inline Error mul(int lhs, int rhs, int &result);

    /*
        Divides lhs by rhs and stores their quotient in result.

        Returns Error::None on success.

        Returns Error::DivisionByZero if rhs is zero.

        Returns Error::Underflow if the quotient is below the minimum value of
       int.

        Returns Error::Overflow if the quotient exceeds the maximum value of
       int.

        The operation is guaranteed not to cause undefined behavior (UB).

        If the returned error is not Error::None, the value of result is
       unspecified.
    */
    inline Error div(int lhs, int rhs, int &result);

    /*
        Raises base to the power of exponent and stores the result in result.

        Returns Error::None on success.

        Returns Error::NegativeExponent if exponent is negative.

        Returns Error::Underflow if the result is below the minimum value of
       int.

        Returns Error::Overflow if the result exceeds the maximum value of int.

        The operation is guaranteed not to cause undefined behavior (UB).

        If the returned error is not Error::None, the value of result is
       unspecified.
    */
    inline Error pow(int base, int exponent, int &result);

    /*
        Calculates the factorial of n and stores the result in result.

        Returns Error::None on success.

        Returns Error::NegativeFactorialArgument if n is negative.

        Returns Error::Overflow if the result exceeds the maximum value of int.

        The operation is guaranteed not to cause undefined behavior (UB).

        If the returned error is not Error::None, the value of result is
       unspecified.
    */
    inline Error factorial(int n, int &result);
} // namespace basic_math

namespace basic_math {
    Error add(const int lhs, const int rhs, int &result) {
        if (lhs < 0 && rhs < INT_MIN - lhs) {
            return Error::Underflow;
        }

        if (lhs > 0 && rhs > INT_MAX - lhs) {
            return Error::Overflow;
        }

        result = lhs + rhs;

        return Error::None;
    }

    Error sub(const int lhs, const int rhs, int &result) {
        if (rhs < 0 && lhs > INT_MAX + rhs) {
            return Error::Overflow;
        }

        if (rhs > 0 && lhs < INT_MIN + rhs) {
            return Error::Underflow;
        }

        result = lhs - rhs;

        return Error::None;
    }

    Error mul(int lhs, int rhs, int &result) {
        if (lhs < 0 && rhs < 0 && lhs < INT_MAX / rhs) {
            return Error::Overflow;
        }

        if (lhs < 0 && rhs > 0 && lhs < INT_MIN / rhs) {
            return Error::Underflow;
        }

        if (lhs > 0 && rhs < 0 && rhs < INT_MIN / lhs) {
            return Error::Underflow;
        }

        if (lhs > 0 && rhs > 0 && lhs > INT_MAX / rhs) {
            return Error::Overflow;
        }

        result = lhs * rhs;

        return Error::None;
    }

    Error div(const int lhs, const int rhs, int &result) {
        if (rhs == 0) {
            return Error::DivisionByZero;
        }

        if (lhs == INT_MIN && rhs == -1) {
            return Error::Overflow;
        }

        result = lhs / rhs;

        return Error::None;
    }

    Error pow(int base, int exponent, int &result) {
        if (exponent < 0) {
            return Error::NegativeExponent;
        }

        if (base == 1 || exponent == 0) {
            result = 1;

            return Error::None;
        }

        if (base == 0) {
            result = 0;

            return Error::None;
        }

        const bool result_is_negative = result < 0 && exponent & 1;

        result = 1;
        while (exponent > 0) {
            if (exponent & 1) {
                const auto err = mul(result, base, result);

                if (err != Error::None) {
                    return (result_is_negative) ? Error::Underflow
                                                : Error::Overflow;
                }
            }

            exponent >>= 1;

            if (exponent > 0) {
                const auto err = mul(base, base, base);

                if (err != Error::None) {
                    return (result_is_negative) ? Error::Underflow
                                                : Error::Overflow;
                }
            }
        }

        return Error::None;
    }

    Error factorial(const int n, int &result) {
        if (n < 0) {
            return Error::NegativeFactorialArgument;
        }

        result = 1;
        return detail::factorialStep(1, n, result);
    }
} // namespace basic_math