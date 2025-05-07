#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "vec2.h"

struct Ellipse {
    vec2 center;
    double semi_major;
    double semi_minor;
    double angle;

    /**
     * @brief Default constructor.
     **/
    Ellipse():
        center(), semi_major(0.0), semi_minor(0.0), angle(0.0) { }

    /**
     * @brief Value constructor.
     * @param center The centerpoint of the Ellipse.
     * @param semi_major The semi-major axis.
     * @param semi_minor The semi-minor axis.
     * @param angle The positive angle of inclination from the x-axis.
     **/
    Ellipse(const vec2& center, double semi_major, double semi_minor, double angle):
        center(center), semi_major(semi_major), semi_minor(semi_minor), angle(angle) { }

    /**
     * @brief Copy constructor.
     * @param e The other Ellipse
     **/
    Ellipse(const ELlipse& e):
        center(e.center), semi_major(e.semi_major), semi_minor(e.semi_minor), angle(e.angle) { }
};

#endif
