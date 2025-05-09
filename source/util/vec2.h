#ifndef __VEC2_H
#define __VEC2_H

struct vec2 {
    double x = 0.0;
    double y = 0.0;

    /**
     * @param v The other vec2.
     * @returns The distance between the two vec2s.
     **/
    inline double distance_to(const vec2& v) const {
        return std::sqrt(std::pow(x - v.x, 2) + std::pow(y - v.y, 2));
    }

    /**
     * @param v1 The first vec2.
     * @param v2 The second vec2.
     * @returns The distance between the two vec2s.
     **/
    static inline double distance(const vec2& v1, const vec2& v2) {
        return v1.distance_to(v2);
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
