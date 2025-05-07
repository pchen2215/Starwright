#ifndef VEC2_H
#define VEC2_H

class vec2 {
public:
    double x;
    double y;

    /**
     * @brief Default constructor.
     **/
    constexpr inline vec2(): x(0), y(0) { }

    /**
     * @brief Value constructor.
     * @param x The x-value of the vec2.
     * @param y The y-value of the vec2.
     **/
    constexpr inline vec2(double x, double y): x(x), y(y) { }

    /**
     * @brief Copy constructor.
     * @param v The vec2 to copy.
     **/
    constexpr inline vec2(const vec2& v): x(v.x), y(v.y) { }

    /**
     * @brief Calculates the pythagorean distance to another vec2.
     * @param v The other vec2.
     * @returns The distance between this and v.
     **/
    inline double distance_to(const vec2& v) const {
        return std::sqrt(std::pow(x - v.x, 2) + std::pow(y - v.y, 2));
    }

    /**
     * @brief Calculates the pythagorean distance between two vec2.
     * @param v1 The first vec2.
     * @param v2 The second vec2.
     * @returns The distance between v1 and v2.
     **/
    static inline double distance(const vec2& v1, const vec2& v2) { 
        return v1.distance_to(v2);
    }

    /* ===== Assignment Operators ===== */

    constexpr inline vec2& operator=(const vec2& v) { 
        x = v.x;
        y = v.y;
        return *this;
    }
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

    /* ===== Arithmetic Operators ===== */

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

    /* ===== Arithmetic Operators ===== */

    constexpr inline bool operator==(const vec2& v) const { 
        return x == v.x && y == v.y;
    }
    constexpr inline bool operator!=(const vec2& v) const {
        return !(*this == v);
    }
};

#endif
