#ifndef __VEC2_H
#define __VEC2_H

struct vec2 {
    double x = 0.0;
    double y = 0.0;

    /// <summary>
    /// Calculates the magnitude of the vec2.
    /// </summary>
    /// <returns>The magnitude of the vec2.</returns>
    inline double magnitude() const {
        return std::sqrt(std::pow(x, 2) + std::pow(y, 2));
    }

    /// <summary>
    /// Calculates the Pythagorean distance between two vec2s.
    /// </summary>
    /// <param name="v1">The first vec2.</param>
    /// <param name="v2">The second vec2.</param>
    /// <returns>The absolute value distance between v1 and v2.</returns>
    static inline double distance(const vec2& v1, const vec2& v2) {
        return std::sqrt(std::pow(v1.x - v2.x, 2) + std::pow(v1.y - v2.y, 2));
    }

    /* Assignment Operators */
    constexpr inline vec2& operator=(const vec2& v) = default;
    constexpr inline vec2& operator+=(const vec2& v) {
        x += v.x;
        y += v.y;
        return *this;
    }
    constexpr inline vec2& operator-=(const vec2& v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }
    constexpr inline vec2& operator*=(double val) {
        x *= val;
        y *= val;
        return *this;
    }
    constexpr inline vec2& operator/=(double val) {
        x /= val;
        y /= val;
        return *this;
    }

    /* Arithmetic Operators */
    constexpr inline vec2 operator+(const vec2& v) const {
        return vec2(x + v.x, y + v.y);
    }
    constexpr inline vec2 operator-(const vec2& v) const {
        return vec2(x - v.x, y - v.y);
    }
    constexpr inline vec2 operator*(double val) const {
        return vec2(x * val, y * val);
    }
    constexpr inline vec2 operator/(double val) const {
        return vec2(x / val, y / val);
    }

    constexpr inline vec2 operator+(const vec2& v) {
        return vec2(x + v.x, y + v.y);
    }
    constexpr inline vec2 operator-(const vec2& v) {
        return vec2(x - v.x, y - v.y);
    }
    constexpr inline vec2 operator*(double val) {
        return vec2(x * val, y * val);
    }
    constexpr inline vec2 operator/(double val) {
        return vec2(x / val, y / val);
    }

    /* Comparison Operators */
    constexpr inline bool operator==(const vec2& v) const = default;
    constexpr inline bool operator!=(const vec2& v) const = default;
};

#endif
