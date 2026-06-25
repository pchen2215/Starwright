#ifndef __ELLIPSE_H
#define __ELLIPSE_H

struct ellipse {
    mat::vec2d c;
    f64 rx = 0;
    f64 ry = 0;
    f64 rot = 0; // ccw radians from positive x-axis

    // Returns the point on the ellipse at the parametric angle
    mat::vec2d at_parametric(f64 t) const {
        const f64 x = rx * std::cos(t);
        const f64 y = ry * std::sin(t);

        const f64 rcos = std::cos(rot);
        const f64 rsin = std::sin(rot);

        return {
            c.x + (x * rcos) - (y * rsin),
            c.y + (x * rsin) + (y * rcos)
        };
    }

    // Returns the point on the ellipse at the given polar angle from its center
    mat::vec2d at_polar(f64 angle) const {
        angle -= rot;
        const f64 t = std::atan2(rx * std::sin(angle), ry * std::cos(angle));
        return at_parametric(t);
    }

    constexpr ellipse& operator=(const ellipse& e) = default;

    constexpr bool operator==(const ellipse& e) const = default;
    constexpr bool operator!=(const ellipse& e) const = default;

};

#endif
