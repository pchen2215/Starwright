#ifndef __ELLIPSE_H
#define __ELLIPSE_H

struct ellipse {
    exl::vec2d center;
    f64 semi_major = 0;
    f64 semi_minor = 0;
    f64 theta = 0; // clockwise radians from positive x-axis

    // Assignment Operators
    constexpr ellipse& operator=(const ellipse& e) = default;

    // Comparison Operators
    constexpr bool operator==(const ellipse& e) const = default;
    constexpr bool operator!=(const ellipse& e) const = default;
};

#endif
