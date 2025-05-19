#include "movement.h"
#include "../gravity/gravity.h"
#include "game/defines.h"

/* Operand components */
#include "component/move.h"
#include "component/orbit.h"

/// <summary>
/// Updates orbit data for the specific orbital tier in the registry.
/// </summary>
/// <typeparam name="O">The orbital tier to operate on.</typeparam>
/// <param name="r">The registry to update.</param>
template<typename O> static void update_orbit(entt::registry& r);

void update_position(entt::registry& r) {
    for (auto [entity, move] : r.view<component::move>().each()) {
        move.position += move.velocity;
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

template<typename O> void update_orbit(entt::registry& r) {
    /* Ensure only tiered orbits are being processed */
    static_assert(std::is_base_of<component::orbit, O>::value,
                  "update_orbit() can only update subtypes of component::orbit.");
    static_assert(!std::is_same<component::orbit, O>::value,
                  "update_orbit() cannot update components of type component::orbit.");

    for (auto [entity, move, orbit] : r.view<component::move, O>().each()) {
        /* Find distance from anchor */
        vec2 offset = move.position - r.get<component::move>(orbit.anchor).position;
        double dist = offset.magnitude();

        /* Calculate acceleration due to gravity */
        double accel = gravity::compute_acceleration_astronomical(orbit.anchor_mass, dist);
        accel *= -(MOVEMENT_INTERVAL * MOVEMENT_INTERVAL); // adjust to 10 minute movement interval

        /* Apply change in velocity due to gravity */
        vec2 gravity = offset * (accel / dist);
        move.velocity += gravity;
        if constexpr (!std::is_same<component::t4_orbit, O>::value) {
            orbit.gravity = gravity;
        }

        /* Apply anchor's change in velocity due to gravity */
        if constexpr (std::is_same<component::t2_orbit, O>::value) {
            move.velocity += r.get<component::t1_orbit>(orbit.anchor).gravity;
        } else if constexpr (std::is_same<component::t3_orbit, O>::value) {
            move.velocity += r.get<component::t2_orbit>(orbit.anchor).gravity;
        } else if constexpr (std::is_same<component::t4_orbit, O>::value) {
            move.velocity += r.get<component::t3_orbit>(orbit.anchor).gravity;
        }
    }
}
