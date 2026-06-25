#include "components.h"
#include "common/math/physics.h"

// ================================================================================================

f64 ecs::cmp::kepler::rp() const {
    return a * (1.0 - e);
}

f64 ecs::cmp::kepler::ra() const {
    return a * (1.0 + e);
}

mat::vec2d ecs::cmp::kepler::periapsis(mat::vec2d c) const {
    const mat::vec2d dir = { std::cos(lp), std::sin(lp) };
    return c + dir * rp();
}

mat::vec2d ecs::cmp::kepler::apoapsis(mat::vec2d c) const {
    const mat::vec2d dir = { std::cos(lp), std::sin(lp) };
    return c - dir * ra();
}

mat::vec2d ecs::cmp::kepler::vel_p(f64 m) const {
    const f64 mag = phys::vis_viva(m, rp(), a);
    return { -mag * std::sin(lp), mag * std::cos(lp) };
}

mat::vec2d ecs::cmp::kepler::vel_a(f64 m) const {
    const f64 mag = phys::vis_viva(m, ra(), a);
    return { mag * std::sin(lp), -mag * std::cos(lp) };
}

ellipse ecs::cmp::kepler::to_ellipse(mat::vec2d c) const {
    const mat::vec2d dir = { std::cos(lp), std::sin(lp) };
    return {
        .c = c - dir * a * e,
        .rx = a,
        .ry = a * std::sqrt(1.0 - e * e),
        .rot = lp
    };
}

// ================================================================================================
