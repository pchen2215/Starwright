#ifndef VEC2_H
#define VEC2_H

struct Vec2 {
    double x;
    double y;

    inline Vec2(double x = 0.0, double y = 0.0):
        x(x), y(y) { }

    inline double distance_to(const Vec2& other) const {
        return sqrt(pow(other.x - x, 2) + pow(other.y - y, 2));
    }

    // Comparison operators

    inline bool operator==(const Vec2& other) const {
        return x - other.x < DBL_EPSILON && y - other.y < DBL_EPSILON;
    }
    inline bool operator!=(const Vec2& other) const {
        return !(*this == other);
    }

    // Arithmetic operators

    inline Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }
    inline Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }

    inline Vec2 operator*(long double d) const {
        return Vec2(x * d, y * d);
    }
    inline Vec2 operator/(long double d) const {
        assert(d != 0.0);
        return Vec2(x / d, y / d);
    }

    // Assignment operators

    inline Vec2& operator=(const Vec2& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    inline Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    inline Vec2& operator-=(const Vec2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
    inline Vec2& operator*=(long double d) {
        x *= d;
        y *= d;
        return *this;
    }
    inline Vec2& operator/=(long double d) {
        x /= d;
        y /= d;
        return *this;
    }

    // Unary operators

    inline Vec2 operator-() const {
        return Vec2(-x, -y);
    }
};

#endif
