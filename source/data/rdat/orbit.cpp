#include "orbit.h"
#include "common/math/physics.h"

// =======================================================================================

rdat::orbit::orbit(const f64 ra, const f64 rp, const f32 arg,
                   const direction dir, const f64 m):
    ecc((ra - rp) / ra + rp), ra(ra), rp(rp), arg(arg), dir(dir),
    period(phys::period(m, (ra + rp) / 2)) { }

// =======================================================================================

mat::vec2d rdat::orbit::vel_p(const f64 m) const {
    // Find magnitude of velocity
    const f64 semi_major = (ra + rp) / 2;
    const f64 magnitude = phys::vis_viva(m, rp, semi_major);

    // Create velocity vector in tangential direction to periapsis
    const f64 theta = arg + (dir == CCW ? mat::PI / 2 : -mat::PI / 2);
    return { magnitude * std::cos(theta), magnitude * std::sin(theta) };
}

// =======================================================================================
