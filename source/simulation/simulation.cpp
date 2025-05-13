#include "simulation.h"
#include "gravity/gravity.h"

Simulation::Simulation(Database& database): _database(database), _current_time(0) { }

void test_init(entt::registry& r) {
    float star_mass = 100000000000.0f;
    entt::entity star = r.create();
    r.emplace<MoveComponent>(star, 500.0, 500.0);

    float planet1_mass = 10000000000.0f;
    float planet1_orbit_distance = 200.0;
    float planet1_velocity_init = sqrt(gravity::G * star_mass / planet1_orbit_distance);
    entt::entity planet1 = r.create();
    r.emplace<MoveComponent>(planet1);
    r.emplace<OrbitComponent>(planet1, planet1_orbit_distance, 0.0, 0.0, planet1_velocity_init, star, star_mass);

    float planet2_orbit_distance = 500.0;
    float planet2_velocity_init = sqrt(gravity::G * star_mass / planet2_orbit_distance);
    entt::entity planet2 = r.create();
    r.emplace<MoveComponent>(planet2);
    r.emplace<OrbitComponent>(planet2, planet2_orbit_distance, 0.0, 0.0, planet2_velocity_init, star, star_mass);

    float moon1_orbit_distance = 15.0;
    float moon1_velocity_init = sqrt(gravity::G * planet1_mass / moon1_orbit_distance);
    entt::entity moon1 = r.create();
    r.emplace<MoveComponent>(moon1);
    r.emplace<OrbitComponent>(moon1, moon1_orbit_distance, 0.0, 0.0, moon1_velocity_init, planet1, planet1_mass);
}

void strong_init(entt::registry& r) {
    for (int i = 0; i < 100000; i++) {
        test_init(r);
    }
}

void Simulation::initialize() {

    strong_init(_registry);
    return;

    /// TODO: implement
    /// 
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.

    constexpr float parent_mass = 100000000000000;
    float velocity_init = -1 + sqrt(gravity::G * parent_mass / 200);

    entt::entity parent = _registry.create();
    _registry.emplace<MoveComponent>(parent);
    for (int i = 0; i < 300000; i++) {
        entt::entity body = _registry.create();
        _registry.emplace<MoveComponent>(body);
        _registry.emplace<OrbitComponent>(body, 200.0, 0.0, 0.0, velocity_init, parent, parent_mass);
    }

}

void Simulation::step() {

    /// TODO: implement
    ///
    /// This function advances the simulation by the base time unit (1 minute).

    for (auto [entity, orbit] : _registry.view<OrbitComponent>().each()) {
        double dist = orbit.pos.magnitude();
        double force = -gravity::compute_force(orbit.anchor_mass, dist);
        vec2 gravity = orbit.pos * (force / dist);
        orbit.vel += gravity;
        orbit.pos += orbit.vel;
    }

    for (auto [entity, move, orbit] : _registry.view<MoveComponent, OrbitComponent>().each()) {
        vec2& anchor_pos = _registry.get<MoveComponent>(orbit.anchor).pos;
        move.pos = anchor_pos + orbit.pos;
    }

}
