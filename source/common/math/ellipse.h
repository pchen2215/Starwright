#ifndef __ELLIPSE_H
#define __ELLIPSE_H

// Same-directory headers
#include "vec2.h"

struct ellipse {
    vec2 center;
    double semi_major = 0.0;
    double semi_minor = 0.0;
    double angle = 0.0; // clockwise radians from positive x-axis

    // Assignment Operators
    constexpr ellipse& operator=(const ellipse& e) = default;
    constexpr ellipse& operator*=(double val) {
        semi_major *= val;
        semi_minor *= val;
        return *this;
    }
    constexpr ellipse& operator/=(double val) {
        semi_major /= val;
        semi_minor /= val;
        return *this;
    }

    // Comparison Operators
    constexpr bool operator==(const ellipse& e) const = default;
    constexpr bool operator!=(const ellipse& e) const = default;
};

#endif
