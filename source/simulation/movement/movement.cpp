#include "movement.h"
#include "../gravity/gravity.h"
#include "game/defines.h"
#include <future>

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
    // Update tier 1 orbits
    update_orbit<component::a1_orbit>(r);
    // std::future<void> a1
    //    = std::async(std::launch::async, update_orbit<component::a1_orbit>, std::ref(r));
    update_orbit<component::n1_orbit>(r);
    // Update tier 2 orbits
    update_orbit<component::a2_orbit>(r);
    // std::future<void> a2
    //    = std::async(std::launch::async, update_orbit<component::a2_orbit>, std::ref(r));
    update_orbit<component::n2_orbit>(r);
    // Update tier 3 orbits
    update_orbit<component::a3_orbit>(r);
    // Wait for async updates to complete
    //a1.wait();
    //a2.wait();
}

template<typename O> void update_orbit(entt::registry& r) {
    // Ensure only tiered orbits are being processed
    static_assert(std::is_base_of<component::orbit, O>::value,
                  "update_orbit() can only update subtypes of component::orbit.");
    static_assert(!std::is_same<component::orbit, O>::value,
                  "update_orbit() cannot update components of type component::orbit.");
    static_assert(!std::is_same<component::n_orbit, O>::value,
                  "update_orbit() cannot update components of type component::n_orbit.");
    static_assert(!std::is_same<component::a_orbit, O>::value,
                  "update_orbit() cannot update components of type component::a_orbit.");

    for (auto [entity, move, orbit] : r.view<component::move, O>().each()) {
        // Find distance from anchor
        vec2 offset = move.position - r.get<component::move>(orbit.anchor).position;
        double dist = offset.magnitude();

        // Calculate acceleration due to gravity
        double accel = gravity::compute_acceleration_astronomical(orbit.anchor_mass, dist);
        accel *= -(MOVEMENT_INTERVAL * MOVEMENT_INTERVAL); // adjust to 10 minute movement interval

        // Apply change in velocity due to gravity
        vec2 gravity = offset * (accel / dist);
        move.velocity += gravity;
        if constexpr (std::is_base_of<component::n_orbit, O>::value) {
            orbit.gravity = gravity;
        }

        // Apply anchor's change in velocity due to gravity
        if constexpr (std::is_same<component::n2_orbit, O>::value ||
                      std::is_same<component::a2_orbit, O>::value) {
            move.velocity += r.get<component::n1_orbit>(orbit.anchor).gravity;
        } else if constexpr (std::is_same<component::a3_orbit, O>::value) {
            move.velocity += r.get<component::n2_orbit>(orbit.anchor).gravity;
        }
    }
}
