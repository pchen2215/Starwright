#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "vec2.h"

struct Ellipse {
    inline Ellipse(const Vec2 center = Vec2(0.0L, 0.0L),
                   long double semi_major = 0.0L,
                   long double semi_minor = 0.0L,
                   long double angle = 0.0L):
        center(center), semi_major(semi_major), semi_minor(semi_minor), angle(angle) { }
    Vec2 center;
    long double semi_major;
    long double semi_minor;
    long double angle;
};

#endif
