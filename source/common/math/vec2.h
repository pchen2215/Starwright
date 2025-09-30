#ifndef __VEC2_H
#define __VEC2_H

struct vec2 {
    double x = 0;
    double y = 0;

    constexpr vec2() = default;

    template <typename T = double>
    constexpr vec2(T x = 0, T y = 0): x(x), y(y) {
        static_assert(std::is_arithmetic<T>::value, "vec2 type must be numeric");
    }

    template <typename T, typename U>
    constexpr vec2(T x = 0, U y = 0): x(x), y(y) {
        static_assert(std::is_arithmetic<T>::value, "vec2 type must be numeric");
        static_assert(std::is_arithmetic<U>::value, "vec2 type must be numeric");
    }

    /// <summary>
    /// Calculates the magnitude of the vec2.
    /// </summary>
    /// <returns>The magnitude of the vec2.</returns>
    double magnitude() const { return std::hypot(x, y); }

    /// <summary>
    /// Calculates the Pythagorean distance between two vec2s.
    /// </summary>
    /// <param name="v1">The first vec2.</param>
    /// <param name="v2">The second vec2.</param>
    /// <returns>The absolute value distance between v1 and v2.</returns>
    static double distance(const vec2& v1, const vec2& v2) {
        return (v1 - v2).magnitude();
    }

    // Assignment Operators
    constexpr vec2& operator=(const vec2& v) = default;
    constexpr vec2& operator+=(const vec2& v) { x += v.x; y += v.y; return *this; }
    constexpr vec2& operator-=(const vec2& v) { x -= v.x; y -= v.y; return *this; }
    constexpr vec2& operator*=(double val) { x *= val; y *= val; return *this; }
    constexpr vec2& operator/=(double val) { x /= val; y /= val; return *this;}

    // Arithmetic Operators
    constexpr vec2 operator+(const vec2& v) const { return vec2(x + v.x, y + v.y); }
    constexpr vec2 operator-(const vec2& v) const { return vec2(x - v.x, y - v.y); }
    constexpr vec2 operator*(double val) const { return vec2(x * val, y * val); }
    constexpr vec2 operator/(double val) const { return vec2(x / val, y / val); }

    // Comparison Operators
    constexpr bool operator==(const vec2& v) const = default;
    constexpr bool operator!=(const vec2& v) const = default;
};

#endif
