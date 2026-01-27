#ifndef __ELLIPSE_H
#define __ELLIPSE_H

struct ellipse {
    arcl::vec2d center;
    double semi_major = 0;
    double semi_minor = 0;
    double theta = 0; // clockwise radians from positive x-axis

    // Assignment Operators
    constexpr ellipse& operator=(const ellipse& e) = default;

    // Comparison Operators
    constexpr bool operator==(const ellipse& e) const = default;
    constexpr bool operator!=(const ellipse& e) const = default;
};

#endif
