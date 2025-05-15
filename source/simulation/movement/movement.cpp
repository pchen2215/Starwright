#include "movement.h"
#include "../gravity/gravity.h"
#include "component/position.h"
#include "component/velocity.h"
#include "component/orbit.h"

void update_position(entt::registry& r) {
    for (auto [entity, position, velocity]
        : r.view<component::position, component::velocity>().each()) {
        position.val += velocity.val;
    }
}

/// <summary>
/// Updates orbit data for the specific orbital tier in the registry.
/// </summary>
/// <typeparam name="O">The orbital tier to operate on.</typeparam>
/// <param name="r">The registry to update.</param>
template<typename O> static void update_orbit(entt::registry& r) {
    /* Ensure only tiered orbits are being processed */
    static_assert(std::is_base_of<component::orbit, O>::value);
    static_assert(!std::is_same<component::orbit, O>::value);

    for (auto [entity, position, velocity, orbit]
        : r.view<component::position, component::velocity, O>().each()) {
        /* Find distance from anchor */
        vec2 offset = position.val - r.get<component::position>(orbit.anchor).val;
        double dist = offset.magnitude();

        /* Calculate acceleration due to gravity */
        double accel = gravity::compute_acceleration_astronomical(orbit.anchor_mass, dist);
        accel *= -25; // Convert accel to AU/minute^2 in direction of anchor

        /* Apply change in velocity due to gravity */
        if constexpr (std::is_same<component::t4_orbit, O>::value) {
            velocity.val += offset * (accel / dist);
        } else {
            orbit.gravity = offset * (accel / dist);
            velocity.val += orbit.gravity;
        }

        /* Apply anchor's change in velocity due to gravity */
        if constexpr (std::is_same<component::t2_orbit, O>::value) {
            velocity.val += r.get<component::t1_orbit>(orbit.anchor).gravity;
        } else if constexpr (std::is_same<component::t3_orbit, O>::value) {
            velocity.val += r.get<component::t2_orbit>(orbit.anchor).gravity;
        } else if constexpr (std::is_same<component::t4_orbit, O>::value) {
            velocity.val += r.get<component::t3_orbit>(orbit.anchor).gravity;
        }
    }
}

void update_orbit(entt::registry& r) {
    /* Update tier 1 orbits */
    update_orbit<component::t1_orbit>(r);
    /* Update tier 2 orbits */
    update_orbit<component::t2_orbit>(r);
    /* Update tier 3 orbits */
    update_orbit<component::t3_orbit>(r);
    /* Update tier 4 orbits */
    update_orbit<component::t3_orbit>(r);
}
