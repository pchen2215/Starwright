#include "components.h"
#include "common/math/math.h"
#include "common/math/physics.h"

// ================================================================================================

ecs::cmp::kepler ecs::cmp::kepler::construct(f64 e, f64 a, f64 lp, f64 M0, f64 m) {
    const f64 b = a * std::sqrt(1 - e * e);
    const f64 mu = phys::G_ALT * m;

    const f64 cos = std::cos(lp);
    const f64 sin = std::sin(lp);

    return {
        .e = e,
        .n = std::sqrt(mu / (a * a * a)),
        .M0 = M0,
        .p = { cos * a, sin * a },
        .q = { sin * -b, cos * b },
        .c = { cos * e * -a, sin * e * -a }
    };
}

f64 ecs::cmp::kepler::a() const {
    return mat::magnitude(p);
}

f64 ecs::cmp::kepler::b() const {
    return mat::magnitude(q);
}

f64 ecs::cmp::kepler::lp() const {
    return std::atan2(p.y, p.x);
}

f64 ecs::cmp::kepler::rp() const {
    return a() * (1 - e);
}

f64 ecs::cmp::kepler::ra() const {
    return a() * (1 + e);
}

mat::vec2d ecs::cmp::kepler::periapsis() const {
    return c + p;
}

mat::vec2d ecs::cmp::kepler::apoapsis() const {
    return c - p;
}

mat::vec2d ecs::cmp::kepler::position(u64 t) const {
    return position_from_anomaly(phys::eccentric_anomaly(M0 + n * t, e));
}

mat::vec2d ecs::cmp::kepler::position_from_anomaly(f64 E) const {
    const f64 cos = std::cos(E);
    const f64 sin = std::sin(E);
    return (p * cos) + (q * sin) + c;
}

ellipse ecs::cmp::kepler::to_ellipse() const {
    return {
        .c = c,
        .rx = a(),
        .ry = b(),
        .rot = lp()
    };
}

// ================================================================================================
