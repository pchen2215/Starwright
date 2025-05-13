#include "simulation.h"
#include "gravity/gravity.h"

Simulation::Simulation(Database& database): _database(database), _current_time(0) { }

void Simulation::initialize() {

    /// TODO: implement
    /// 
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.

    constexpr float parent_mass = 100000000000000;
    float velocity_init = -1 + sqrt(gravity::G * parent_mass / 200);

    for (int i = 0; i < 300000; i++) {
        entt::entity body = _registry.create();
        _registry.emplace<OrbitComponent>(body, 200.0, 0.0, 0.0, velocity_init, (entt::entity)0, parent_mass);
    }

}

void Simulation::step() {

    /// TODO: implement
    ///
    /// This function advances the simulation by the base time unit (1 minute).

    for (auto [entity, orbit] : _registry.view<OrbitComponent>().each()) {
        double dist = orbit.pos.magnitude();
        double force = -gravity::compute_force(orbit.anchor_mass, dist);
        vec2 offset = (orbit.pos / dist) * force;
        orbit.vel += offset;
        orbit.pos += orbit.vel;
    }

}

void Simulation::process_orbits() {

}