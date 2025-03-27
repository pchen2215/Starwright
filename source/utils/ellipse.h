#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "vec2.h"

struct Ellipse {
    inline Ellipse(const Vec2 center = Vec2(0.0L, 0.0L),
                   double semi_major = 0.0L,
                   double semi_minor = 0.0L,
                   double angle = 0.0L):
        center(center), semi_major(semi_major), semi_minor(semi_minor), angle(angle) { }
    Vec2 center;
    double semi_major;
    double semi_minor;
    double angle;
};

#endif
