#ifndef __ELLIPSE_H
#define __ELLIPSE_H

struct ellipse {
    mat::vec2d c;
    f64 rx = 0;
    f64 ry = 0;
    f64 rot = 0; // ccw radians from positive x-axis

    // Assignment Operators
    constexpr ellipse& operator=(const ellipse& e) = default;

    // Comparison Operators
    constexpr bool operator==(const ellipse& e) const = default;
    constexpr bool operator!=(const ellipse& e) const = default;
};

#endif
