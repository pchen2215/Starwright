#ifndef __MATH_H
#define __MATH_H

namespace math {

    /// <summary>
    /// Checks if an integer value is even.
    /// </summary>
    /// <param name="val">The value.</param>
    /// <returns>true if the value is even, else false.</returns>
    constexpr bool is_even(int64 val) { return (val & 1) == 0; }

    /// <summary>
    /// Checks if an integer value is odd.
    /// </summary>
    /// <param name="val">The value.</param>
    /// <returns>true if the value is odd, else false.</returns>
    constexpr bool is_odd(int64 val) { return !is_even(val); }

    /// <summary>
    /// Calculates the value of a number raised to an exponent.
    /// This function is consteval and can only operate on literal
    /// or consteval values. For runtime calculations, prefer std::pow().
    /// </summary>
    /// <typeparam name="T">The data type of the value.</typeparam>
    /// <param name="base">The base value.</param>
    /// <param name="exp">The exponent value.</param>
    /// <returns>The value of base raised to exp.</returns>
    template <typename T>
    consteval T pow(T base, uint64 exp) {
        // Handle special cases
        if (exp == 0) { return 1; }
        if (exp < 0) { return pow(base, -exp); }

        // Perform exponentiation by squaring
        T result = 1;
        while (exp > 0) {
            if (is_odd(exp)) { result *= base; }
            base *= base;
            exp /= 2;
        }
        return result;
    }

}

#endif
