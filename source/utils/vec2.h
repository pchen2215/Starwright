#ifndef VEC2_H
#define VEC2_H

struct Vec2 {
    long double x;
    long double y;

    inline Vec2(long double x = 0.0, long double y = 0.0):
        x(x), y(y) { }

    inline long double distance_to(const Vec2& other) const {
        return sqrt(pow(other.x - x, 2) + pow(other.y - y, 2));
    }

    inline std::string to_string() const {
        return std::to_string(x) + ", " + std::to_string(y);
    }

    inline bool operator==(const Vec2& other) const {
        return x == other.x && y == other.y;
    }
    inline bool operator!=(const Vec2& other) const {
        return x != other.x || y != other.y;
    }

    inline Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }
    inline Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }

    inline Vec2 operator*(long double d) {
        return Vec2(x * d, y * d);
    }
    inline Vec2 operator/(long double d) {
        return Vec2(x / d, y / d);
    }

    inline Vec2& operator=(const Vec2& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    inline void operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
    }
    inline void operator-=(const Vec2& other) {
        x -= other.x;
        y -= other.y;
    }
    inline void operator*=(long double d) {
        x *= d;
        y *= d;
    }
    inline void operator/=(long double d) {
        x /= d;
        y /= d;
    }
};

namespace vec2 {
    /**
     * @brief Calculates the distance between two coordinates.
     * @param v1 The first coordinate.
     * @param v2 The second coordinate.
     * @returns The long double Pythagorean distance between v1 and v2.
     */
    inline long double distance(const Vec2& v1, const Vec2& v2) {
        return v1.distance_to(v2);
    }
}

#endif
