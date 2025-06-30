#ifndef __VEC2_H
#define __VEC2_H

struct vec2 {
    double x;
    double y;

    constexpr vec2(double x = 0, double y = 0): x(x), y(y) { }

    template <typename T, typename U>
    constexpr vec2(T x = 0, T y = 0): x(x), y(x) {
        static_assert(std::is_arithmetic<T>::value, "vec2 type must be numeric");
        static_assert(std::is_arithmetic<U>::value, "vec2 type must be numeric");
    }

    /// <summary>
    /// Calculates the magnitude of the vec2.
    /// </summary>
    /// <returns>The magnitude of the vec2.</returns>
    inline double magnitude() const { return std::hypot(x, y); }

    /// <summary>
    /// Calculates the Pythagorean distance between two vec2s.
    /// </summary>
    /// <param name="v1">The first vec2.</param>
    /// <param name="v2">The second vec2.</param>
    /// <returns>The absolute value distance between v1 and v2.</returns>
    static inline double distance(const vec2& v1, const vec2& v2) {
        return (v1 - v2).magnitude();
    }

    // Assignment Operators
    constexpr inline vec2& operator=(const vec2& v) = default;
    constexpr inline vec2& operator+=(const vec2& v) { x += v.x; y += v.y; return *this; }
    constexpr inline vec2& operator-=(const vec2& v) { x -= v.x; y -= v.y; return *this; }
    constexpr inline vec2& operator*=(double val) { x *= val; y *= val; return *this; }
    constexpr inline vec2& operator/=(double val) { x /= val; y /= val; return *this;}

    // Arithmetic Operators
    constexpr inline vec2 operator+(const vec2& v) const { return vec2(x + v.x, y + v.y); }
    constexpr inline vec2 operator-(const vec2& v) const { return vec2(x - v.x, y - v.y); }
    constexpr inline vec2 operator*(double val) const { return vec2(x * val, y * val); }
    constexpr inline vec2 operator/(double val) const { return vec2(x / val, y / val); }

    // Comparison Operators
    constexpr inline bool operator==(const vec2& v) const = default;
    constexpr inline bool operator!=(const vec2& v) const = default;
};

#endif
